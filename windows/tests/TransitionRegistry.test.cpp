// TransitionRegistry.test.cpp
//
// Tests for TransitionRegistry. Covers INV-CODEWORD-001..004 and
// INV-TRANS-001..002.

#include "test_runner.hpp"

#include "ash/Codeword.hpp"
#include "ash/State.hpp"
#include "ash/TransitionRegistry.hpp"

using namespace ash;

TEST_CASE(codeword_set_has_exactly_16_members) {
    // INV-CODEWORD-004.
    ASSERT_EQ(kCanonicalCodewords.size(), static_cast<std::size_t>(16));
}

TEST_CASE(codeword_set_preserves_b7_and_flips_b8_in_eight_masks) {
    std::size_t flips = 0;
    for (const auto& c : kCanonicalCodewords) {
        ASSERT_FALSE(b7(c));
        if (b8(c)) ++flips;
    }
    ASSERT_EQ(flips, std::size_t{8});
    ASSERT_EQ(kCodewordGenerators[3], from_int(0b100110001));
}

TEST_CASE(codeword_set_contains_zero_codeword) {
    // C is a subgroup of (F2^9, XOR); it must contain the identity.
    ASSERT_TRUE(canonical_set_contains_zero());
}

TEST_CASE(codeword_set_is_doubly_even_with_minimum_distance_four) {
    std::array<std::size_t, 10> weights{}, distances{};
    for (std::size_t i = 0; i < kCodewordCount; ++i) {
        const auto& word = kCanonicalCodewords[i];
        ASSERT_EQ(word.count() % 4, std::size_t{0});
        ++weights[word.count()];
        for (std::size_t j = 0; j < i; ++j)
            ++distances[(word ^ kCanonicalCodewords[j]).count()];
    }
    ASSERT_EQ(weights[0], std::size_t{1});
    ASSERT_EQ(weights[4], std::size_t{14});
    ASSERT_EQ(weights[8], std::size_t{1});
    ASSERT_EQ(distances[4], std::size_t{112});
    ASSERT_EQ(distances[8], std::size_t{8});
}

TEST_CASE(mask_migration_requires_known_registry_and_exact_membership) {
    // The frozen 1.0 table in ascending APS-CW rank order.
    constexpr std::array<std::uint16_t, 16> legacy{
        0, 30, 102, 120, 170, 180, 204, 210, 300, 306, 330, 340, 390, 408, 480, 510};
    std::size_t accepted_legacy = 0, accepted_current = 0, retired = 0;
    for (std::uint16_t value = 0; value < kStateSpaceSize; ++value) {
        const auto mask = from_int(value);
        const auto migrated = migrate_codeword_to_v2(mask, "1.0");
        const auto current = migrate_codeword_to_v2(mask, "2.0");
        ASSERT_FALSE(migrate_codeword_to_v2(mask, "unknown").has_value());
        ASSERT_FALSE(migrate_codeword_to_v2(mask, "").has_value());
        if (migrated) {
            ASSERT_TRUE(accepted_legacy < legacy.size());
            ASSERT_EQ(value, legacy[accepted_legacy]);
            ASSERT_EQ(*migrated, kCanonicalCodewords[accepted_legacy]);
            ASSERT_EQ(migrate_codeword_to_v2(*migrated, "2.0"), migrated);
            ++accepted_legacy;
            if (*migrated != mask) {
                ++retired;
                ASSERT_FALSE(current.has_value());
                const auto denied = TransitionRegistry{}.apply_transition(from_int(37), mask);
                ASSERT_EQ(denied.state, from_int(37));
                ASSERT_EQ(denied.diagnostic->disposition, Disposition::BLOCKED);
            }
        }
        ASSERT_EQ(current.has_value(), is_canonical_codeword(mask));
        if (current) {
            ASSERT_EQ(*current, mask);
            ++accepted_current;
        }
        ASSERT_EQ(to_int(mask), value);
    }
    ASSERT_EQ(accepted_legacy, kCodewordCount);
    ASSERT_EQ(accepted_current, kCodewordCount);
    ASSERT_EQ(retired, std::size_t{8});
}

TEST_CASE(codeword_set_is_closed_under_xor) {
    // C is a subgroup of (F2^9, XOR) — for every pair of codewords,
    // the XOR is also a codeword.
    for (const auto& a : kCanonicalCodewords) {
        for (const auto& b : kCanonicalCodewords) {
            Codeword xor_ab = a ^ b;
            ASSERT_TRUE(is_canonical_codeword(xor_ab));
        }
    }
}

