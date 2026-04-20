@echo off

REM scons编译执行
echo=
scons

REM 根据结果文件判断是否编译成功
echo=
echo --------------------------------------------
if exist "output\D_HDU260_PBL.elf" (
	echo [32m[Build Success][0m
	echo %date% %time%	%username%		[Build Success]>>log.log
                               REM 编译成功
) else (
		REM 编译失败
)
echo --------------------------------------------

REM CopyAddress执行
echo=
CopyAddress.exe

if exist "output\D_HDU260_PBL_copy.hex" (
	echo [32m[Build Success][0m
	echo %date% %time%	%username%		[Build Success]>>log.log
                               REM 编译成功
) else (
		REM 编译失败
)

REM === 设置路径 ===
set HEXVIEW="D:\HexView\Application\HexView.exe"

REM 输入文件
set FILE1=".\output\D_HDU260_PBL_copy.hex"
set FILE2=".\output\HSM.hex"

REM 输出文件路径
set OUTPUT=".\output\D_HDU260_PBL_copy.hex"

echo === Starting HEX merge using Vector HexView ===

%HEXVIEW% /S /MT:%FILE1%+"%FILE2%" /XI:32 -o %OUTPUT%

echo === Merge completed. Output: %OUTPUT%
pause