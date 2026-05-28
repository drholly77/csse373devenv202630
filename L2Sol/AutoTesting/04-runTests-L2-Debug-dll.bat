echo off
rem ******************
rem Runs runs L2.dll test scripts
rem ******************


rem ******************
rem First check to see if the MS executable vstest.console.exe can be found
rem   if not echo a message and exit
rem   if yes then proceed to run test scripts
rem ******************
IF NOT EXIST "C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\TestWindow\vstest.console.exe" (
   echo This batch file needs to run: vstest.console.exe
   echo Use Windows File Explorer to find it on your machine
   echo Once you find it, note down its pathname
   echo Then edit this batch file by fixing the pathname to vstest.console.exe
   pause
   exit
)

rem ******************
rem First check to see L2.dll exists in the L2\x64\Debug folder 
rem   if not echo a message and exit
rem   if yes then proceed to run test scripts from L2\x64\Debug\L2.dll
rem ******************
IF NOT EXIST "..\x64\Debug\L2.dll" (
  echo Go back to VS2026 and build L2 in Debug configuration
  echo This will cause VS2026 to create L2.dll in the L2\x64\Debug folder
  echo L2.dll is required by this batch file
  pause
  exit
) else (
echo Run L2.dll test cases generated from Debug configuration
echo On UT01Constructor (in Debug configuration)
"C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\TestWindow\vstest.console.exe" ..\x64\Debug\L2.dll /Tests:UT01Constructor /Logger:Console;Verbosity=normal | findstr "UT incoming outgoing Passed: failed" | findstr /V "\["   > yourOutput-Debug.txt
echo On UT02Clear (in Debug configuration)
"C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\TestWindow\vstest.console.exe" ..\x64\Debug\L2.dll /Tests:UT02Clear /Logger:Console;Verbosity=normal | findstr "UT incoming outgoing Passed: failed" | findstr /V "\["   >> yourOutput-Debug.txt
echo On UT03TransferFrom (in Debug configuration)
"C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\TestWindow\vstest.console.exe" ..\x64\Debug\L2.dll /Tests:UT03TransferFrom /Logger:Console;Verbosity=normal | findstr "UT incoming outgoing Passed: failed" | findstr /V "\["   >> yourOutput-Debug.txt
echo On UT04Assignment (in Debug configuration)
"C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\TestWindow\vstest.console.exe" ..\x64\Debug\L2.dll /Tests:UT04Assignment /Logger:Console;Verbosity=normal | findstr "UT incoming outgoing Passed: failed" | findstr /V "\["   >> yourOutput-Debug.txt
echo On UT05Add (in Debug configuration)
"C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\TestWindow\vstest.console.exe" ..\x64\Debug\L2.dll /Tests:UT05Add /Logger:Console;Verbosity=normal | findstr "UT incoming outgoing Passed: failed" | findstr /V "\["   >> yourOutput-Debug.txt
echo On UT06Remove (in Debug configuration)
"C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\TestWindow\vstest.console.exe" ..\x64\Debug\L2.dll /Tests:UT06Remove /Logger:Console;Verbosity=normal | findstr "UT incoming outgoing Passed: failed" | findstr /V "\["   >> yourOutput-Debug.txt
echo On UT07ReplaceEntry (in Debug configuration)
"C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\TestWindow\vstest.console.exe" ..\x64\Debug\L2.dll /Tests:UT07ReplaceEntry /Logger:Console;Verbosity=normal | findstr "UT incoming outgoing Passed: failed" | findstr /V "\["   >> yourOutput-Debug.txt
echo On UT08Entry (in Debug configuration)
"C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\TestWindow\vstest.console.exe" ..\x64\Debug\L2.dll /Tests:UT08Entry /Logger:Console;Verbosity=normal | findstr "UT incoming outgoing Passed: failed" | findstr /V "\["   >> yourOutput-Debug.txt
echo On UT09Append (in Debug configuration)
"C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\TestWindow\vstest.console.exe" ..\x64\Debug\L2.dll /Tests:UT09Append /Logger:Console;Verbosity=normal | findstr "UT incoming outgoing Passed: failed" | findstr /V "\["   >> yourOutput-Debug.txt
echo On UT10Split (in Debug configuration)
"C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\TestWindow\vstest.console.exe" ..\x64\Debug\L2.dll /Tests:UT10Split /Logger:Console;Verbosity=normal | findstr "UT incoming outgoing Passed: failed" | findstr /V "\["   >> yourOutput-Debug.txt
echo On UT11Length (in Debug configuration)
"C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\TestWindow\vstest.console.exe" ..\x64\Debug\L2.dll /Tests:UT11Length /Logger:Console;Verbosity=normal | findstr "UT incoming outgoing Passed: failed" | findstr /V "\["   >> yourOutput-Debug.txt
echo Finished Debug configuration


)


