@echo off
chcp 65001 >nul
setlocal

set "ROOT=%~dp0"
set "BIN=D:\KeilC251\C251\BIN"
set "A251=%BIN%\A251.exe"
set "C251=%BIN%\C251.exe"
set "L251=%BIN%\L251.exe"
set "OH251=%BIN%\OH251.exe"

for %%T in ("%A251%" "%C251%" "%L251%" "%OH251%") do (
  if not exist %%T (
    echo Cannot find tool: %%~T
    exit /b 2
  )
)

pushd "%ROOT%Project\mdk" || exit /b 2
if not exist out_file mkdir out_file
del /q out_file\*.obj out_file\*.lst out_file\DRIVER_BOARD_TEST* 2>nul

call :assemble "..\..\Libraries\zf_common\START251.A51" START251 || goto :failed
call :assemble "..\..\Libraries\zf_common\stc32g_isr.asm" stc32g_isr || goto :failed

call :compile "..\..\Libraries\zf_common\zf_common_clock.c" zf_common_clock || goto :failed
call :compile "..\..\Libraries\zf_common\zf_common_debug.c" zf_common_debug || goto :failed
call :compile "..\..\Libraries\zf_common\zf_common_fifo.c" zf_common_fifo || goto :failed
call :compile "..\..\Libraries\zf_common\zf_common_typedef.c" zf_common_typedef || goto :failed
call :compile "..\..\Libraries\zf_common\zf_common_interrupt.c" zf_common_interrupt || goto :failed
call :compile "..\..\Libraries\zf_driver\zf_driver_delay.c" zf_driver_delay || goto :failed
call :compile "..\..\Libraries\zf_driver\zf_driver_gpio.c" zf_driver_gpio || goto :failed
call :compile "..\..\Libraries\zf_driver\zf_driver_pwm.c" zf_driver_pwm || goto :failed
call :compile "..\..\Libraries\zf_driver\zf_driver_timer.c" zf_driver_timer || goto :failed
call :compile "..\..\Libraries\zf_driver\zf_driver_uart.c" zf_driver_uart || goto :failed
call :compile "..\user\main.c" main || goto :failed

"%L251%" @LINK_DRIVER_BOARD_TEST.lnp
if errorlevel 1 goto :failed

"%OH251%" ".\out_file\DRIVER_BOARD_TEST" HEXFILE(".\out_file\DRIVER_BOARD_TEST.hex") HEX
if errorlevel 1 goto :failed

echo.
echo Build complete: Project\mdk\out_file\DRIVER_BOARD_TEST.hex
popd
exit /b 0

:assemble
"%A251%" %1 MODSRC INCDIR("..\..\Libraries\zf_common") SET(XSMALL) DEBUG PRINT(".\out_file\%~2.lst") OBJECT(".\out_file\%~2.obj") EP
exit /b %errorlevel%

:compile
"%C251%" %1 XSMALL WARNINGLEVEL(3) OPTIMIZE(9,SIZE) INCDIR("..\..\Libraries\zf_common;..\..\Libraries\zf_driver;..\user") DEBUG PRINT(".\out_file\%~2.lst") TABS(2) OBJECT(".\out_file\%~2.obj")
exit /b %errorlevel%

:failed
set "BUILD_RC=%errorlevel%"
echo.
echo Build failed with code %BUILD_RC%.
popd
exit /b %BUILD_RC%
