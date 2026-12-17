# SDK compatibility and qualification

The public product is `ash-core`, producing `ash-core.lib`. SDK `2.0.0-dev.1` is available as unreleased source. Packaging requires an explicit release candidate. It adopts APS `2.0.0-dev.1` at `2587931f761f08049f43dbc004faf7b747d1976d`; engineering policy `0.7.0` and realization-profile catalog `0.7.2` have separate [authority bindings](sdk-integration.md#authority-bindings). There is no runtime third-party framework. `/MT` records the consumer's static CRT link contract; it does not prove CRT binary code is already embedded in the archive.

| Surface | Contract / evidence |
|---|---|
| Language | C++20, Microsoft v143 compiler 19.44 or later |
| Linker | Exact produced/consumed Microsoft linker recorded in release qualification; earlier linkers unverified |
| Runtime | Release `/MT`, release iterator debugging level zero |
| Symbols | `/Z7` object debug information, no `/GL`; actual archive and consumer symbol inspection required |
| Architectures | x64 and ARM64 builds and extracted consumer links required |
| x64 execution | Required on the assigned compatible Windows host |
| ARM64 execution | Only when available; cross-built binaries are not runtime-qualified |
| Deployment floor | Intended Windows 10 1809+ and Windows 11; untested OS/hardware combinations remain owner-phase qualification |
| Distribution | Unsigned ZIP prerelease; checksums are not signatures |

A release candidate must record the tested matrix in its own qualification report. A build, JSON parse, static policy report, or historical pass total alone is insufficient. The complete native canonical threshold, support-diagnostics tests, negative consumer/import/ZIP checks and independent delivery review are mandatory before publication.

During this prerelease, the public diagnostic root field changes from `shared_ptr` to `weak_ptr`, diagnostic layouts gain structured details/occurrence metadata, and typed containment/halt projections retain their full ancestry and local entry/adoption times. There is no ABI compatibility claim with old unverified binaries. Clean rebuild/relink every consumer. See [sdk-migration.md](sdk-migration.md). Mutable semantic objects and their records remain caller-serialized; support-session concurrency does not extend that guarantee.

`RealmIdentity` exposes both `b7` and `b8`. Rebuild and relink consumers, migrate versioned masks and regenerate stored plans. `aps-windows-plan-3` includes both coordinates and the codeword registry. The legacy planner overload retains its source defaults. See [planning integration](sdk-integration.md#planning-and-descriptor-emission).

Earlier release evidence covers only its original inputs. Release acceptance must be established by the exact released `qualification.json`, bound to its clean source and asset bytes. The product does not claim literal corpus conformance by comparing only convenient subsets or treating a failed mandatory vector as a caveat. ARM64 cross-build/link evidence does not establish runtime execution. Owner physical qualification, deployment-floor checks and unavailable ARM64 runtime coverage remain explicit owner phases; a core failure cannot become one of those limitations.
