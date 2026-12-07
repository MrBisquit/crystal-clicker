param(
    [ValidateSet('Debug', 'Release', 'RelWithDebInfo', 'MinSizeRel')]
    [string]$Configuration = 'Debug',

    [switch]$Clean
)

$ErrorActionPreference = 'Stop'

$scriptRoot = Split-Path -Parent $MyInvocation.MyCommand.Path
$platform = 'windows'
$generator = $null
$generatorFolder = 'default'

if (Get-Command ninja -ErrorAction SilentlyContinue) {
    $generator = 'Ninja'
    $generatorFolder = 'ninja'
}

$buildDir = Join-Path $scriptRoot (Join-Path 'build' (Join-Path $platform (Join-Path $generatorFolder $Configuration)))
$cacheFile = Join-Path $buildDir 'CMakeCache.txt'

if (-not (Get-Command cmake -ErrorAction SilentlyContinue)) {
    throw 'cmake was not found on PATH.'
}

if ($Clean -and (Test-Path $buildDir)) {
    Remove-Item $buildDir -Recurse -Force
}

New-Item -ItemType Directory -Force -Path $buildDir | Out-Null

$configureArgs = @(
    '-S', $scriptRoot,
    '-B', $buildDir,
    "-DCMAKE_BUILD_TYPE=$Configuration"
)

if ($generator) {
    $configureArgs = @(
        '-G', $generator
    ) + $configureArgs
}

$generatorLabel = if ($generator) { $generator } else { 'default' }

if (-not (Test-Path $cacheFile)) {
    Write-Host "Configuring with $generatorLabel generator in $buildDir"

    & cmake @configureArgs
    if ($LASTEXITCODE -ne 0) {
        exit $LASTEXITCODE
    }
} else {
    Write-Host "Using cached configuration in $buildDir"
}

Write-Host "Building $Configuration"

& cmake --build $buildDir --config $Configuration --parallel
exit $LASTEXITCODE