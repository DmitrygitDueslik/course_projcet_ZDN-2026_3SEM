param([string]$Exe)
$ErrorActionPreference = 'Stop'
if (-not $Exe) {
    $Exe = Join-Path (Split-Path -Parent $PSScriptRoot) 'ZDN-2026\Debug\ZDN-2026.exe'
}
if (-not (Test-Path -LiteralPath $Exe -PathType Leaf)) {
    throw "Транслятор не найден: $Exe. Укажите путь к собранному ZDN-2026.exe через -Exe."
}
$Exe = (Resolve-Path -LiteralPath $Exe).Path
$tests = Get-Content -LiteralPath (Join-Path $PSScriptRoot 'tests.json') -Raw -Encoding UTF8 | ConvertFrom-Json
$runs = Join-Path ([IO.Path]::GetTempPath()) ('ZDN-tests-' + (Get-Date -Format 'yyyyMMdd-HHmmss') + '-' + $PID)
[IO.Directory]::CreateDirectory($runs) | Out-Null
$encoding = [Text.Encoding]::GetEncoding(1251)
$summary = @()
$count = 0

foreach ($test in $tests) {
    $count++
    $fullInput = Join-Path $PSScriptRoot $test.File
    $log = Join-Path $runs ('{0:D3}.log' -f $count)
    $stdout = Join-Path $runs ('{0:D3}.out' -f $count)
    $stderr = Join-Path $runs ('{0:D3}.err' -f $count)
    $format = if ($null -eq $test.Arguments) { @('-in:{input}', '-lex', '-id') } else { @($test.Arguments) }
    $arguments = @()
    foreach ($entry in $format) { $arguments += '"' + $entry.Replace('{input}', $fullInput) + '"' }
    $arguments += '"-log:' + $log + '"'
    $result = 'тайм-аут'
    $diagnostics = @()
    $expectedText = $true
    $ok = $false
    $info = New-Object System.Diagnostics.ProcessStartInfo
    $info.FileName = $Exe
    $info.Arguments = $arguments -join ' '
    $info.WorkingDirectory = $runs
    $info.UseShellExecute = $false
    $info.CreateNoWindow = $true
    $info.RedirectStandardOutput = $true
    $info.RedirectStandardError = $true
    $info.StandardOutputEncoding = $encoding
    $info.StandardErrorEncoding = $encoding
    $proc = [Diagnostics.Process]::Start($info)
    try {
        $outputTask = $proc.StandardOutput.ReadToEndAsync()
        $errorTask = $proc.StandardError.ReadToEndAsync()
        if ($proc.WaitForExit(10000)) {
            $result = $proc.ExitCode
            $outText = ($outputTask.GetAwaiter()).GetResult()
            $errText = ($errorTask.GetAwaiter()).GetResult()
            [IO.File]::WriteAllText($stdout,$outText,$encoding)
            [IO.File]::WriteAllText($stderr,$errText,$encoding)
            $message = $outText + "`n" + $errText
            if (Test-Path -LiteralPath $log) { $message += "`n" + [IO.File]::ReadAllText($log,$encoding) }
            $pattern = '(?m)(?:Ошибка\s+(\d+)\s*:|^\s*(6\d\d):\s*строка)'
            $diagnostics = @([regex]::Matches($message,$pattern) | ForEach-Object {
                if ($_.Groups[1].Success) { [int]$_.Groups[1].Value } else { [int]$_.Groups[2].Value }
            } | Sort-Object -Unique)
            foreach ($fragment in $test.Contains) {
                if ($fragment -and -not $message.Contains($fragment)) { $expectedText = $false }
            }
            if ($test.Expected -eq 0) { $ok = $result -eq 0 -and $diagnostics.Count -eq 0 -and $expectedText }
            else { $ok = $result -eq 1 -and $diagnostics -contains [int]$test.Expected }
        } else {
            if (-not $proc.HasExited) { $proc.Kill() }
            $proc.WaitForExit()
        }
    } finally {
        $proc.Dispose()
    }
    $status = if ($ok) { 'OK' } else { 'FAIL' }
    $shown = if ($diagnostics.Count) { $diagnostics -join ', ' } else { '-' }
    Write-Host ("{0,-4} ШАГ{1} {2} [ожидалось {3}, диагностика {4}, выход {5}]" -f $status,$test.Step,$test.Description,$test.Expected,$shown,$result)
    $summary += [pscustomobject]@{ Status=$status; Step=$test.Step; File=$test.File; Expected=$test.Expected; Diagnostics=$shown; ExitCode=$result; Log=$log }
}
$summary | Export-Csv -LiteralPath (Join-Path $runs 'results.csv') -NoTypeInformation -Encoding UTF8
$passed = @($summary | Where-Object Status -eq 'OK').Count
Write-Host "`nПрошли: $passed из $count"
Write-Host "Протоколы: $runs"
if ($passed -ne $count) { exit 1 }
exit 0
