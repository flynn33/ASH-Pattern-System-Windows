# Windows native implementation

Build `ash-core.lib` from unreleased C++20 source `2.0.0-dev.1` with Visual Studio 2022/MSBuild v143 for x64 or ARM64. Debug `/MTd` includes the rich support collector. Release `/MT` compiles only essential support collection. Release packaging requires an explicit release candidate. No physical qualification or SDK release exists for this revision.

Public semantic headers are under `src/include/ash`. Consumers receive only the explicit payload in `packaging/sdk/sdk-public-files.json`, a generated Version header and their architecture library. Native implementations, helpers, tests, canonical data, governance and release tooling remain outside the installed SDK boundary.

The current semantic authority is APS `2.0.0-dev.1` at `2587931f761f08049f43dbc004faf7b747d1976d`, with engineering policy `0.7.0` and realization-profile catalog `0.7.2` bound separately. The earlier rc.1 contradictions are historical; adopting the corrected pin does not establish final SDK release qualification. [Canonical deference](CANONICAL-DEFERENCE.md) gives exact commits, profile identities and hashes.

Typed `RecoveryEngine::containment_record()` and `safe_halt_record()` projections expose the original/action diagnostics, complete causal chain, trigger and local UTC entry/adoption time. `retained_diagnostic_chains()` preserves earlier independent histories; `Diagnostics::serialize_chain()` exports each without inventing ancestry. Public record layout changes require a clean consumer rebuild/relink.

The `aps-windows-plan-3` identity binds both low-order bits and the codeword registry. Rebuild consumers and [migrate saved records](docs/sdk-migration.md#saved-masks-and-states) before replay. The planner retains the seven request fields, target provenance, topology, roles, all five axiom results and declared artifacts. The emitter validates this evidence before returning descriptors in memory. [Planning integration](docs/sdk-integration.md#planning-and-descriptor-emission) includes the legacy defaults.

| Use | Documentation |
|---|---|
| Install and link | [SDK integration](docs/sdk-integration.md) |
| Lifetime/API migration | [Migration](docs/sdk-migration.md) |
| Fault export and privacy | [Support diagnostics](docs/support-diagnostics.md) |
| Platform, CRT and ABI contract | [Compatibility](docs/sdk-compatibility.md) |
| Source build and qualification | [Build instructions](docs/build-run-instructions.md) |
| Authority and core gates | [Canonical deference](CANONICAL-DEFERENCE.md), [acceptance](conformance/acceptance-judgment.md) |
| ZIP and signing scope | [Packaging decision](docs/packaging-decision.md) |

## Source build

From the product root, use a fresh external `$AuthorityCache` and set `$PinnedCanonicalCheckout` to a clean checkout of the core commit above.

```powershell
python .\windows\packaging\fetch-canonical-data.py flynn33/ASH-Pattern-System 2587931f761f08049f43dbc004faf7b747d1976d --output $AuthorityCache --source-root $PinnedCanonicalCheckout
python .\windows\packaging\run-canonical-conformance.py --authority-cache $AuthorityCache
.\windows\build\build.ps1 -Configuration Release -Platform x64 -AuthorityCache $AuthorityCache
.\windows\tests\run_all.ps1 -BinDir .\windows\build\out\bin\x64-Release
```

Normal builds never download authority files. Test success requires all seven executables and nonempty successful case reports. Cross-build success does not imply execution. Intended Windows 10 1809+/Windows 11 deployment and physical-device qualification are separate from host-local evidence. Historical status records are not current qualification.
