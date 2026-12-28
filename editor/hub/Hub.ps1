$ErrorActionPreference = 'Stop'
$templates = Join-Path $PSScriptRoot 'templates'
$engine = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..\..'))
function New-FadubProject([string]$parent, [string]$name, [ValidateSet('2D','2.5D')]$template) {
    $name = $name.Trim()
    if (!$name -or $name.IndexOfAny([IO.Path]::GetInvalidFileNameChars()) -ge 0 -or
        $name.EndsWith('.') -or $name -match '^(CON|PRN|AUX|NUL|COM[1-9]|LPT[1-9])(\.|$)') {
        throw 'Введите допустимое имя папки проекта.'
    }
    if (![IO.Directory]::Exists($parent)) { throw 'Выберите существующую папку.' }
    $target = Join-Path $parent $name
    if (Test-Path -LiteralPath $target) { throw 'Такое имя уже занято. Выберите другое имя.' }
    $stage = Join-Path $parent ([guid]::NewGuid().ToString())
    try {
        $src = [IO.Directory]::CreateDirectory((Join-Path $stage 'src')).FullName
        $main = [IO.File]::ReadAllText((Join-Path $templates 'main.cpp'))
        # Encode the UTF-8 title as bytes so every compiler preserves its spelling.
        $title = ([Text.Encoding]::UTF8.GetBytes($name) | ForEach-Object { '\x{0:X2}' -f $_ }) -join ''
        [IO.File]::WriteAllText((Join-Path $src 'main.cpp'), $main.Replace('@TITLE@',$title))
        [IO.File]::Copy((Join-Path $templates "$template.h"), (Join-Path $src 'scene.h'))
        $cmake = [IO.File]::ReadAllText((Join-Path $templates 'CMakeLists.txt'))
        [IO.File]::WriteAllText((Join-Path $stage 'CMakeLists.txt'), $cmake.Replace('@ENGINE@',$engine.Replace('\','/').Replace('$','\$')))
        [IO.Directory]::Move($stage, $target)
    } finally {
        if ([IO.Directory]::Exists($stage)) { [IO.Directory]::Delete($stage,$true) }
    }
    return $target
}

function Show-HubWindow {
    Add-Type -AssemblyName System.Windows.Forms,System.Drawing
    [Windows.Forms.Application]::EnableVisualStyles()
    $form = New-Object Windows.Forms.Form
    $form.Text = 'Fadub Hub'
    $form.ClientSize = [Drawing.Size]::new(560,398)
    $form.FormBorderStyle = 'FixedDialog'
    $form.StartPosition = 'CenterScreen'
    $form.MaximizeBox = $false
    $form.BackColor = [Drawing.Color]::FromArgb(26,32,42)
    $form.ForeColor = [Drawing.Color]::WhiteSmoke
    $form.Font = [Drawing.Font]::new('Segoe UI',10)
    function Add-Control($type,$caption,$x,$y,$width,$height) {
        $control = New-Object "Windows.Forms.$type"
        $control.Text = $caption
        $control.SetBounds($x,$y,$width,$height)
        $form.Controls.Add($control)
        return $control
    }
    $heading = Add-Control Label 'Fadub Hub' 24 16 400 48
    $heading.Font = [Drawing.Font]::new('Segoe UI',24,[Drawing.FontStyle]::Bold)
    $null = Add-Control Label 'Название проекта' 26 86 500 24
    $name = Add-Control TextBox 'Моя игра' 26 112 506 30
    $null = Add-Control Label 'Папка для проектов' 26 158 500 24
    $parent = Add-Control TextBox ([Environment]::GetFolderPath('MyDocuments')) 26 185 398 30
    $browse = Add-Control Button 'Обзор…' 432 182 100 32
    $null = Add-Control Label 'Стартовая сцена' 26 237 500 24
    $flat = Add-Control RadioButton '2D · Вид сверху' 26 264 214 32
    $iso = Add-Control RadioButton '2.5D · Изометрический остров' 245 264 290 32
    $flat.Checked = $true
    $create = Add-Control Button 'Создать проект' 26 330 506 42
    $create.BackColor = [Drawing.Color]::FromArgb(51,109,91)
    $form.AcceptButton = $create
    $browse.Add_Click({
        $dialog = New-Object Windows.Forms.FolderBrowserDialog
        try {
            $dialog.SelectedPath = $parent.Text
            if ($dialog.ShowDialog() -eq 'OK') { $parent.Text = $dialog.SelectedPath }
        } finally { $dialog.Dispose() }
    })
    $create.Add_Click({
        try {
            $kind = if ($iso.Checked) { '2.5D' } else { '2D' }
            $path = New-FadubProject $parent.Text $name.Text $kind
            [Windows.Forms.MessageBox]::Show("Проект создан в папке `n$path",'Fadub Hub')
        } catch { [Windows.Forms.MessageBox]::Show($_.Exception.Message,'Fadub Hub') }
    })
    try { [void]$form.ShowDialog() } finally { $form.Dispose() }
}
if ($MyInvocation.InvocationName -ne '.') {
    Show-HubWindow

}
