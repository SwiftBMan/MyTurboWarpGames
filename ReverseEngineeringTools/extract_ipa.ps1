param(
    [string]$Ipa = "",
    [string]$OutDir = "C:\Users\kifary\Desktop\MyTurboWarpGames\Monument Valley\iOS\extracted"
)

if (-not $Ipa) {
    $Ipa = (Get-ChildItem "C:\Users\kifary\Desktop\MyTurboWarpGames\Monument Valley\iOS" -Filter *.ipa | Select-Object -First 1).FullName
}
Write-Host "IPA: $Ipa"

Add-Type -AssemblyName System.IO.Compression.FileSystem
New-Item -ItemType Directory -Force -Path $OutDir | Out-Null

$zip = [System.IO.Compression.ZipFile]::OpenRead($Ipa)
try {
    $i = 0
    foreach ($e in $zip.Entries) {
        if ($e.FullName -like "*/Data/*") {
            # 去掉 "Payload/monumentvalley.app/" 前缀
            $rel = $e.FullName -replace '^Payload/[^/]+\.app/', ''
            $dest = Join-Path $OutDir $rel
            if ($e.FullName.EndsWith("/")) {
                New-Item -ItemType Directory -Force -Path $dest | Out-Null
                continue
            }
            $dir = Split-Path $dest -Parent
            if (-not (Test-Path $dir)) { New-Item -ItemType Directory -Force -Path $dir | Out-Null }
            [System.IO.Compression.ZipFileExtensions]::ExtractToFile($e, $dest, $true)
            $i++
            if ($i % 20 -eq 0) { Write-Host "extracted $i files..." }
        }
    }
    Write-Host "DONE: $i files -> $OutDir"
}
finally {
    $zip.Dispose()
}

$size = (Get-ChildItem $OutDir -Recurse -File | Measure-Object -Property Length -Sum)
Write-Host ("TOTAL: {0} files, {1:N1} MB" -f $size.Count, ($size.Sum / 1MB))
