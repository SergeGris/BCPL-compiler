param(
  [Parameter(Mandatory=$false)][string]$XlsxPath = "docs/analysis/PCPL_Audit_v1.xlsx",
  [Parameter(Mandatory=$false)][string]$OutDir = "docs/analysis/excel_export"
)

$ErrorActionPreference = 'Stop'
if (-not (Test-Path $XlsxPath)) { Write-Error "XLSX not found: $XlsxPath" }
if (-not (Test-Path $OutDir)) { New-Item -ItemType Directory -Force -Path $OutDir | Out-Null }

$csvFiles = @()
$usedCOM = $false
try {
  $excel = New-Object -ComObject Excel.Application
  $usedCOM = $true
  $excel.Visible = $false
  $wb = $excel.Workbooks.Open((Resolve-Path $XlsxPath).Path)
  foreach ($ws in $wb.Worksheets) {
    $name = ($ws.Name -replace '[^A-Za-z0-9_.-]','_')
    $csv = Join-Path $OutDir ("{0}.csv" -f $name)
    $ws.SaveAs($csv, 6)
    $csvFiles += $csv
  }
  $wb.Close($false)
  $excel.Quit()
  [System.Runtime.Interopservices.Marshal]::ReleaseComObject($wb) | Out-Null
  [System.Runtime.Interopservices.Marshal]::ReleaseComObject($excel) | Out-Null
} catch {
  # Fallback to parsing XLSX OpenXML structure without Excel
  Add-Type -AssemblyName System.IO.Compression.FileSystem
  $zip = [IO.Compression.ZipFile]::OpenRead((Resolve-Path $XlsxPath).Path)
  # Shared strings
  $sharedStrings = @()
  $entrySS = $zip.Entries | Where-Object { $_.FullName -eq 'xl/sharedStrings.xml' }
  if ($entrySS) {
    $sr = New-Object IO.StreamReader($entrySS.Open())
    $xml = [xml]$sr.ReadToEnd(); $sr.Close()
    $sis = $xml.SelectNodes("//*[local-name()='si']")
    $tmp = @()
    foreach ($si in $sis) {
      $texts = @()
      $tnodes = $si.SelectNodes(".//*[local-name()='t']")
      foreach ($t in $tnodes) { $texts += $t.InnerText }
      $tmp += ($texts -join '')
    }
    $sharedStrings = $tmp
  }
  # Relationships
  $rels = @{}
  $relsEntry = $zip.Entries | Where-Object { $_.FullName -eq 'xl/_rels/workbook.xml.rels' }
  if ($relsEntry) {
    $sr = New-Object IO.StreamReader($relsEntry.Open())
    $xml = [xml]$sr.ReadToEnd(); $sr.Close()
    $relsNodes = $xml.SelectNodes("/*[local-name()='Relationships']/*[local-name()='Relationship']")
    foreach ($r in $relsNodes) { $rels[$r.Attributes['Id'].Value] = $r.Attributes['Target'].Value }
  }
  # Sheets list
  $wbEntry = $zip.Entries | Where-Object { $_.FullName -eq 'xl/workbook.xml' }
  if (-not $wbEntry) { throw "workbook.xml not found" }
  $srwb = New-Object IO.StreamReader($wbEntry.Open())
  $wbxml = [xml]$srwb.ReadToEnd(); $srwb.Close()
  $sheets = $wbxml.SelectNodes("/*[local-name()='workbook']/*[local-name()='sheets']/*[local-name()='sheet']")
  foreach ($s in $sheets) {
    $name = ($s.Attributes['name'].Value -replace '[^A-Za-z0-9_.-]','_')
    $ridAttr = ($s.Attributes | Where-Object { $_.LocalName -eq 'id' })
    $rid = $ridAttr.Value
    $target = $rels[$rid]
    if (-not $target) { continue }
    $path = 'xl/' + ($target -replace '^\./','')
    $wsEntry = $zip.Entries | Where-Object { $_.FullName -eq $path }
    if (-not $wsEntry) { continue }
    $sr = New-Object IO.StreamReader($wsEntry.Open())
    $wsxml = [xml]$sr.ReadToEnd(); $sr.Close()
    $rows = @()
    $rowNodes = $wsxml.SelectNodes("/*[local-name()='worksheet']/*[local-name()='sheetData']/*[local-name()='row']")
    foreach ($row in $rowNodes) {
      $vals = @()
      $cells = $row.SelectNodes("*[local-name()='c']")
      foreach ($c in $cells) {
        $t = $c.Attributes['t'].Value
        $vnode = $c.SelectSingleNode("*[local-name()='v']")
        $v = $null; if ($vnode) { $v = $vnode.InnerText }
        $text = ''
        if ($t -eq 's') {
          $idx = [int]$v
          if ($idx -ge 0 -and $idx -lt $sharedStrings.Count) { $text = $sharedStrings[$idx] }
        } elseif ($t -eq 'inlineStr') {
          $tInline = $c.SelectSingleNode("*[local-name()='is']/*[local-name()='t']")
          if ($tInline) { $text = $tInline.InnerText }
        } else {
          $text = [string]$v
        }
        $text = ($text | ForEach-Object { $_ })
        $text = $text -replace '\r?\n',' '
        $vals += $text
      }
      $rows += ,$vals
    }
    if ($rows.Count -gt 0) {
      $csvPath = Join-Path $OutDir ("{0}.csv" -f $name)
      $sw = New-Object IO.StreamWriter($csvPath, $false)
      for ($i=0; $i -lt $rows.Count; $i++) {
        $line = ($rows[$i] | ForEach-Object { '"' + ($_ -replace '"','""') + '"' }) -join ','
        $sw.WriteLine($line)
      }
      $sw.Close()
      $csvFiles += $csvPath
    }
  }
  $zip.Dispose()
}

