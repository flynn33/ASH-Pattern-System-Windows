# SDK installation and replacement

SDK `2.0.0-dev.1` is unreleased. Use [Build and Verification](Build-and-Verification) for development source. These installation steps apply to a qualified release.

**Use the named SDK release assets. GitHub's automatically generated Source code ZIP/tarball is not the SDK. Do not import this repository wholesale into an application.**

Choose the named x64 or ARM64 Release ZIP only after its mandatory release qualification passes.

Verify downloaded assets against external SHA256SUMS.txt, extract into a selected empty directory, and verify every internal checksum. Each SDK has one versioned root with include/ash, lib, msbuild, samples, docs, license, SBOM and manifest. No global registration or administrator installation is required.

Each qualified candidate uses separate x64 and ARM64 ZIPs, accompanied by `qualification.json`, `release-notes.md`, `release-index.json` and `SHA256SUMS.txt`. Verify that the qualification names the exact build source, authority bindings and archive bytes.

Use a separate directory for upgrade, update explicit SDK project references and rebuild/relink all consumers. Repair by fresh verified extraction. Remove project references before deleting only that SDK directory; preserve application source and unrelated files.

See [Integration](Integration), [Compatibility](Compatibility) and [Releases](Releases). Unsigned status is explicit; hashes establish integrity, not publisher signatures.
