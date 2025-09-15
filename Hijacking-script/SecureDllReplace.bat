@echo off

REM Step 1: Rename the real secure DLL to a temporary name
REN "..\Bin\Release\SecureLib-real.dll" "SecureLib-temp.dll"

REM Step 2: Rename the fake DLL to the real secure DLL's name
REN "..\Bin\Release\SecureLib-fake.dll" "SecureLib-real.dll"

REM Step 3: Rename the temporary DLL to the fake DLL's original name
REN "..\Bin\Release\SecureLib-temp.dll" "SecureLib-fake.dll"

PAUSE
