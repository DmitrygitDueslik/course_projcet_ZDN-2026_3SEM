param([ValidateRange(0,7)][int]$Step = 0, [string]$Exe)



$ErrorActionPreference = 'Stop'

if (-not $Exe) {

    $desktop = [Environment]::GetFolderPath('DesktopDirectory')

    $paths = @(

        (Join-Path $desktop 'Готовый курсовой\ZDN-2026\Debug\ZDN-2026.exe'),

        (Join-Path $desktop 'Курсач Пояснительня\ZDN-2026\Debug\ZDN-2026.exe')

    )

    $Exe = $paths |

        ForEach-Object { if (Test-Path -LiteralPath $_ -PathType Leaf) { Get-Item -LiteralPath $_ } } |

        Select-Object -First 1 -ExpandProperty FullName

    if (-not $Exe) { throw 'Не найден ZDN-2026.exe. Соберите проект в Debug Win32 либо перетащите ZDN-2026.exe на батник.' }

}

$compiler = (Resolve-Path -LiteralPath $Exe).Path

Write-Host "Транслятор: $compiler"

$encoding = [Text.Encoding]::GetEncoding(1251, [Text.EncoderFallback]::ExceptionFallback, [Text.DecoderFallback]::ReplacementFallback)

$runs = Join-Path ([IO.Path]::GetTempPath()) ('ZDN-full-' + [guid]::NewGuid().ToString('N').Substring(0,8))

[IO.Directory]::CreateDirectory($runs) | Out-Null

$lf = [string][char]10

$crlf = [Environment]::NewLine



function Invoke-Program($path, [string[]]$arguments, $folder, $inputLines = $null) {

    $info = New-Object Diagnostics.ProcessStartInfo

    $info.FileName = $path

    $info.Arguments = ($arguments | ForEach-Object { '"' + $_ + '"' }) -join ' '

    $info.WorkingDirectory = $folder

    $info.UseShellExecute = $false

    $info.CreateNoWindow = $true

    $info.RedirectStandardInput = $true

    $info.RedirectStandardOutput = $true

    $info.RedirectStandardError = $true

    $info.StandardOutputEncoding = $encoding

    $info.StandardErrorEncoding = $encoding

    $process = [Diagnostics.Process]::Start($info)

    try {

        $stdout = $process.StandardOutput.ReadToEndAsync()

        $stderr = $process.StandardError.ReadToEndAsync()

        try {

            if ($null -ne $inputLines) {

                $bytes = $encoding.GetBytes(($inputLines -join $crlf) + $crlf)

                $process.StandardInput.BaseStream.Write($bytes, 0, $bytes.Length)

                $process.StandardInput.BaseStream.Flush()

            }

        } finally { $process.StandardInput.Close() }

        $finished = $process.WaitForExit(15000)

        if (-not $finished) {

            if (-not $process.HasExited) { $process.Kill() }

            $process.WaitForExit()

        }

        [pscustomobject]@{

            Exit = if ($finished) { $process.ExitCode } else { 'timeout' }

            Out = $stdout.GetAwaiter().GetResult()

            Err = $stderr.GetAwaiter().GetResult()

        }

    } finally { $process.Dispose() }

}



function Initialize-Masm {

    if ($env:VSCMD_ARG_TGT_ARCH -eq 'x86' -and (Get-Command ml.exe -ErrorAction SilentlyContinue) -and (Get-Command link.exe -ErrorAction SilentlyContinue)) { return }

    $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'

    if (-not (Test-Path -LiteralPath $vswhere)) { throw 'Не найдены инструменты Visual Studio с поддержкой C++ x86.' }

    $vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath

    if (-not $vs) { throw 'Не найден компонент Visual Studio C++ x86/x64.' }

    $env:ZDN_TEST_VCVARS = Join-Path $vs 'VC\Auxiliary\Build\vcvars32.bat'

    $setup = Join-Path $runs 'masm-env.cmd'

    @('@echo off', 'call "%ZDN_TEST_VCVARS%" >nul', 'if errorlevel 1 exit /b 1', 'set PATH', 'set INCLUDE', 'set LIB', 'exit /b 0') |

        Set-Content -LiteralPath $setup -Encoding Ascii

    $vars = & $env:ComSpec /d /c call $setup

    if ($LASTEXITCODE -ne 0) { throw 'Не удалось настроить MASM x86.' }

    foreach ($line in $vars) {

        if ($line -match '^(PATH|INCLUDE|LIB|LIBPATH)=(.*)$') {

            [Environment]::SetEnvironmentVariable($Matches[1], $Matches[2], 'Process')

        }

    }

}



