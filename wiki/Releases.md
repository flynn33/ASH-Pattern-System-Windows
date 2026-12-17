# Releases

SDK product version is `2.0.0-dev.1`. The adopted canonical binding is APS `2.0.0-dev.1` at `2587931f761f08049f43dbc004faf7b747d1976d`. Engineering policy remains `0.7.0` at `8dd6e75a06336491b249fac3577db75458db8c13`; the separately adopted profile catalog is `0.7.2` at `82049af6b10d4dc21d24fb9c67f1b93155e4b7e3`. Semantic registry, corpus and support-export versions remain separate.

**No SDK package has been released for this development version.** Packaging requires a release candidate and physical qualification remains pending. Release acceptance requires the exact `qualification.json` tied to the clean source and asset bytes. The [GitHub release](https://github.com/flynn33/ASH-Pattern-System-Windows/releases) for a qualified candidate must include all six files below, with `<rc-version>` replaced by the candidate version.

- `ash-pattern-system-windows-sdk-<rc-version>-x64-release.zip`
- `ash-pattern-system-windows-sdk-<rc-version>-arm64-release.zip`
- `qualification.json`
- `release-notes.md`
- `release-index.json`
- `SHA256SUMS.txt`

The annotated tag must resolve to the exact clean tested integrated source commit. Every draft asset must be downloaded and hash-compared, both ZIPs inspected again and the compatible-host consumer run from downloaded bytes before publishing the unsigned prerelease. Main, tag, local copy and actual wiki must then be verified synchronized.

Historical source/package records are not current assets or qualification.
