echo off
rem ******************
rem Runs L2Sol.dll test scripts
rem L2Sol.dll is the solution to L2 lab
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
rem Now run L2Sol.dll generated from both Release configuration
rem ******************
echo Run L2Sol.dll test cases generated from Release configuration
echo On UT01Constructor (in Release configuration)
"C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\TestWindow\vstest.console.exe" L2Sol-Release.dll /Tests:UT01Constructor /Logger:Console;Verbosity=normal | findstr "UT incoming outgoing Passed: failed" | findstr /V "\[" > solutionOutput-Release.txt
echo On UT02Clear (in Release configuration)
"C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\TestWindow\vstest.console.exe" L2Sol-Release.dll /Tests:UT02Clear /Logger:Console;Verbosity=normal | findstr "UT incoming outgoing Passed: failed" | findstr /V "\[" >> solutionOutput-Release.txt
echo On UT03TransferFrom (in Release configuration)
"C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\TestWindow\vstest.console.exe" L2Sol-Release.dll /Tests:UT03TransferFrom /Logger:Console;Verbosity=normal | findstr "UT incoming outgoing Passed: failed" | findstr /V "\["   >> solutionOutput-Release.txt
echo On UT04Assignment (in Release configuration)
"C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\TestWindow\vstest.console.exe" L2Sol-Release.dll /Tests:UT04Assignment /Logger:Console;Verbosity=normal | findstr "UT incoming outgoing Passed: failed" | findstr /V "\["   >> solutionOutput-Release.txt
echo On UT05Add (in Release configuration)
"C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\TestWindow\vstest.console.exe" L2Sol-Release.dll /Tests:UT05Add /Logger:Console;Verbosity=normal | findstr "UT incoming outgoing Passed: failed" | findstr /V "\["   >> solutionOutput-Release.txt
echo On UT06Remove (in Release configuration)
"C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\TestWindow\vstest.console.exe" L2Sol-Release.dll /Tests:UT06Remove /Logger:Console;Verbosity=normal | findstr "UT incoming outgoing Passed: failed" | findstr /V "\["   >> solutionOutput-Release.txt
echo On UT07ReplaceEntry (in Release configuration)
"C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\TestWindow\vstest.console.exe" L2Sol-Release.dll /Tests:UT07ReplaceEntry /Logger:Console;Verbosity=normal | findstr "UT incoming outgoing Passed: failed" | findstr /V "\["   >> solutionOutput-Release.txt
echo On UT08Entry (in Release configuration)
"C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\TestWindow\vstest.console.exe" L2Sol-Release.dll /Tests:UT08Entry /Logger:Console;Verbosity=normal | findstr "UT incoming outgoing Passed: failed" | findstr /V "\["   >> solutionOutput-Release.txt
echo On UT09Append (in Release configuration)
"C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\TestWindow\vstest.console.exe" L2Sol-Release.dll /Tests:UT09Append /Logger:Console;Verbosity=normal | findstr "UT incoming outgoing Passed: failed" | findstr /V "\["   >> solutionOutput-Release.txt
echo On UT10Split (in Release configuration)
"C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\TestWindow\vstest.console.exe" L2Sol-Release.dll /Tests:UT10Split /Logger:Console;Verbosity=normal | findstr "UT incoming outgoing Passed: failed" | findstr /V "\["   >> solutionOutput-Release.txt
echo On UT11Length (in Release configuration)
"C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\TestWindow\vstest.console.exe" L2Sol-Release.dll /Tests:UT11Length /Logger:Console;Verbosity=normal | findstr "UT incoming outgoing Passed: failed" | findstr /V "\["   >> solutionOutput-Release.txt
echo Finished Release configuration


rem ******************
rem Now run L2Sol.dll generated from Debug configuration
rem ******************
echo Run L2Sol.dll test cases generated from Debug configuration
echo On UT01Constructor (in Debug configuration)
"C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\TestWindow\vstest.console.exe" L2Sol-Debug.dll /Tests:UT01Constructor /Logger:Console;Verbosity=normal | findstr "UT incoming outgoing Passed: failed" | findstr /V "\["   > solutionOutput-Debug.txt
echo On UT02Clear (in Debug configuration)
"C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\TestWindow\vstest.console.exe" L2Sol-Debug.dll /Tests:UT02Clear /Logger:Console;Verbosity=normal | findstr "UT incoming outgoing Passed: failed" | findstr /V "\["   >> solutionOutput-Debug.txt
echo On UT03TransferFrom (in Debug configuration)
"C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\TestWindow\vstest.console.exe" L2Sol-Debug.dll /Tests:UT03TransferFrom /Logger:Console;Verbosity=normal | findstr "UT incoming outgoing Passed: failed" | findstr /V "\["   >> solutionOutput-Debug.txt
echo On UT04Assignment (in Debug configuration)
"C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\TestWindow\vstest.console.exe" L2Sol-Debug.dll /Tests:UT04Assignment /Logger:Console;Verbosity=normal | findstr "UT incoming outgoing Passed: failed" | findstr /V "\["   >> solutionOutput-Debug.txt
echo On UT05Add (in Debug configuration)
"C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\TestWindow\vstest.console.exe" L2Sol-Debug.dll /Tests:UT05Add /Logger:Console;Verbosity=normal | findstr "UT incoming outgoing Passed: failed" | findstr /V "\["   >> solutionOutput-Debug.txt
echo On UT06Remove (in Debug configuration)
"C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\TestWindow\vstest.console.exe" L2Sol-Debug.dll /Tests:UT06Remove /Logger:Console;Verbosity=normal | findstr "UT incoming outgoing Passed: failed" | findstr /V "\["   >> solutionOutput-Debug.txt
echo On UT07ReplaceEntry (in Debug configuration)
"C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\TestWindow\vstest.console.exe" L2Sol-Debug.dll /Tests:UT07ReplaceEntry /Logger:Console;Verbosity=normal | findstr "UT incoming outgoing Passed: failed" | findstr /V "\["   >> solutionOutput-Debug.txt
echo On UT08Entry (in Debug configuration)
"C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\TestWindow\vstest.console.exe" L2Sol-Debug.dll /Tests:UT08Entry /Logger:Console;Verbosity=normal | findstr "UT incoming outgoing Passed: failed" | findstr /V "\["   >> solutionOutput-Debug.txt
echo On UT09Append (in Debug configuration)
"C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\TestWindow\vstest.console.exe" L2Sol-Debug.dll /Tests:UT09Append /Logger:Console;Verbosity=normal | findstr "UT incoming outgoing Passed: failed" | findstr /V "\["   >> solutionOutput-Debug.txt
echo On UT10Split (in Debug configuration)
"C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\TestWindow\vstest.console.exe" L2Sol-Debug.dll /Tests:UT10Split /Logger:Console;Verbosity=normal | findstr "UT incoming outgoing Passed: failed" | findstr /V "\["   >> solutionOutput-Debug.txt
echo On UT11Length (in Debug configuration)
"C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\TestWindow\vstest.console.exe" L2Sol-Debug.dll /Tests:UT11Length /Logger:Console;Verbosity=normal | findstr "UT incoming outgoing Passed: failed" | findstr /V "\["   >> solutionOutput-Debug.txt
echo Finished Debug Configuration
