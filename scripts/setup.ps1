param(
  [string]$WhisperRepoUrl = "https://github.com/ggerganov/whisper.cpp.git",
  [string]$Model = "ggml-base.en.bin"
)

Set-StrictMode -Version Latest
$ErrorActionPreference = "Stop"

$root = Split-Path -Parent $MyInvocation.MyCommand.Path | Split-Path -Parent
Set-Location $root

if (!(Test-Path models)) { New-Item -ItemType Directory models | Out-Null }

if (!(Test-Path external)) { New-Item -ItemType Directory external | Out-Null }
Set-Location external

if (!(Test-Path whisper.cpp)) {
  git clone $WhisperRepoUrl whisper.cpp
} else {
  Write-Host "whisper.cpp already exists, pulling latest..."
  Set-Location whisper.cpp
  git pull --rebase
  Set-Location ..
}

Set-Location whisper.cpp
if (Test-Path build) { Remove-Item -Recurse -Force build }
New-Item -ItemType Directory build | Out-Null
Set-Location build

# Select best available generator: Ninja > NMake > VS 2022
$generator = $null
$genArgs = @()
if (Get-Command ninja -ErrorAction SilentlyContinue) {
  $generator = "Ninja"
} elseif (Get-Command nmake -ErrorAction SilentlyContinue) {
  $generator = "NMake Makefiles"
} else {
  $generator = "Visual Studio 17 2022"
  $genArgs += "-A"; $genArgs += "x64"
}

Write-Host "Using CMake generator: $generator"
cmake -G $generator @genArgs -DCMAKE_BUILD_TYPE=Release ..
if ($generator -eq "Ninja" -or $generator -eq "NMake Makefiles") {
  cmake --build . --parallel
} else {
  cmake --build . --config Release --parallel
}

Set-Location $root

# Download model if not present
$modelPath = Join-Path (Join-Path $root "models") $Model
if (!(Test-Path $modelPath)) {
  Write-Host "Downloading model $Model ..."
  $modelUrl = "https://huggingface.co/ggerganov/whisper.cpp/resolve/main/${Model}?download=true"
  Invoke-WebRequest -Uri $modelUrl -OutFile $modelPath
} else {
  Write-Host "Model already present: $modelPath"
}

Write-Host "Setup complete."


