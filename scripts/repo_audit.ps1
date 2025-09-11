# Usage: pwsh ./scripts/repo_audit.ps1
# Emits a JSON summary of repository composition, duplicate content, and similar names.

$ErrorActionPreference = 'Stop'

function Get-Ext([string]$Path) {
  $name = [IO.Path]::GetFileName($Path)
  if ($name -eq 'CMakeLists.txt') { return '.cmakelists' }
  if ($name -like 'Dockerfile*') { return '.dockerfile' }
  return ([IO.Path]::GetExtension($Path).ToLowerInvariant())
}

$langMap = @{ '.bcpl'='BCPL'; '.c'='C'; '.cpp'='C++'; '.h'='C Header'; '.s'='Assembly'; '.asm'='Assembly'; '.cmakelists'='CMake'; '.cmake'='CMake'; '.make'='Make'; '.ninja'='Build System'; '.ninja_log'='Build System'; '.ninja_deps'='Build System'; '.js'='JavaScript'; '.ts'='TypeScript'; '.json'='JSON'; '.yaml'='YAML'; '.yml'='YAML'; '.md'='Markdown'; '.rst'='reStructuredText'; '.txt'='Text'; '.sh'='Shell'; '.ps1'='PowerShell'; '.dockerfile'='Docker'; '.html'='HTML'; '.css'='CSS'; '.svg'='Image'; '.png'='Image'; '.ttf'='Font'; '.woff'='Font'; '.woff2'='Font'; '.eot'='Font'; '.xml'='XML'; '.xsd'='XML'; '.xslt'='XML'; '.pdf'='PDF'; '.in'='Template'; '.log'='Log'; '.d'='Dependency'; '.obj'='Build Artifact'; '.o'='Build Artifact'; '.out'='Build Artifact'; '.bin'='Binary'; '.pickle'='Binary'; '.inv'='Sphinx'; '.doctree'='Sphinx'; '.scm'='Scheme'; '.tcl'='Tcl'; '.bat'='Batch'; '.cmd'='Batch' }

function Categorize([string]$Path) {
  if ($Path.StartsWith('src/') -or $Path.StartsWith('tests/') -or $Path.StartsWith('include/')) { return 'Source & Tests' }
  if ($Path.StartsWith('docs/') -or ([IO.Path]::GetFileName($Path) -match '^README')) { return 'Docs' }
  if ($Path.StartsWith('archive/') -or $Path.StartsWith('install_test/') -or $Path.StartsWith('site/')) { return 'Archived/Build' }
  return 'Misc'
}

function CanonicalName([string]$Path) {
  $b = [IO.Path]::GetFileNameWithoutExtension($Path).ToLowerInvariant()
  $b = ($b -replace '[0-9]','') -replace '[_\-\s]+',''
  if ($b.EndsWith('es')) { $b = $b.Substring(0,$b.Length-2) }
  elseif ($b.EndsWith('s')) { $b = $b.Substring(0,$b.Length-1) }
  return $b
}

# Gather tracked files
$tracked = git ls-files | Where-Object { $_ -and (Test-Path $_) } | Sort-Object -Unique

# Composition by language
$byLang = $tracked | ForEach-Object {
  $ext = Get-Ext $_
  if (-not $ext) { $ext = '(none)' }
  $lang = $langMap[$ext]
  if (-not $lang) { $lang = 'Other' }
  $lang
} | Group-Object | Sort-Object -Property Count -Descending |
  ForEach-Object { @{ Language = $_.Name; Count = $_.Count } }

# Category distribution
$byCat = $tracked | ForEach-Object { Categorize $_ } | Group-Object |
  Sort-Object -Property Count -Descending |
  ForEach-Object { @{ Category = $_.Name; Count = $_.Count } }

# Duplicate content within Source & Docs (limit files <= 2MB)
$scope = $tracked | Where-Object { (Categorize $_) -in @('Source & Tests','Docs') }
$dupGroups = @{}
foreach ($f in $scope) {
  try {
    $info = Get-Item -LiteralPath $f
    if ($info.Length -gt 2MB) { continue }
    $h = (Get-FileHash -LiteralPath $f -Algorithm SHA256).Hash
    if (-not $dupGroups.ContainsKey($h)) { $dupGroups[$h] = New-Object 'System.Collections.Generic.List[string]' }
    $dupGroups[$h].Add($f)
  } catch { }
}
$duplicates = $dupGroups.GetEnumerator() | Where-Object { $_.Value.Count -gt 1 } |
  ForEach-Object { [PSCustomObject]@{ Count = $_.Value.Count; Files = ($_.Value | Sort-Object) } } |
  Sort-Object -Property Count -Descending | Select-Object -First 25

# Similar names (canonical) within Source & Docs
$byCanon = @{}
foreach ($f in $scope) {
  $c = CanonicalName $f
  if (-not $byCanon.ContainsKey($c)) { $byCanon[$c] = New-Object 'System.Collections.Generic.List[string]' }
  $byCanon[$c].Add($f)
}
$similar = $byCanon.GetEnumerator() | Where-Object { $_.Value.Count -gt 1 } |
  ForEach-Object { [PSCustomObject]@{ Count = $_.Value.Count; Files = ($_.Value | Sort-Object) } } |
  Sort-Object -Property Count -Descending | Select-Object -First 25

$result = [PSCustomObject]@{
  Commit       = (git rev-parse --short HEAD).Trim()
  TotalTracked = $tracked.Count
  ByLanguage   = $byLang
  ByCategory   = $byCat
  DuplicateExamples = $duplicates
  SimilarNameExamples = $similar
}

$result | ConvertTo-Json -Depth 6

