# Current SDK limits and historical authority corrections

Historical completion records describe earlier work. They do not establish acceptance of SDK `2.0.0-dev.1`.

The current native API exposes supplied operational context and fallback policy instances. No universal domain-safe fallback state is assumed. Applications own candidate verification evidence and runtime context. Persistence and migration-service implementation are outside this SDK scope.

The adopted APS authority is `2.0.0-dev.1` at `2587931f761f08049f43dbc004faf7b747d1976d`. Historical rc.2 at `ea2c6494b0d40bd6975bd210efe33a0cf540812f` repaired the two conflicts observed at original rc.1 commit `7bb68bf3377b18c74d4b0ace6a561371e446bbee`: `APS-VEC-CONTAINMENT-BREACH` expected FAILED despite required SAFE_HALT, and fourteen diagnostic vectors omitted required notes. The original inputs, failure reports and rc.2 repair evidence remain unchanged. Current comparisons use the complete 2.0 records.

The historical rc.3 revision preserved the rc.2 semantic diagnostic IDs, tightened validation of blank explanations and multiline summaries, and reconciled specific older clauses. The 2.0 source changes the fourth generator. Read the [migration guide](../docs/sdk-migration.md#saved-masks-and-states) before interpreting saved identifiers. The helper converts known masks. Applications own the migration of persisted records.

Engineering policy remains `0.7.0` at `8dd6e75a06336491b249fac3577db75458db8c13`; the adopted realization-profile catalog is separately bound to `0.7.2` at `82049af6b10d4dc21d24fb9c67f1b93155e4b7e3`. The native profile remains `rfd.aps.windows.b1c05f1`, identifying its original baseline. See [canonical deference](../CANONICAL-DEFERENCE.md) for profile hashes and roles. Release acceptance must be established by the exact released `qualification.json`, bound to its clean source and asset bytes.

Typed safety projections describe this engine's entry or adoption time. Imported terminal evidence is locally enforced with `POLICY_HALT_REQUEST`; its unknown external trigger/time is not fabricated. Independent prior histories remain accessible through `retained_diagnostic_chains()` and are exported separately with `Diagnostics::serialize_chain()`. Invalid imported graphs or terminal actions reject before adoption. Public record changes require a clean rebuild/relink.

The intended Windows 10 1809+/Windows 11 floor needs owner physical qualification. ARM64 libraries and consumers must cross-build/link and pass machine inspection; ARM64 runtime is explicitly untested on an x64 host. These can be named noncore candidate limitations.

A qualified candidate would use an unsigned Release static SDK ZIP, with `/MT` and C++20/v143 requirements. Authenticode, GUI/installer/UI accessibility and unrelated runtime services are outside this work order. Embedded `/Z7` debug information is inspected; unavoidable Microsoft toolchain path metadata is disclosed in qualification evidence.

See [acceptance judgment](acceptance-judgment.md) for mandatory gates and [compatibility](../docs/sdk-compatibility.md) for the consumer contract.
