Overview:
=========
The following batch files (.bat files listed below) use the VS2026 tool called vstest.console.exe
vstest.console.exe can run the test cases that have been compiled and stored in a .dll file
vstest.console.exe does not need VS2026 running

Details:
========
1) The batch file beginning with 01 runs vstest.console.exe on L2Sol.dll in both Debug and Release configurations

2) Batch files 02 and 04 run vstest.console.exe on your L2.dll
   02 batch file runs vstest.console.exe your Release version of L2.dll
   04 batch file runs vstest.console.exe your Debug version of L2.dll

3) Batch files 03 and 05 run the fc command
   03 runs FC to compare L2Sol output against your L2 output   

Files in this folder:
=====================
L2Sol-Release.dll               "gold standard" for how L2 test cases are expected to work in Release configuration
L2Sol-Debug.dll                 "gold standard" for how L2 test cases are expected to work in Debug configuration

01-runTests-L2Sol-dll.bat       creates both solutionOutput-Debug.txt and solutionOutput-Release.txt using the L2Sol dll files
02-runTests-L2-Release-dll.bat  creates yourOutput-Release.txt using your L2.dll in release configuration
03-runFC-Release.bat            creates FCdiffs-Release.txt from: FC yourOutput-Release.txt solutionOutput-Release.txt
04-runTests-L2-Debug-dll.bat    creates yourOutput-Debug.txt using your L2.dll in debug configuration
05-runFC-Debug.bat              creates FCdiffs-Debug.txt from: FC yourOutput-Debug.txt solutionOutput-Debug.txt

FCdiffs-Debug.txt               created by running FC yourOutput-Debug.txt solutionOutput-Debug.txt
FCdiffs-Release.txt             created by running FC yourOutput-Release.txt solutionOutput-Release.txt

Goal:
=====
Both FCdiffs-Debug.txt and FCdiffs-Release.txt contain the following line:
FC: no differences encountered


