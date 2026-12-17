# Prerelease source and ABI migration

## Saved masks and states

Windows SDK `2.0.0-dev.1` follows [APS at 2587931](https://github.com/flynn33/ASH-Pattern-System/blob/2587931f761f08049f43dbc004faf7b747d1976d/MIGRATION-GUIDE.md). This development build has no qualified SDK package. Keep a read-only copy of each source record, its registry version, core commit, feature-to-coordinate mapping and diagnostics. Write migrated records separately. If a source version or coordinate meaning is missing, recover it from the original data before replay. Eight masks are valid in both versions, so membership alone cannot establish provenance.

APS numbers coordinates left to right, with `b0` most significant. All 512 states remain valid. The fourth generator changes from `100110010` to `100110001`. Every 2.0 mask has `b7 = 0` and eight masks have `b8 = 1`. With raw states held fixed, the same transition ID now changes its target in 4,096 of 8,192 cases. Orbit IDs change for 256 states. Realm IDs stay the same for unchanged observations.

### Convert a mask once

`ash::migrate_codeword_to_v2` in `<ash/Codeword.hpp>` accepts a codeword and its **registry** version. It exchanges `b7` and `b8` on valid `"1.0"` masks and returns valid `"2.0"` masks unchanged. Invalid masks and unknown versions return `std::nullopt`. Validate serialized width and binary digits before decoding. `ash::from_int` retains only the low nine bits.

```cpp
#include <ash/Codeword.hpp>

bool check_migration() {
    // APS-CW-09 from a record tagged with registry version 1.0.
    const auto old_mask = ash::from_int(0b100110010);
    const auto current = ash::migrate_codeword_to_v2(old_mask, "1.0");
    if (!current) return false;
    return ash::canonical_signature(*current) == "100110001"
        && ash::migrate_codeword_to_v2(*current, "2.0") == current;
}
```

Store the validated result with `ash::kCodewordRegistryVersion` (`"2.0"`). An invalid result must stop the import. Substituting the zero mask would silently select the identity transition.

### Replay and verify

1. Resolve saved references against their source registry. Ranks 01, 02, 04, 07, 09, 10, 12 and 15 select different masks. Check the original mask against its ID before conversion.
2. Keep raw observations in their original feature order when the coordinates already have APS 2.0 meanings. Never run the mask helper on states. For example, `000011110` remains a valid state even though it has left the codebook. Only if the **entire** legacy coordinate system used the reverse ordering should the importer exchange the final two coordinates consistently on states, anchors, targets and masks. Apply the permutation once per value.
3. Rebuild orbit membership, reachability, averages, transitions and derived caches. Reassess operational contexts and fallback policies with the 2.0 registry. Recreate affected diagnostics and plans, including `aps-windows-plan-3` hashes, from those inputs. Preserve original evidence separately.
4. Check the 16 masks and 8,192 XOR transitions against the pinned 2.0 corpus and replay representative application records before switching readers. Retain the original data and matching reader for rollback.

Rebuild and relink all consumers. `RealmIdentity` now reports both `b7` and `b8`. The plan binds both values and `aps-canonical-codewords-2.0`. The separate target provenance default remains `aps-windows-1.0`. Canonical diagnostics use schema `2.0` and the optional support export retains schema `1.0`.

## Record ownership and earlier migrations

`DiagnosticEnvelope::chain_root_reference` is now `std::weak_ptr<DiagnosticEnvelope>`. Use `auto root = envelope.chain_root_reference.lock()` and handle an expired root explicitly. The builder returns owning roots/leaves, and a child retains its owning parent ancestry. Keeping only a weak root reference does not extend lifetime. Do not replace the fix with a no-op-deleter shared pointer or create an owning self-cycle.

The public record layout also includes explicit diagnostic identity and operational context/fallback data. Existing correct names remain where practical, but binary layouts are not compatible with old packages. Remove old objects/libraries and perform a clean consumer rebuild/relink against one complete versioned SDK. Mixing old headers and new archives is unsupported.

The adopted canonical APS `2.0.0-dev.1` at `2587931f761f08049f43dbc004faf7b747d1976d` requires `schema_version`, meaningful nonempty `notes`, structured `details`, and nullable `occurrence_metadata`. Its SHA256 semantic identity covers exactly `diagnostic_kind`, `disposition`, `rule_ids`, `severity`, `stage`, `subject_reference`, `summary`, `notes` and `details` under canonical compact sorted UTF-8 JSON. IDs use `APS-DIAG-` plus the first 24 uppercase digest characters. Migrating a stored rc.1 record requires its complete explanatory content and separate old provenance; retaining an old digest after changing notes or details is invalid. Windows rule constants now use the canonical `ASH-TRANSITION` and `ASH-DIAGNOSTIC` families. Causal validation uses explicit safety phases for modern and retained legacy stages; operation enum ordinals do not establish escalation order.

The historical rc.3 authority preserved the corrected rc.2 semantic diagnostic IDs and tightened validation of explanations and summaries. Retain the original rc.1 evidence and rc.2 repair records separately. For current records, bind the 2.0 schema, corpus, product metadata, checksums and provenance to the same core revision.

Contained denial records advance the retained audit tail without changing prior records or the state. A confirmed boundary violation adds breach evidence and enters terminal `SAFE_HALT`; it does not use `FAILED`. Every later rejected engine call returns the original frozen terminal diagnostic. Typed correction/fallback revalidate the supplied assessment against its current context and honor contained, failed and halted runtime restrictions even after a prior correction failure.

Successful fallback replacement accepts the algorithm's `STABLE`, `CORRECTABLE` and `UNSTABLE` post-classes. A non-`STABLE` replacement still requires its declared correction or target-resolution action; fallback resolution alone does not certify a stable operational state.

Use `RecoveryEngine::containment_record()` and `safe_halt_record()` for typed safety projections, then the corresponding `Diagnostics::serialize_transport(record, product_version)` overload. A projection includes original/action diagnostics, the complete ordered chain, typed trigger, system state and action-specific metadata. `containment_time` and `halt_time` are UTC engine entry/adoption times outside semantic identity. Adopting an existing external terminal chain records local `POLICY_HALT_REQUEST` enforcement and local adoption time; it does not reconstruct an unknown external trigger or time. Invalid imported graph/action evidence throws before adoption changes the engine.

When importing a valid independent observer chain, the engine preserves its previous history through `retained_diagnostic_chains()` and exposes the active tail through `diagnostic_chain()`. Export each retained chain separately with `Diagnostics::serialize_chain(leaf)`. Do not concatenate or reparent independent roots into a synthetic causal history. Keep semantic records caller-serialized; owning references extend lifetime but do not make their public fields immutable.

The additive subject-based axiom API takes actual caller measurements and evaluates all five fixed predicates. Compatibility verdict helpers remain available, but their caller-supplied conclusions are not evidence that the subject predicates were evaluated.

Structural normalization preserves the input realm. The default structural classifier is a convenience, not a health judgment about an arbitrary application. Use explicit validated operational context and supplied fallback policy instances for operational assessment. Containment restrictions and terminal halt are enforced at the mutation owner. Failed correction diagnostics remain failures rather than being overwritten by a stable unchanged state.

[Authority bindings](sdk-integration.md#authority-bindings) identifies the independent policy `0.7.0` and profile catalog `0.7.2`. Retain each native profile ID and caller provenance label when regenerating a plan.

Planning now accepts the exact seven-field `GenerationRequest` plus separate `GenerationPlanningInputs` for target provenance and optional measured axiom evidence. The plan retains complete topology, typed node roles, all five axiom results/explanations and declared descriptor records. Missing measurements remain `INDETERMINATE`; failing measurements remain explicit failures/warnings. The legacy state/target overload delegates with project `ash-plan`, no transitions, depth zero, realm naming, descriptor output and no measured subject.

`generation_plan_identity_payload(plan)` exposes the `aps-windows-plan-3` payload. Its length-prefixed values, ordered counts, optional presence and exact IEEE-754 measurement bits bind all request, evidence and registry fields. The emitter rejects inconsistent or incomplete plans even after a caller recomputes the hash. See [planning and descriptor emission](sdk-integration.md#planning-and-descriptor-emission) for supported references and request fields.

Upgrade side-by-side, update the SDK property, and rebuild/relink. Repair by verifying hashes and extracting into a fresh SDK folder. Remove references and delete only the old SDK folder after confirming the application no longer uses it. There is no registry registration or installer repair/uninstall operation for this ZIP SDK.
