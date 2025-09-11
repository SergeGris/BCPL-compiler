param(
  [Parameter(Mandatory=$false)][string]$AuditJson = "docs/analysis/excel_export/URL_Audit.json",
  [Parameter(Mandatory=$false)][string]$OutJson = "docs/archives.sources.json"
)

$ErrorActionPreference = 'Stop'
if (-not (Test-Path $AuditJson)) { Write-Error "Audit URL JSON not found: $AuditJson" }
$rows = @(); try { $rows = Get-Content $AuditJson | ConvertFrom-Json } catch { Write-Error $_ }

# Expect columns: name, url (and possibly kind/what)
$items = @()
foreach ($r in $rows) {
  if ($r.name -and $r.url) { $items += [PSCustomObject]@{ name = $r.name; url = $r.url } }
}

if ($items.Count -eq 0) { Write-Warning "No usable rows in $AuditJson"; exit 0 }
$items | ConvertTo-Json -Depth 4 | Set-Content -NoNewline $OutJson
Write-Output "WROTE:$OutJson"

