echo off
rem ***************************************
rem Running this script by double clicking
rem ***************************************
rem This Windows batch script will run 
rem L1Sol.exe on each of the test scripts found
rem in ..\TestScripts\ folder, sending the output
rem to the file outputFileL1Sol.txt
rem ***************************************

rem ***************************************
rem Running this script from a Windows cmd prompt
rem ***************************************
rem If you run this from a command prompt you may supply 2 command line parameters
rem 1st parameter: must be a .exe file, e.g., L1.exe or L1Sol.exe
rem 2nd parameter: must be a .txt file, e.g., outputL1.txt or outputL1Sol.txt
rem ***************************************

rem Check for command line parameters
if [%1]==[] (set exeFile="L1Sol.exe") else (set exeFile=%1)
if [%2]==[] (set outputFile="outputFileL1Sol.txt") else (set outputFile=%2)

echo Running Test Scripts > %outputFile%
for /r %%i in (..\TestScripts\*.txt) do (
        echo run script: %%i
	echo ### >> %outputFile%
	echo run script: %%i >> %outputFile%
	echo *** >>%outputFile%
	%exeFile% noMenu < %%i >> %outputFile%
)



