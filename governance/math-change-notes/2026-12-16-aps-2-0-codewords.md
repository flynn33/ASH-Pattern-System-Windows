# Windows adoption of the APS 2.0 codeword registry

## What changed

The Windows SDK `2.0.0-dev.1` adopts the [APS specification at 2587931](https://github.com/flynn33/ASH-Pattern-System/blob/2587931f761f08049f43dbc004faf7b747d1976d/specs/core/codeword-set.pseudo.md). In `windows/src/Codeword.cpp` the fourth generator changes from `100110010` to `100110001`. Ranks 01, 02, 04, 07, 09, 10, 12 and 15 exchange their final two coordinates. `windows/canonical-data/canonical-data/2.0/` holds the matching tables. The resource lock binds the 2.0 data, schemas and conformance corpus to the same source revision.

`windows/src/RealmEncoder.cpp` records both `b7` and `b8`. `windows/src/PlanIdentity.hpp` binds both bits and the new registry under `aps-windows-plan-3`. The [migration guide](../../windows/docs/sdk-migration.md#saved-masks-and-states) explains the versioned codeword helper and the replay of stored records.

## Why

Both codebooks have identical length, dimension, minimum distance and weight distribution. The position of the fixed coordinate changes their effect on a given observation. With input bits held fixed, 4,096 of 8,192 XOR targets and 256 of 512 orbit IDs change. Storing the source registry version lets consumers detect this incompatibility. The [verification plan](../../windows/conformance/verification-plan.md) covers the native transition table and migration checks.

## Baseline preservation statement

The full `F2^9` model, XOR-by-codeword translations, averaging over the entire subgroup with `T² = T`, and first-class branching are preserved. The four generators have rank four. The other two reference vectors satisfy `g5 = g2 ⊕ g3 ⊕ g4` and `g6 = g1 ⊕ g5`. The doubly even `[9,4,4]` code has one weight-zero word, fourteen weight-four words and one weight-eight word. Its cosets still form 32 orbits of size 16. Every translation preserves `b7`, and eight masks flip `b8`. Neither coordinate is derived from the others.

This note records the change in development source. Release packaging, physical qualification and approval remain separate.
