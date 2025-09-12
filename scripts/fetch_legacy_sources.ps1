param(
  [Parameter(Mandatory=$false)][string]$ConfigJson = "",
  [Parameter(Mandatory=$false)][string]$OutDir = "archives/legacy_sources"
)

$ErrorActionPreference = 'Stop'

if (-not (Test-Path $OutDir)) { New-Item -ItemType Directory -Force -Path $OutDir | Out-Null }

$items = @()
if ($ConfigJson -and (Test-Path $ConfigJson)) {
  $items = Get-Content $ConfigJson | ConvertFrom-Json
} else {
  $defaultCfg = "docs/archives.sources.json"
  if (Test-Path $defaultCfg) {
    Write-Host "Using default config: $defaultCfg"
    $items = Get-Content $defaultCfg | ConvertFrom-Json
  } else {
    Write-Warning "No config JSON provided. Provide a sources JSON via -ConfigJson. See docs/archives.sources.json.sample"
    exit 0
  }
}

foreach ($it in $items) {
  $name = $it.name; $url = $it.url
  $dest = Join-Path $OutDir $name
  if (-not (Test-Path $dest)) { New-Item -ItemType Directory -Force -Path $dest | Out-Null }
  $tmp = New-TemporaryFile
  Write-Host "Downloading $name from $url ..."
  try {
    Invoke-WebRequest -Uri $url -OutFile $tmp -UseBasicParsing -TimeoutSec 120
  } catch {
    Write-Warning ("Failed to download {0}: {1}" -f $url, param(
  [Parameter(Mandatory=$false)][string]$ConfigJson = "",
  [Parameter(Mandatory=$false)][string]$OutDir = "archives/legacy_sources"
)

$ErrorActionPreference = 'Stop'

if (-not (Test-Path $OutDir)) { New-Item -ItemType Directory -Force -Path $OutDir | Out-Null }

$items = @()
if ($ConfigJson -and (Test-Path $ConfigJson)) {
  $items = Get-Content $ConfigJson | ConvertFrom-Json
} else {
  $defaultCfg = "docs/archives.sources.json"
  if (Test-Path $defaultCfg) {
    Write-Host "Using default config: $defaultCfg"
    $items = Get-Content $defaultCfg | ConvertFrom-Json
  } else {
    Write-Warning "No config JSON provided. Provide a sources JSON via -ConfigJson. See docs/archives.sources.json.sample"
    exit 0
  }
}

foreach ($it in $items) {
  $name = $it.name; $url = $it.url
  $dest = Join-Path $OutDir $name
  if (-not (Test-Path $dest)) { New-Item -ItemType Directory -Force -Path $dest | Out-Null }
  $tmp = New-TemporaryFile
  Write-Host "Downloading $name from $url ..."
  try {
    Invoke-WebRequest -Uri $url -OutFile $tmp -UseBasicParsing -TimeoutSec 120
  } catch {
    Write-Warning ("Failed to download {0}" -f $url)
    Remove-Item $tmp -Force
    continue
  }
  # Attempt extraction if archive
  $ext = [IO.Path]::GetExtension($tmp)
  try {
    if ($ext -match '\.zip$') {
      Add-Type -AssemblyName System.IO.Compression.FileSystem
      [IO.Compression.ZipFile]::ExtractToDirectory($tmp, $dest)
    } else {
      # Leave as-is for manual handling
      Move-Item $tmp (Join-Path $dest "download$ext") -Force
      continue
    }
  } catch {
    Write-Warning ("Failed to download {0}" -f $url)
  } finally {
    if (Test-Path $tmp) { Remove-Item $tmp -Force }
  }
}

Write-Host "Done. Sources placed under $OutDir"
)
    Remove-Item $tmp -Force
    continue
  }
  # Attempt extraction if archive
  $ext = [IO.Path]::GetExtension($tmp)
  try {
    if ($ext -match '\.zip$') {
      Add-Type -AssemblyName System.IO.Compression.FileSystem
      [IO.Compression.ZipFile]::ExtractToDirectory($tmp, $dest)
    } else {
      # Leave as-is for manual handling
      Move-Item $tmp (Join-Path $dest "download$ext") -Force
      continue
    }
  } catch {
    Write-Warning ("Failed to download {0}" -f $url)
  } finally {
    if (Test-Path $tmp) { Remove-Item $tmp -Force }
  }
}

Write-Host "Done. Sources placed under $OutDir"


