@echo off
setlocal enabledelayedexpansion

set EXE=..\Executable\MathOperationsWithLongFloatNumbers.exe
set REPORT_FILE=report.txt

if exist "%REPORT_FILE%" del "%REPORT_FILE%"

echo TESTING REPORT MATHOPERATIONSWITHLONGFLOATNUMBERS>> "%REPORT_FILE%"
echo %DATE%  %TIME%>> "%REPORT_FILE%"
echo.>> "%REPORT_FILE%"

echo. >> "%REPORT_FILE%"
echo ERROR TESTS>> "%REPORT_FILE%"
echo.>> "%REPORT_FILE%"

set ERR_COUNT=12
set ERR1=Input file not found
set ERR2=Input file is empty
set ERR3=More than one line in input file
set ERR4=Too many tokens in string
set ERR5=Invalid input format
set ERR6=Operands not float
set ERR7=Exponent out of range
set ERR8=Precision out of range
set ERR9=Division by zero
set ERR10=Unsupported operator
set ERR11=Not enough operands
set ERR12=Too many operands

for /L %%i in (1,1,%ERR_COUNT%) do (
    set "INFILE=Input\error%%i.txt"
    set "OUTFILE=Output\output_error%%i.txt"
    set "DESC=!ERR%%i!"
    echo --- Error Test %%i: !DESC! >> "%REPORT_FILE%"
    echo -- Input file: !INFILE! >> "%REPORT_FILE%"
    echo.>> "%REPORT_FILE%"
    echo - Console output: >> "%REPORT_FILE%"
    "%EXE%" "!INFILE!" "!OUTFILE!" >> "%REPORT_FILE%" 2>&1
    echo.>> "%REPORT_FILE%"
    if exist "!OUTFILE!" (
        echo - Output file content: >> "%REPORT_FILE%"
        type "!OUTFILE!" >> "%REPORT_FILE%"
        echo.>> "%REPORT_FILE%"
    ) else (
        echo - Output file not created. >> "%REPORT_FILE%"
        echo.>> "%REPORT_FILE%"
    )
    echo. >> "%REPORT_FILE%"
)

echo.>> "%REPORT_FILE%"
echo ARITHMETIC TESTS>> "%REPORT_FILE%"
echo.>> "%REPORT_FILE%"

set TEST_COUNT=10
set DESC1=Simple subtraction with float numbers
set DESC2=Big numbers subtraction
set DESC3=Multiplication of large decimals
set DESC4=Multiplication of small decimals
set DESC5=Exponentiation with decimal base
set DESC6=Large exponentiation
set DESC7=Division with high precision
set DESC8=Exponentiation of big integer
set DESC9=Division 1 by large number
set DESC10=Division of small floats

for /L %%i in (1,1,%TEST_COUNT%) do (
    set "INFILE=Input\input%%i.txt"
    set "OUTFILE=Output\output%%i.txt"
    set "DESC=!DESC%%i!"
    echo --- Test: !DESC! >> "%REPORT_FILE%"
    echo -- Input file: !INFILE! >> "%REPORT_FILE%"
    echo.>> "%REPORT_FILE%"
    echo - Input data: >> "%REPORT_FILE%"
    type "!INFILE!" >> "%REPORT_FILE%"
    echo.>> "%REPORT_FILE%"
    echo - Console output: >> "%REPORT_FILE%"
    "%EXE%" "!INFILE!" "!OUTFILE!" >> "%REPORT_FILE%" 2>&1
    echo.>> "%REPORT_FILE%"
    if exist "!OUTFILE!" (
        echo - Output file content: >> "%REPORT_FILE%"
        type "!OUTFILE!" >> "%REPORT_FILE%"
        echo.>> "%REPORT_FILE%"
    ) else (
        echo - Output file not created. >> "%REPORT_FILE%"
        echo.>> "%REPORT_FILE%"
    )
    echo. >> "%REPORT_FILE%"
)

echo Testing completed. Report saved to %REPORT_FILE%
pause
endlocal