# Build summary
$summary = @()
foreach ($csv in $csvFiles) {
  $rows = @()
  try { $rows = Import-Csv -LiteralPath $csv } catch { $rows = @() }
  $cols = @()
  if ($rows.Count -gt 0) { $cols = $rows[0].psobject.Properties.Name }

  $tallies = @{}
  $keysOfInterest = @('Language','IR','Dialect','Type','Category','Status','Priority','Component','Area','Module','Target','Feature','Gap','Criticism')
  foreach ($k in $keysOfInterest) {
    if ($cols -contains $k) {
      $t = $rows | Group-Object -Property $k | Sort-Object Count -Descending | Select-Object -First 10 | ForEach-Object { @{ Value=$_.Name; Count=$_.Count } }
      $tallies[$k] = $t
    }
  }
  $summary += [PSCustomObject]@{
    Sheet = [IO.Path]::GetFileNameWithoutExtension($csv)
    Rows  = $rows.Count
    Columns = $cols
    Tallies = $tallies
  }

  $jsonOut = [IO.Path]::ChangeExtension($csv, '.json')
  $rows | Select-Object -First 50 | ConvertTo-Json -Depth 6 | Set-Content -NoNewline $jsonOut
}

$sumJson = Join-Path $OutDir 'audit_summary.json'
$summary | ConvertTo-Json -Depth 8 | Set-Content -NoNewline $sumJson

$md = @()
$md += '# PCPL Audit XLSX Summary'
$md += ''
foreach ($s in $summary) {
  $md += ("## Sheet: {0} (rows: {1})" -f $s.Sheet, $s.Rows)
  $md += ("Columns: {0}" -f (($s.Columns | ForEach-Object { $_ }) -join ', '))
  if ($s.Tallies.Keys.Count -gt 0) {
    $md += 'Top values:'
    foreach ($k in $s.Tallies.Keys) {
      $md += ("- {0}: " -f $k) + (($s.Tallies[$k] | ForEach-Object { "{0}({1})" -f $_.Value, $_.Count }) -join '; ')
    }
  }
  $md += ''
}
$mdPath = Join-Path $OutDir 'audit_summary.md'
$md -join "`n" | Set-Content -NoNewline $mdPath

Write-Output ("EXPORTED:`n{0}" -f ($csvFiles -join "`n"))
Write-Output "SUMMARY_JSON:$sumJson"
Write-Output "SUMMARY_MD:$mdPath"
