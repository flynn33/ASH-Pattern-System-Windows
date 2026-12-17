# ASH Pattern System — Windows SDK

The Windows SDK implements the ASH Pattern System in C++20 as `ash-core.lib`. **2.0.0-dev.1 is unreleased source.** The x64 and ARM64 SDKs have no qualified packages or physical-device results for this revision. Release packaging requires an explicit release candidate.

The doubly even `[9,4,4]` code still has 16 masks. APS 2.0 changes eight of them. In display order `b0…b8`, XOR preserves `b7` and can flip `b8`. Read [Migrating saved records](windows/docs/sdk-migration.md#saved-masks-and-states) before loading 1.0 data. Existing raw observations keep their coordinates.

The public semantic modules are StateModel, TransitionRegistry, Diagnostics, RecoveryEngine, RealmEncoder, TopologyGenerator, AxiomEvaluator, GenerationPlanner and ArtifactEmitter. Separate caller-owned support diagnostics provide bounded, explicitly exported JSON/Markdown evidence. ArtifactEmitter returns descriptors; an application owns filesystem materialization.

Planning accepts a seven-field request, a target and optional axiom evidence. The `aps-windows-plan-3` identity binds both low-order bits and the codeword registry. Regenerate saved plans and hashes from versioned inputs. [Planning integration](windows/docs/sdk-integration.md#planning-and-descriptor-emission) covers the retained topology, node roles, five axiom results, source defaults and descriptor checks.

**Use the named SDK release assets. GitHub's automatically generated Source code ZIP/tarball is not the SDK. Do not import this repository wholesale into an application.**

For a qualified release, use the named architecture SDK ZIP from [Releases](https://github.com/flynn33/ASH-Pattern-System-Windows/releases), after mandatory qualification passes. Verify external SHA256SUMS.txt and internal checksums before use. The curated SDK includes public headers, one Release library, relocatable MSBuild integration, an authored standalone sample, license, component inventory, manifest and consumer documentation.

Consumers require MSVC v143 19.44 or later, C++20, Release `/MT`, iterator debug level zero and a matching target architecture. The library uses `/Z7` information embedded in objects and disables `/GL`. Consumers must rebuild after the ownership/API changes described in [SDK migration](windows/docs/sdk-migration.md). C++ ABI compatibility with arbitrary compilers, Debug CRTs or earlier linkers is not established.

Start with [SDK integration](windows/docs/sdk-integration.md), [support diagnostics](windows/docs/support-diagnostics.md), [compatibility](windows/docs/sdk-compatibility.md) or the [standalone sample](windows/samples/StandaloneConsumer/README.md). [Build and verification](windows/docs/build-run-instructions.md) covers source builds and offline qualification. The [Wiki](https://github.com/flynn33/ASH-Pattern-System-Windows/wiki) provides installation and public-boundary guidance.

The [canonical authority](windows/CANONICAL-DEFERENCE.md) is APS `2.0.0-dev.1` at `2587931f761f08049f43dbc004faf7b747d1976d`. Use its 2.0 data, schemas and conformance corpus together. The copied `specs/`, handoffs and historical reports describe earlier baselines. Engineering policy `0.7.0` and the realization-profile catalog `0.7.2` retain separate pins.

A failed mandatory core check means **NON-CONFORMANT** and blocks publication. The [acceptance gates](windows/conformance/acceptance-judgment.md) require a `qualification.json` tied to the exact clean source and asset bytes.

`RecoveryEngine` exposes typed containment and safe-halt projections with complete diagnostic ancestry, explicit triggers and local UTC entry/adoption times. `Diagnostics` serializes those projections and exports each retained independent chain separately. A prevented contained operation retains a blocked audit record; a caller-confirmed breach enters frozen terminal halt. See [SDK integration](windows/docs/sdk-integration.md) for the APIs and imported-evidence rules.

The intended deployment floor is Windows 10 1809 and Windows 11. A Windows 11 x64 run does not prove that full range. ARM64 cross-build/link evidence is separate from runtime execution. Physical-device qualification remains an owner phase. An unsigned static-library prerelease is permitted after mandatory gates pass; SHA256 establishes integrity, not a publisher signature.

Historical records under `completion-evidence/` remain history. Generated packages and build outputs are no longer tracked or used as current release inputs.

Copyright (c) 2026 James Daley, Raven Forge Software. Licensed under the [Apache License, Version 2.0](LICENSE). Outside contributions are not accepted; see [CONTRIBUTING.md](CONTRIBUTING.md).

You must give credit to James Daley, Raven Forge Software, for the ASH Pattern System for Windows. Keep that credit with every copy or product that uses this work. Keep the LICENSE and NOTICE files, keep the copyright lines in the source, and state the changes you make.
