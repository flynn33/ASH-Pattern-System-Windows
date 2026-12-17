# Changelog

## 2.0.0-dev.1 (unreleased)

- Adopt [APS 2.0](windows/CANONICAL-DEFERENCE.md) data, schemas and conformance corpus. The fourth generator is `100110001`. Eight of 16 masks change. The code remains doubly even `[9,4,4]`.
- Add [versioned codeword migration](windows/docs/sdk-migration.md#saved-masks-and-states). Expose both `b7` and `b8` in `RealmIdentity`. Rebuild consumers and regenerate persisted plans using `aps-windows-plan-3`.
- Keep the policy, realization profiles, target provenance label and support export schema independent. Release packaging and hardware qualification remain pending.

## 1.0.0-rc.1

- Add curated x64/ARM64 Release `/MT` static SDK packaging, generated identity, MSBuild guards and an isolated native sample.
- Repair build/test paths, strict seven-executable execution, clean behavior, external outputs/provenance and pinned offline resource integrity.
- Replace diagnostic root ownership with weak references; reject malformed/cyclic chains and record canonical identity/sequence. Consumers must rebuild and use `lock()` on root references.
- Adopt immutable APS `1.0.0-rc.3` at `50d7e5ab88932a4a967ffc2c83bd18fae45b73c8`, engineering policy `0.7.0` at `8dd6e75a06336491b249fac3577db75458db8c13`, and the separate realization-profile catalog `0.7.2` at `82049af6b10d4dc21d24fb9c67f1b93155e4b7e3`. Retain the native `rfd.aps.windows.b1c05f1` baseline profile.
- Preserve original rc.1 contradiction evidence and historical rc.2 repair/integration. Rc.3 retains corrected semantic diagnostic IDs, rejects blank explanations/multiline summaries in machine schemas, and states precise precedence for older conflicting reference clauses. Release acceptance must be established by the exact released `qualification.json`, bound to its clean source and asset bytes.
- Implement complete diagnostic records with meaningful notes, structured details, nullable occurrence metadata and recomputed nine-field semantic identities. Preserve legacy vocabulary while validating explicit causal phases.
- Add explicit operational assessment and supplied fallback-policy instances; preserve failed corrections and enforce containment/monotonic halt.
- Add typed containment/safe-halt projections and transport serialization, UTC local entry/adoption times outside semantic identity, retained independent imported histories, and separate causal-chain audit export. Prevented operations remain blocked containment evidence; confirmed breaches enter frozen terminal halt.
- Add the exact seven-field generation request and separate target/optional axiom inputs. Retain complete topology/roles, all five explanatory axiom results, declared descriptors and registry metadata; keep missing/failing evidence explicit.
- Replace incomplete plan identity with `aps-windows-plan-2`, binding every request/evidence/registry field. Preserve the legacy overload's source defaults, regenerate old plan hashes and clean rebuild consumers after plan/artifact layout changes. The descriptor emitter audits complete stored evidence before copying every declared field.
- Add bounded caller-owned support diagnostics with the actual rich collector compiled only in Debug, minimal Release collection and explicit paired private export.
- Support export to existing ordinary absolute drive and UNC destinations beyond `MAX_PATH` without caller registry or executable-manifest changes. Preserve traversal/reparse checks; returned `ExportResult` paths may use Windows extended-length prefixes. UNC runtime qualification remains separate from this path-support contract.
- Add native corpus comparisons and script/archive/import/consumer failure checks. Preserve original rc.1 contradiction evidence as history; use the corrected immutable rc.3 expectations for current comparisons.
- Stop tracking generated binaries and legacy packages. Prior completion records remain history.

Release acceptance must be established by the exact released `qualification.json`, bound to its clean source and asset bytes. Adoption of corrected authority is not a qualification result. Product version remains separate from canonical, registry, corpus and export-schema versions.