function Save-Output($folder, $prefix, $result) {

    [IO.File]::WriteAllText((Join-Path $folder ($prefix + '.out')), $result.Out, [Text.Encoding]::UTF8)

    [IO.File]::WriteAllText((Join-Path $folder ($prefix + '.err')), $result.Err, [Text.Encoding]::UTF8)

}



function Test-Case($case, [bool]$runtime) {

    $folder = Join-Path $runs $case.id

    [IO.Directory]::CreateDirectory($folder) | Out-Null

    $inputFile = Join-Path $folder 'input.txt'

    Copy-Item -LiteralPath (Join-Path $PSScriptRoot $case.fixture) -Destination $inputFile

    $log = Join-Path $folder 'compiler.log'

    $asm = Join-Path $folder 'program.asm'

    $extra = @($case.args | Where-Object { $_ } | ForEach-Object {

        $_.Replace('{input}', $inputFile).Replace('{asm}', $asm).Replace('{log}', $log)

    })

    if ($case.phase -eq 'legacy') {

        $baseArgs = if ($case.PSObject.Properties['arguments']) { $case.arguments } else { @('-in:{input}', '-lex', '-id') }

        $compilerArgs = @($baseArgs | Where-Object { $_ } | ForEach-Object { $_.Replace('{input}', $inputFile) }) + @("-log:$log")

        $asm = $inputFile + '.asm'

    } else {

        $compilerArgs = @("-in:$inputFile", "-log:$log", "-out:$asm") + $extra

    }

    if ($case.phase -ne 'legacy' -and $case.PSObject.Properties['arguments']) {

        $compilerArgs = @($case.arguments | ForEach-Object {

            $_.Replace('{input}', $inputFile).Replace('{asm}', $asm).Replace('{log}', $log)

        })

    }

    $compile = Invoke-Program $compiler $compilerArgs $folder

    Save-Output $folder 'compiler' $compile

    $logText = if (Test-Path -LiteralPath $log) { [IO.File]::ReadAllText($log, $encoding) } else { '' }

    $msg = $compile.Out + $lf + $compile.Err + $lf + $logText

    $codes = @([regex]::Matches($msg, '(?m)(?:Ошибка\s+(\d+)\s*:|^\s*(6\d\d):\s*строка)') |

        ForEach-Object { if ($_.Groups[1].Success) { [int]$_.Groups[1].Value } else { [int]$_.Groups[2].Value } } |

        Sort-Object -Unique)

    if ($case.preserveInput -and (

        -not (Test-Path -LiteralPath $inputFile -PathType Leaf) -or

        [Convert]::ToBase64String([IO.File]::ReadAllBytes($inputFile)) -cne
            [Convert]::ToBase64String([IO.File]::ReadAllBytes((Join-Path $PSScriptRoot $case.fixture)))

    )) { return 'исходник в тестовой копии был изменен' }

    if ($compile.Exit -eq 'timeout') { return 'транслятор не завершился за 15 секунд' }

    if ($case.code -ne 0) {

        if ($compile.Exit -eq 1 -and ($codes -contains [int]$case.code -or ($case.code -eq -1 -and $codes.Count))) { return '' }

        return "ожидалась диагностика $($case.code), выход $($compile.Exit), коды [$($codes -join ', ')]"

    }

    if ($compile.Exit -ne 0 -or $codes.Count -or -not (Test-Path -LiteralPath $asm)) {

        return "трансляция, ожидался ASM, выход $($compile.Exit), коды [$($codes -join ', ')]"

    }

    foreach ($part in $case.logContains) {

        if ($part -and -not $msg.Contains($part)) { return "нет ожидаемой строки: $part" }

    }

    if (-not $runtime) { return '' }

    if ($backendSetupError) { return $backendSetupError }

    $assembled = Invoke-Program $ml @('/nologo','/c','/coff','/Foprogram.obj','program.asm') $folder

    Save-Output $folder 'masm' $assembled

    if ($assembled.Exit -ne 0) { return "MASM, выход $($assembled.Exit): $(($assembled.Out + ' ' + $assembled.Err).Trim() -replace '\r?\n', ' | ')" }

    $linked = Invoke-Program $link @('/nologo','/subsystem:console','/out:program.exe','program.obj',$libraryPath,'kernel32.lib','ucrt.lib','vcruntime.lib') $folder

    Save-Output $folder 'link' $linked

    if ($linked.Exit -ne 0) { return "линковка, выход $($linked.Exit): $(($linked.Out + ' ' + $linked.Err).Trim())" }

    $executed = Invoke-Program (Join-Path $folder 'program.exe') @() $folder $case.input

    Save-Output $folder 'program' $executed

    $runtimeExit = [int]$case.runtimeExit

    if ($executed.Exit -ne $runtimeExit) { return "EXE, ожидался выход $runtimeExit, получено $($executed.Exit)" }

    if ($case.PSObject.Properties['output']) {

        $expected = if ($case.output.Count) { ($case.output -join $lf) + $lf } else { '' }

        $actual = $executed.Out.Replace($crlf,$lf)

        if ($actual -cne $expected) {

            return "вывод, ожидалось [$($expected.Replace($lf,'\n'))], получено [$($actual.Replace($lf,'\n'))]"

        }

    }

    if ($case.outputPattern -and $executed.Out -cnotmatch $case.outputPattern) { return "вывод вне ожидаемого шаблона: $($executed.Out.Trim())" }

    foreach ($part in $case.stdoutContains) {

        if ($part -and -not $executed.Out.Contains($part)) { return "нет строки в выводе: $part" }

    }

    foreach ($part in $case.stderrContains) {

        if ($part -and -not $executed.Err.Contains($part)) { return "нет сообщения об ошибке: $part" }

    }

    if (-not $case.stderrContains -and $executed.Err) { return "лишнее сообщение об ошибке: $($executed.Err.Trim())" }

    return ''

}



