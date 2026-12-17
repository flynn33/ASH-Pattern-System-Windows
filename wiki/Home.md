# ASH Pattern System Windows SDK

The Windows SDK provides nine APS semantic modules in a native C++20 static library, `ash-core.lib`, plus caller-owned support diagnostics. **SDK 2.0.0-dev.1 is unreleased source.** No x64 or ARM64 packages or physical qualification are available for this version.

## Migrating from 1.0

The doubly even `[9,4,4]` code has 16 masks. Eight change in 2.0. XOR now preserves `b7` and can flip `b8`. For example, `APS-CW-09` changes from `100110010` to `100110001`. See [Integration](Integration) before loading records. Version the masks and rebuild derived data while retaining the original observations.

The [semantic authority](https://github.com/flynn33/ASH-Pattern-System/blob/2587931f761f08049f43dbc004faf7b747d1976d/specs/core/codeword-set.pseudo.md) is APS `2.0.0-dev.1` at `2587931f761f08049f43dbc004faf7b747d1976d`. Use the 2.0 data, schemas and test corpus together. Copied specifications and handoffs record older baselines. Engineering policy `0.7.0` and the separate realization-profile catalog `0.7.2` retain their original bindings. [Conformance and Release Status](Conformance-and-Release-Status) lists the gates a release candidate must pass.

Native diagnostic records carry structured facts and recomputed semantic identities. Typed containment/halt projections preserve complete causal evidence and local UTC entry/adoption time; independent imported histories are retained for separate audit export. Debug-only source contains the actual rich support collector, while public Release libraries contain minimal essential collection.

Start with [SDK Installation](SDK-Installation), [Integration](Integration), [Public API and Boundaries](Public-API-and-Boundaries), [Diagnostics](Diagnostics), [Build and Verification](Build-and-Verification), [Compatibility](Compatibility) and [Releases](Releases). Existing [Architecture](Architecture), [Build and Test](Build-and-Test) and [Conformance and Release Status](Conformance-and-Release-Status) pages remain available.
