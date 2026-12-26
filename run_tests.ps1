
$tests = @(
    @{
        Name = "Operator precedence"
        File = "tests/precedence.mc"
        Expected = "14`n20"
        ShouldFail = $false
    },
    @{
        Name = "Undefined variable"
        File = "tests/undefined_variable.mc"
        Expected = "Error: Semantic Error at line 2, column 7: Undefined variable: salary"
        ShouldFail = $true
    },
    @{
        Name = "Duplicate variable"
        File = "tests/duplicate_variable.mc"
        Expected = "Error: Semantic Error at line 2, column 5: Duplicate variable: age"
        ShouldFail = $true
    },
    @{
        Name = "Division by zero"
        File = "tests/division_by_zero.mc"
        Expected = "Error: Division by zero"
        ShouldFail = $true
    }
)

$passed = 0

foreach ($test in $tests) {
    $outputFile = [System.IO.Path]::GetTempFileName()

    $command = ".\minic.exe `"$($test.File)`" > `"$outputFile`" 2>&1"
    cmd.exe /c $command

    $exitCode = $LASTEXITCODE
    $actual = (Get-Content $outputFile -Raw -ErrorAction SilentlyContinue)

    if ($null -eq $actual) {
        $actual = ""
    }

    $actual = $actual.Trim()
    Remove-Item $outputFile -ErrorAction SilentlyContinue

    $actualNormalized = $actual -replace '\s+', ' '
    $expectedNormalized = $test.Expected -replace '\s+', ' '

    $correctExit = if ($test.ShouldFail) {
        $exitCode -ne 0
    } else {
        $exitCode -eq 0
    }

    if ($actualNormalized -eq $expectedNormalized -and $correctExit) {
        Write-Host "[PASS] $($test.Name)" -ForegroundColor Green
        $passed++
    }
    else {
        Write-Host "[FAIL] $($test.Name)" -ForegroundColor Red
        Write-Host "Expected: $($test.Expected)"
        Write-Host "Actual: $actual"
        Write-Host "Exit code: $exitCode"
    }
}

Write-Host "`n$passed / $($tests.Count) tests passed"