$all = Get-Content -LiteralPath (Join-Path $PSScriptRoot 'cases.json') -Raw -Encoding UTF8 | ConvertFrom-Json

$selected = if ($Step -eq 0) { @(1..7 | ForEach-Object {

    $currentStep = $_

    $all | Where-Object step -eq $currentStep

}) } else { @($all | Where-Object step -eq $Step) }

if (@($selected.id | Sort-Object -Unique).Count -ne $selected.Count) { throw 'Повторяющийся ID теста.' }



$backendSetupError = ''

if ($selected.phase -contains 'runtime') {

    try {

        $libraryPath = (Resolve-Path -LiteralPath (Join-Path (Split-Path -Parent $compiler) 'ZDNLib.lib')).Path

        Initialize-Masm

        $ml = (Get-Command ml.exe -ErrorAction Stop).Source

        $link = (Get-Command link.exe -ErrorAction Stop).Source

        Write-Host "Библиотека: $libraryPath"

    } catch { $backendSetupError = "Не удалось запустить MASM x86: $($_.Exception.Message)" }

}

$results = foreach ($case in $selected) {

    try { $reason = Test-Case $case ($case.phase -eq 'runtime') }

    catch { $reason = "ошибка запуска теста: $($_.Exception.Message)" }

    $status = if ($reason) { 'СБОЙ' } else { 'OK' }

    $expectation = if ($case.code) { "ошибка $($case.code)" } elseif ($case.runtimeExit) { 'ошибка при запуске EXE' } else { 'успех' }

    Write-Host ("{0,-4} ШАГ {1} {2}: {3} [{4}] {5}" -f $status, $case.step, $case.id, $case.title, $expectation, $reason)

    [pscustomobject]@{ Status = $status; Step = $case.step; Id = $case.id; File = $case.fixture; Title = $case.title; Expected = $expectation; Reason = $reason }

}

$results | Export-Csv -LiteralPath (Join-Path $runs 'results.csv') -Encoding UTF8 -NoTypeInformation

$passed = @($results | Where-Object Status -eq 'OK').Count

Write-Host "Прошли: $passed из $($selected.Count)"

Write-Host "Протоколы: $runs"

foreach ($group in $results | Group-Object Step) {

    $ok = @($group.Group | Where-Object Status -eq 'OK').Count

    Write-Host "Шаг $($group.Name): $ok из $($group.Count)"

}

if ($passed -ne $selected.Count) { exit 1 }

exit 0

