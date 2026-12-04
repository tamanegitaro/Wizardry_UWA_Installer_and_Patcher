$ErrorActionPreference = 'Stop'
$packageDirectory = Split-Path -Parent $PSScriptRoot
$compiler = Join-Path $env:WINDIR 'Microsoft.NET\Framework64\v4.0.30319\csc.exe'
if (-not (Test-Path -LiteralPath $compiler)) {
    $compiler = Join-Path $env:WINDIR 'Microsoft.NET\Framework\v4.0.30319\csc.exe'
}
if (-not (Test-Path -LiteralPath $compiler)) { throw '.NET Framework 4.x C# compiler was not found.' }
$items = @(
    @{ Name = 'Wizardry #1 Proving Grounds of the Mad Overlord'; Icon = 'wizardry-1.ico' },
    @{ Name = 'Wizardry #2 Knight of Diamonds'; Icon = 'wizardry-2.ico' },
    @{ Name = 'Wizardry #3 Legacy of Llylgamyn'; Icon = 'wizardry-3.ico' },
    @{ Name = 'Wizardry #4 Return of Werdna'; Icon = 'wizardry-4.ico' },
    @{ Name = 'Wizardry #5 Heart of the Maelstrom'; Icon = 'wizardry-5.ico' },
    @{ Name = 'Wizardry #6 Bane of the Cosmicforge'; Icon = 'wizardry-6.ico' },
    @{ Name = 'Wizardry #7 Crusaders of the Dark Savant'; Icon = 'wizardry-7.ico' },
    @{ Name = 'Wizardry GOLD'; Icon = 'wizardry-gold.ico' }
)
foreach ($item in $items) {
    $outputFile = Join-Path $packageDirectory ($item.Name + '.exe')
    $iconFile = Join-Path $PSScriptRoot ("Icons\" + $item.Icon)
    & $compiler '/nologo' '/target:winexe' '/platform:anycpu' '/optimize+' '/utf8output' '/codepage:65001' `
        '/reference:System.dll' '/reference:System.Core.dll' '/reference:System.Windows.Forms.dll' `
        "/win32icon:$iconFile" "/out:$outputFile" (Join-Path $PSScriptRoot 'Launcher.cs')
    if ($LASTEXITCODE -ne 0) { throw ("Build failed: " + $item.Name) }
    Write-Output "Built: $outputFile"
}
