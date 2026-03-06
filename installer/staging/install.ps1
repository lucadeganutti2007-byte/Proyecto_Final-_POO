param(
	[string]$TargetPath = ""
)

Add-Type -AssemblyName System.Windows.Forms
Add-Type -AssemblyName System.Drawing

[System.Windows.Forms.Application]::EnableVisualStyles()

$scriptDir = Split-Path -Parent $MyInvocation.MyCommand.Definition
$appExe = Join-Path $scriptDir "Ultima_version_Tp_POO.exe"
$banner = Join-Path $scriptDir "banner.bmp"

function Install-Files {
	param([string]$Destination)
	if ([string]::IsNullOrWhiteSpace($Destination)) {
		throw "Ruta destino invalida."
	}

	if (-not (Test-Path $Destination)) {
		New-Item -Path $Destination -ItemType Directory -Force | Out-Null
	}

	$files = Get-ChildItem -Path $scriptDir -File | Where-Object {
		$_.Name -notin @("install.ps1", "run_install.cmd", "banner.bmp")
	}

	foreach ($f in $files) {
		Copy-Item -Path $f.FullName -Destination (Join-Path $Destination $f.Name) -Force
	}
}

if (-not [string]::IsNullOrWhiteSpace($TargetPath)) {
	Install-Files -Destination $TargetPath
	exit 0
}

$form = New-Object System.Windows.Forms.Form
$form.Text = "Instalador - Sistema de Ventas UNL"
$form.StartPosition = "CenterScreen"
$form.Size = New-Object System.Drawing.Size(680, 380)
$form.FormBorderStyle = "FixedDialog"
$form.MaximizeBox = $false
$form.MinimizeBox = $false

if (Test-Path $appExe) {
	try {
		$ico = [System.Drawing.Icon]::ExtractAssociatedIcon($appExe)
		if ($ico -ne $null) { $form.Icon = $ico }
	} catch {
	}
}

$pic = New-Object System.Windows.Forms.PictureBox
$pic.Location = New-Object System.Drawing.Point(20, 15)
$pic.Size = New-Object System.Drawing.Size(620, 110)
$pic.SizeMode = "StretchImage"
if (Test-Path $banner) {
	try {
		$pic.Image = [System.Drawing.Image]::FromFile($banner)
	} catch {
	}
}
$form.Controls.Add($pic)

$lbl1 = New-Object System.Windows.Forms.Label
$lbl1.Text = "Selecciona la carpeta de destino para instalar el sistema y sus runtimes:"
$lbl1.AutoSize = $true
$lbl1.Location = New-Object System.Drawing.Point(20, 145)
$form.Controls.Add($lbl1)

$txtPath = New-Object System.Windows.Forms.TextBox
$txtPath.Size = New-Object System.Drawing.Size(500, 26)
$txtPath.Location = New-Object System.Drawing.Point(20, 170)
$txtPath.Text = Join-Path $env:ProgramFiles "UNL\TP_Final_POO"
$form.Controls.Add($txtPath)

$btnBrowse = New-Object System.Windows.Forms.Button
$btnBrowse.Text = "Examinar..."
$btnBrowse.Size = New-Object System.Drawing.Size(110, 28)
$btnBrowse.Location = New-Object System.Drawing.Point(535, 168)
$btnBrowse.Add_Click({
	$dlg = New-Object System.Windows.Forms.FolderBrowserDialog
	$dlg.Description = "Selecciona carpeta destino"
	if (Test-Path $txtPath.Text) {
		$dlg.SelectedPath = $txtPath.Text
	}
	if ($dlg.ShowDialog() -eq [System.Windows.Forms.DialogResult]::OK) {
		$txtPath.Text = $dlg.SelectedPath
	}
})
$form.Controls.Add($btnBrowse)

$lbl2 = New-Object System.Windows.Forms.Label
$lbl2.Text = "Se copiaran el ejecutable, DLLs y archivos .dat."
$lbl2.AutoSize = $true
$lbl2.Location = New-Object System.Drawing.Point(20, 210)
$form.Controls.Add($lbl2)

$btnInstall = New-Object System.Windows.Forms.Button
$btnInstall.Text = "Instalar"
$btnInstall.Size = New-Object System.Drawing.Size(110, 34)
$btnInstall.Location = New-Object System.Drawing.Point(420, 285)
$btnInstall.Add_Click({
	try {
		$dest = $txtPath.Text.Trim()
		Install-Files -Destination $dest

		[System.Windows.Forms.MessageBox]::Show("Instalacion finalizada en: " + $dest, "Instalador", "OK", "Information") | Out-Null
		$form.DialogResult = [System.Windows.Forms.DialogResult]::OK
		$form.Close()
	} catch {
		[System.Windows.Forms.MessageBox]::Show("Error al instalar: " + $_.Exception.Message, "Instalador", "OK", "Error") | Out-Null
	}
})
$form.Controls.Add($btnInstall)

$btnCancel = New-Object System.Windows.Forms.Button
$btnCancel.Text = "Cancelar"
$btnCancel.Size = New-Object System.Drawing.Size(110, 34)
$btnCancel.Location = New-Object System.Drawing.Point(535, 285)
$btnCancel.Add_Click({ $form.Close() })
$form.Controls.Add($btnCancel)

[void]$form.ShowDialog()

if ($pic.Image -ne $null) {
	$pic.Image.Dispose()
}
