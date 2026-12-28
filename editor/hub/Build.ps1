$ErrorActionPreference = 'Stop'
Push-Location $PSScriptRoot
try {
    $compiler = Join-Path ([Runtime.InteropServices.RuntimeEnvironment]::GetRuntimeDirectory()) 'csc.exe'
    if (!(Test-Path $compiler)) { $compiler = "$env:WINDIR\Microsoft.NET\Framework64\v4.0.30319\csc.exe" }
    $resources = Get-ChildItem templates -File | ForEach-Object { "/resource:$($_.FullName),$($_.Name)" }
    & $compiler /nologo /target:winexe '/out:..\..\Fadub Hub.exe' /reference:System.Drawing.dll /reference:System.Windows.Forms.dll @resources /resource:MapView.cs,MapView.cs /resource:Tile.cs,Tile.cs MapView.cs Tile.cs GameBuilder.cs Hub.cs Library.cs DependencyView.cs Scene.cs Editor.cs
    if ($LASTEXITCODE) { throw 'Fadub Hub build failed.' }
} finally { Pop-Location }


