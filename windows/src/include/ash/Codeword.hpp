// ash/Codeword.hpp
//
// APS 2.0, specs/core/codeword-set.pseudo.md in the pinned core repository.
// The doubly even [9, 4, 4] code contains 16 masks of weights 0, 4, and 8.
// Every mask has b7 = 0. Eight masks flip b8. Both bits remain part of
// the full state, and no bit is derived from the other coordinates.

#pragma once

#include <array>
#include <cstddef>
#include <optional>
#include <string_view>

#include "State.hpp"

namespace ash {

// A codeword is a 9-bit vector in F2^9. Same underlying type as a state,
// but semantically distinct: codewords are members of the fixed set C.
using Codeword = Bit9State;
inline constexpr std::string_view kCodewordRegistryVersion = "2.0";

// |C| = 16 by the canonical [9, 4, 4] code parameters.
inline constexpr std::size_t kCodewordCount = 16;

// Number of independent generators of C (dimension 4).
inline constexpr std::size_t kCodewordGeneratorCount = 4;

// Canonical codeword set C ⊂ F2^9. Defined in Codeword.cpp with all
// 16 codewords transcribed literally from
// specs/core/codeword-set.pseudo.md.
extern const std::array<Codeword, kCodewordCount> kCanonicalCodewords;

// The 4 independent generators of C. Useful for property-based tests
// that exercise XOR-closure.
extern const std::array<Codeword, kCodewordGeneratorCount> kCodewordGenerators;

// Returns true if `c` is a member of the canonical codeword set.
// Linear scan over the 16-element table. Deterministic.
[[nodiscard]] bool is_canonical_codeword(const Codeword& c) noexcept;

// Migrate a mask with known registry provenance. APS 1.0 masks exchange
// b7 and b8. APS 2.0 masks pass through. Unknown versions and masks
// outside the declared registry return nullopt. Never use on raw states.
[[nodiscard]] std::optional<Codeword> migrate_codeword_to_v2(
    const Codeword& mask, std::string_view source_version) noexcept;

// Returns true if the canonical set contains the zero codeword (identity).
// Always true by construction; exposed for defensive tests.
[[nodiscard]] bool canonical_set_contains_zero() noexcept;

}  // namespace ash
