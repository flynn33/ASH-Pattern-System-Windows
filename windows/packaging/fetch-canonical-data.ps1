# Use the same validated, external authority cache as fixture generation.
[CmdletBinding()]
param(
    [Parameter(Mandatory=$true)][string]$Output,
    [string]$SourceRoot,
    [string]$Report,
    [string]$Python = 'python'
)
$ErrorActionPreference = 'Stop'
Set-StrictMode -Version Latest
$binding = (Get-Content -LiteralPath (Join-Path $PSScriptRoot 'sdk-authority-bindings.json') -Raw | ConvertFrom-Json).canonical
$arguments = @($binding.repository, $binding.sourceCommit, '--output', $Output)
if ($SourceRoot) { $arguments += @('--source-root', $SourceRoot) }
if ($Report) { $arguments += @('--report', $Report) }
& $Python (Join-Path $PSScriptRoot 'fetch-canonical-data.py') @arguments
if ($LASTEXITCODE -ne 0) { throw "Canonical acquisition failed (exit $LASTEXITCODE)" }
