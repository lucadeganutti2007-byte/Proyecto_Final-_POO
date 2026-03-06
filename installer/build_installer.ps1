param(
	[string]$OutputName = "Instalador_SistemaVentas_UNL.exe"
)

$ErrorActionPreference = "Stop"

$root = Split-Path -Parent $MyInvocation.MyCommand.Definition
$staging = Join-Path $root "staging"
$dist = Join-Path $root "dist"
$sedPath = Join-Path $root "installer.sed"
$outputExe = Join-Path $dist $OutputName

if (-not (Test-Path $staging)) {
	throw "No existe la carpeta staging: $staging"
}

New-Item -ItemType Directory -Force -Path $dist | Out-Null

$files = Get-ChildItem -Path $staging -File | Sort-Object Name
if ($files.Count -eq 0) {
	throw "No hay archivos en staging."
}

$lines = New-Object System.Collections.Generic.List[string]
$lines.Add("[Version]")
$lines.Add("Class=IEXPRESS")
$lines.Add("SEDVersion=3")
$lines.Add("[Options]")
$lines.Add("PackagePurpose=InstallApp")
$lines.Add("ShowInstallProgramWindow=1")
$lines.Add("HideExtractAnimation=0")
$lines.Add("UseLongFileName=1")
$lines.Add("InsideCompressed=0")
$lines.Add("CAB_FixedSize=0")
$lines.Add("CAB_ResvCodeSigning=0")
$lines.Add("RebootMode=N")
$lines.Add("InstallPrompt=")
$lines.Add("DisplayLicense=")
$lines.Add("FinishMessage=Instalacion finalizada.")
$lines.Add("TargetName=$outputExe")
$lines.Add("FriendlyName=Instalador Sistema de Ventas UNL")
$lines.Add("AppLaunched=run_install.cmd")
$lines.Add("PostInstallCmd=<None>")
$lines.Add("AdminQuietInstCmd=")
$lines.Add("UserQuietInstCmd=")
$lines.Add("SourceFiles=SourceFiles")
$lines.Add("[Strings]")

for ($i = 0; $i -lt $files.Count; $i++) {
	$lines.Add(('FILE{0}="{1}"' -f $i, $files[$i].Name))
}

$lines.Add("[SourceFiles]")
$lines.Add("SourceFiles0=$staging\")
$lines.Add("[SourceFiles0]")

for ($i = 0; $i -lt $files.Count; $i++) {
	$lines.Add(('%FILE{0}%=' -f $i))
}

Set-Content -Path $sedPath -Value $lines -Encoding ASCII

$iexpress = (Get-Command iexpress.exe -ErrorAction Stop).Source
& $iexpress /N $sedPath | Out-Host

if (-not (Test-Path $outputExe)) {
	throw "No se genero el instalador: $outputExe"
}

Write-Host "Instalador generado: $outputExe"