TEST_CASE(apply_transition_is_deterministic) {
    // INV-TRANS-001.
    TransitionRegistry reg;
    const Bit9State s = from_int(0x13A);
    const Codeword c = kCanonicalCodewords[5];
    auto a = reg.apply_transition(s, c);
    auto b = reg.apply_transition(s, c);
    ASSERT_EQ(a.state, b.state);
}

TEST_CASE(apply_transition_is_involutive) {
    // INV-CODEWORD-003: (x XOR c) XOR c = x.
    TransitionRegistry reg;
    for (std::uint16_t i = 0; i < 32; ++i) {
        const Bit9State s = from_int(i);
        for (const auto& c : kCanonicalCodewords) {
            auto first = reg.apply_transition(s, c);
            auto second = reg.apply_transition(first.state, c);
            ASSERT_EQ(second.state, s);
        }
    }
}

TEST_CASE(apply_transition_matches_all_8192_canonical_pairs) {
    TransitionRegistry reg;
    std::size_t pair_count = 0;
    for (std::uint16_t state_index = 0; state_index < kStateSpaceSize; ++state_index) {
        const Bit9State state = from_int(state_index);
        for (std::size_t transition_id = 0; transition_id < kCodewordCount; ++transition_id) {
            auto resolved = reg.resolve_transition(state, transition_id);
            auto result = reg.apply_transition(state, resolved.codeword);
            ASSERT_EQ(result.state, state ^ kCanonicalCodewords[transition_id]);
            ASSERT_EQ(b7(result.state), b7(state));
            ASSERT_EQ(b8(result.state), b8(state) != b8(resolved.codeword));
            ASSERT_EQ(result.diagnostic->diagnostic_kind, DiagnosticKind::TRANSITION);
            ASSERT_EQ(resolved.diagnostic->diagnostic_kind, DiagnosticKind::TRANSITION);
            ++pair_count;
        }
    }
    ASSERT_EQ(pair_count, static_cast<std::size_t>(8192));
}

TEST_CASE(apply_transition_emits_diagnostic) {
    // INV-DIAG-004: no silent transition.
    TransitionRegistry reg;
    auto result = reg.apply_transition(from_int(0), kCanonicalCodewords[0]);
    ASSERT_TRUE(result.diagnostic != nullptr);
    ASSERT_EQ(result.diagnostic->diagnostic_kind, DiagnosticKind::TRANSITION);
    ASSERT_TRUE(!result.diagnostic->rule_ids.empty());
    ASSERT_TRUE(!result.diagnostic->summary.empty());
}

TEST_CASE(apply_transition_rejects_noncanonical_codeword_without_state_change) {
    TransitionRegistry reg;
    const Bit9State state = from_int(30);
    Codeword noncanonical = from_int(1);
    ASSERT_FALSE(is_canonical_codeword(noncanonical));
    auto result = reg.apply_transition(state, noncanonical);
    ASSERT_EQ(result.state, state);
    ASSERT_EQ(result.diagnostic->diagnostic_kind, DiagnosticKind::TRANSITION);
    ASSERT_EQ(result.diagnostic->severity, Severity::ERROR);
    ASSERT_EQ(result.diagnostic->disposition, Disposition::BLOCKED);
}

TEST_CASE(resolve_transition_by_id_is_deterministic) {
    TransitionRegistry reg;
    for (std::size_t i = 0; i < kCodewordCount; ++i) {
        auto a = reg.resolve_transition(from_int(0), i);
        auto b = reg.resolve_transition(from_int(0x1FF), i);
        ASSERT_EQ(a.codeword, b.codeword);
        ASSERT_EQ(a.codeword, kCanonicalCodewords[i]);
    }
}

TEST_CASE(resolve_transition_out_of_range_produces_error_diagnostic) {
    TransitionRegistry reg;
    auto result = reg.resolve_transition(from_int(0), 99);
    ASSERT_TRUE(result.diagnostic != nullptr);
    ASSERT_EQ(result.diagnostic->diagnostic_kind, DiagnosticKind::TRANSITION);
    ASSERT_EQ(result.diagnostic->severity, Severity::ERROR);
    ASSERT_EQ(result.diagnostic->disposition, Disposition::BLOCKED);
}

int main() {
    return ash::test::run_all();
}
