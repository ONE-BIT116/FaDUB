param([switch]$Install, [switch]$HubEvents)
$ErrorActionPreference = 'Stop'
[Console]::OutputEncoding = New-Object Text.UTF8Encoding($false)
$root = "$env:SystemDrive\msys64"
$pacman = Join-Path $root 'usr\bin\pacman.exe'
$bash = Join-Path $root 'usr\bin\bash.exe'
$packages = 'gcc','cmake','ninja','sdl3' | ForEach-Object { "mingw-w64-ucrt-x86_64-$_" }
function Send-State([string]$kind, [string]$value) {
    if ($HubEvents) { Write-Output ("FADUB|" + $kind + "|" + ($value -replace '[\r\n]+',' ')) }
}
function Test-BuildEnvironment {
    $cmake = Get-Command cmake.exe -ErrorAction SilentlyContinue
    if (!$cmake) { return $false }
    $probe = Join-Path ([IO.Path]::GetTempPath()) ([guid]::NewGuid().ToString())
    try {
        [void][IO.Directory]::CreateDirectory($probe)
        [IO.File]::WriteAllText("$probe/CMakeLists.txt", "cmake_minimum_required(VERSION 3.25)
project(Check LANGUAGES CXX)
find_package(SDL3 REQUIRED)
add_executable(check main.cpp)
target_compile_features(check PRIVATE cxx_std_20)
target_link_libraries(check PRIVATE SDL3::SDL3)")
        [IO.File]::WriteAllText("$probe/main.cpp","#include <SDL3/SDL.h>
int main(){return SDL_GetVersion() == 0;}")
        $null = & $cmake.Source -S $probe -B "$probe/build" 2>&1
        if ($LASTEXITCODE) { return $false }
        $null = & $cmake.Source --build "$probe/build" 2>&1
        return ($LASTEXITCODE -eq 0)
    } catch { return $false }
    finally { if ([IO.Directory]::Exists($probe)) { [IO.Directory]::Delete($probe,$true) } }
}
try {
    Write-Output 'Проверка сборки C++20 с CMake и SDL3…'
    if (Test-BuildEnvironment) { Send-State ready external; Write-Output 'Среда готова. Установка не требуется.'; exit 0 }
    $bin = Join-Path $root 'ucrt64\bin'
    $env:Path = "$bin;$env:Path"
    if (Test-Path "$bin/ninja.exe") { $env:CMAKE_GENERATOR='Ninja' }
    if ((Test-Path "$bin/cmake.exe") -and (Test-BuildEnvironment)) {
        Send-State ready managed; Write-Output "Среда готова в MSYS2 UCRT64 ($bin)."; exit 0
    }
    $missing = @($packages)
    if (Test-Path $pacman) {
        $present = @(& $pacman -Qq)
        if ($LASTEXITCODE) { throw 'Не удалось прочитать список пакетов MSYS2.' }
        $missing = @($packages | Where-Object { $_ -notin $present })
    } else { Write-Output "Требуется среда MSYS2 UCRT64 ($root)." }
    foreach ($package in $packages) {
        $status = if ($package -in $missing) { 'требуется' } else { 'установлен' }
        Send-State ($package.Replace('mingw-w64-ucrt-x86_64-','')) $status
        Write-Output "$($package.Replace('mingw-w64-ucrt-x86_64-','')) — $status"
    }
    if (!$Install) { Send-State needs $missing.Count; exit 0 }
    if (!(Test-Path $pacman)) {
        if (Test-Path $root) { throw "Папка $root уже существует, но pacman не найден." }
        [Net.ServicePointManager]::SecurityProtocol = [Net.SecurityProtocolType]::Tls12
        $release = Invoke-RestMethod 'https://api.github.com/repos/msys2/msys2-installer/releases/latest'
        $asset = $release.assets | Where-Object name -match '^msys2-x86_64-\d{8}\.exe$' | Select-Object -First 1
        if (!$asset) { throw 'В официальном выпуске не найден установщик MSYS2 x64.' }
        $file = Join-Path ([IO.Path]::GetTempPath()) ("fadub-"+[guid]::NewGuid()+".exe")
        try {
            Send-State stage 'Загрузка MSYS2'; Write-Output 'Загрузка MSYS2…'
            Invoke-WebRequest $asset.browser_download_url -UseBasicParsing -OutFile $file
            $expected = ((Invoke-WebRequest ($asset.browser_download_url+'.sha256') -UseBasicParsing).Content.Trim() -split '\s+')[0]
            if ((Get-FileHash $file -Algorithm SHA256).Hash -ne $expected) { throw 'Контрольная сумма установщика не совпала.' }
            $result = Start-Process $file -ArgumentList @('in','--confirm-command','--accept-messages','--root',$root) -Wait -PassThru -WindowStyle Hidden
            if ($result.ExitCode -or !(Test-Path $pacman)) { throw 'Не удалось установить MSYS2.' }
        } finally { if (Test-Path $file) { Remove-Item -LiteralPath $file } }
    }
    if ($missing.Count) {
        Send-State stage 'Установка пакетов'; Write-Output 'Обновление базы MSYS2 и установка пакетов…'
        & $bash -lc 'pacman -Syu --noconfirm'
        if ($LASTEXITCODE) { throw 'Не удалось обновить MSYS2.' }
        & $bash -lc 'pacman -Syu --noconfirm'
        if ($LASTEXITCODE) { throw 'Не удалось завершить обновление MSYS2.' }
        & $pacman -S --needed --noconfirm @missing
        if ($LASTEXITCODE) { throw 'Ошибка установки пакетов.' }
    }
    $env:CMAKE_GENERATOR='Ninja'
    Send-State stage 'Проверочная сборка'
    if (!(Test-BuildEnvironment)) { throw 'Проверочная сборка не удалась. Проверьте конфигурацию CMake и компилятора.' }
    Send-State ready managed
    Write-Output 'Готово. Для сборки проектов откройте терминал MSYS2 UCRT64.'
} catch { Send-State error $_.Exception.Message; Write-Output $_.Exception.Message; exit 1 }

