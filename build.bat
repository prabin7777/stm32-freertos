@echo off
setlocal

set CC=C:\arm\bin\arm-none-eabi-gcc.exe
set FLAGS=-mcpu=cortex-m3 -mthumb -g3 -O0 -DSTM32F103xB -DUSE_HAL_DRIVER -DSTM32F1 -DSTM32 -DSTM32F103RBTx -DNUCLEO_F103RB -DDEBUG -DUSE_RTOS_SYSTICK -IHAL_Driver/Inc/Legacy -IMiddlewares/Third_Party/FreeRTOS/Source/include -IMiddlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM3 -Iinc -ICMSIS/device -ICMSIS/core -IMiddlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS -IHAL_Driver/Inc

mkdir Debug 2>nul

echo [COMPILE] src/main.c
%CC% %FLAGS% -c src/main.c -o Debug/main.o
if errorlevel 1 ( echo FAIL: main.c & goto :error )

echo [COMPILE] src/ClockConfig.c
%CC% %FLAGS% -c src/ClockConfig.c -o Debug/ClockConfig.o
if errorlevel 1 ( echo FAIL: ClockConfig.c & goto :error )

echo [COMPILE] src/stm32f1xx_it.c
%CC% %FLAGS% -c src/stm32f1xx_it.c -o Debug/stm32f1xx_it.o
if errorlevel 1 ( echo FAIL: stm32f1xx_it.c & goto :error )

echo [COMPILE] src/syscalls.c
%CC% %FLAGS% -c src/syscalls.c -o Debug/syscalls.o
if errorlevel 1 ( echo FAIL: syscalls.c & goto :error )

echo [COMPILE] src/system_stm32f1xx.c
%CC% %FLAGS% -c src/system_stm32f1xx.c -o Debug/system.o
if errorlevel 1 ( echo FAIL: system_stm32f1xx.c & goto :error )

echo [COMPILE] HAL: stm32f1xx_hal.c
%CC% %FLAGS% -c HAL_Driver/Src/stm32f1xx_hal.c -o Debug/hal.o
if errorlevel 1 ( echo FAIL: hal & goto :error )

echo [COMPILE] HAL: stm32f1xx_hal_cortex.c
%CC% %FLAGS% -c HAL_Driver/Src/stm32f1xx_hal_cortex.c -o Debug/cortex.o
if errorlevel 1 ( echo FAIL: cortex & goto :error )

echo [COMPILE] HAL: stm32f1xx_hal_rcc.c
%CC% %FLAGS% -c HAL_Driver/Src/stm32f1xx_hal_rcc.c -o Debug/rcc.o
if errorlevel 1 ( echo FAIL: rcc & goto :error )

echo [COMPILE] HAL: stm32f1xx_hal_rcc_ex.c
%CC% %FLAGS% -c HAL_Driver/Src/stm32f1xx_hal_rcc_ex.c -o Debug/rcc_ex.o
if errorlevel 1 ( echo FAIL: rcc_ex & goto :error )

echo [COMPILE] HAL: stm32f1xx_hal_gpio.c
%CC% %FLAGS% -c HAL_Driver/Src/stm32f1xx_hal_gpio.c -o Debug/gpio.o
if errorlevel 1 ( echo FAIL: gpio & goto :error )

echo [COMPILE] HAL: stm32f1xx_hal_gpio_ex.c
%CC% %FLAGS% -c HAL_Driver/Src/stm32f1xx_hal_gpio_ex.c -o Debug/gpio_ex.o
if errorlevel 1 ( echo FAIL: gpio_ex & goto :error )

echo [COMPILE] HAL: stm32f1xx_hal_dma.c
%CC% %FLAGS% -c HAL_Driver/Src/stm32f1xx_hal_dma.c -o Debug/dma.o
if errorlevel 1 ( echo FAIL: dma & goto :error )

echo [COMPILE] HAL: stm32f1xx_hal_uart.c
%CC% %FLAGS% -c HAL_Driver/Src/stm32f1xx_hal_uart.c -o Debug/uart.o
if errorlevel 1 ( echo FAIL: uart & goto :error )

echo [COMPILE] HAL: stm32f1xx_hal_pwr.c
%CC% %FLAGS% -c HAL_Driver/Src/stm32f1xx_hal_pwr.c -o Debug/pwr.o
if errorlevel 1 ( echo FAIL: pwr & goto :error )

echo [COMPILE] HAL: stm32f1xx_hal_flash.c
%CC% %FLAGS% -c HAL_Driver/Src/stm32f1xx_hal_flash.c -o Debug/flash.o
if errorlevel 1 ( echo FAIL: flash & goto :error )

echo [COMPILE] HAL: stm32f1xx_hal_flash_ex.c
%CC% %FLAGS% -c HAL_Driver/Src/stm32f1xx_hal_flash_ex.c -o Debug/flash_ex.o
if errorlevel 1 ( echo FAIL: flash_ex & goto :error )

echo [COMPILE] FreeRTOS: croutine.c
%CC% %FLAGS% -c Middlewares/Third_Party/FreeRTOS/Source/croutine.c -o Debug/croutine.o
if errorlevel 1 ( echo FAIL: croutine & goto :error )

echo [COMPILE] FreeRTOS: event_groups.c
%CC% %FLAGS% -c Middlewares/Third_Party/FreeRTOS/Source/event_groups.c -o Debug/event_groups.o
if errorlevel 1 ( echo FAIL: event_groups & goto :error )

echo [COMPILE] FreeRTOS: list.c
%CC% %FLAGS% -c Middlewares/Third_Party/FreeRTOS/Source/list.c -o Debug/list.o
if errorlevel 1 ( echo FAIL: list & goto :error )

echo [COMPILE] FreeRTOS: queue.c
%CC% %FLAGS% -c Middlewares/Third_Party/FreeRTOS/Source/queue.c -o Debug/queue.o
if errorlevel 1 ( echo FAIL: queue & goto :error )

echo [COMPILE] FreeRTOS: tasks.c
%CC% %FLAGS% -c Middlewares/Third_Party/FreeRTOS/Source/tasks.c -o Debug/tasks.o
if errorlevel 1 ( echo FAIL: tasks & goto :error )

echo [COMPILE] FreeRTOS: timers.c
%CC% %FLAGS% -c Middlewares/Third_Party/FreeRTOS/Source/timers.c -o Debug/timers.o
if errorlevel 1 ( echo FAIL: timers & goto :error )

echo [COMPILE] FreeRTOS: cmsis_os.c
%CC% %FLAGS% -c Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS/cmsis_os.c -o Debug/cmsis_os.o
if errorlevel 1 ( echo FAIL: cmsis_os & goto :error )

echo [COMPILE] FreeRTOS: port.c
%CC% %FLAGS% -c Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM3/port.c -o Debug/port.o
if errorlevel 1 ( echo FAIL: port & goto :error )

echo [COMPILE] FreeRTOS: heap_4.c
%CC% %FLAGS% -c Middlewares/Third_Party/FreeRTOS/Source/portable/MemMang/heap_4.c -o Debug/heap_4.o
if errorlevel 1 ( echo FAIL: heap_4 & goto :error )

echo [ASSEMBLE] startup_stm32f103xb.s
%CC% -mcpu=cortex-m3 -mthumb -g3 -c startup/startup_stm32f103xb.s -o Debug/startup.o
if errorlevel 1 ( echo FAIL: startup & goto :error )

echo [LINK] FreeRTOSTest.elf
%CC% -mcpu=cortex-m3 -mthumb -T LinkerScript.ld -Wl,-Map=Debug/FreeRTOSTest.map --specs=nano.specs --specs=nosys.specs -Wl,--gc-sections ^
  Debug/main.o Debug/ClockConfig.o Debug/stm32f1xx_it.o Debug/syscalls.o Debug/system.o ^
  Debug/hal.o Debug/cortex.o Debug/rcc.o Debug/rcc_ex.o Debug/gpio.o Debug/gpio_ex.o ^
  Debug/dma.o Debug/uart.o Debug/pwr.o Debug/flash.o Debug/flash_ex.o ^
  Debug/croutine.o Debug/event_groups.o Debug/list.o Debug/queue.o Debug/tasks.o ^
  Debug/timers.o Debug/cmsis_os.o Debug/port.o Debug/heap_4.o Debug/startup.o ^
  -o Debug/FreeRTOSTest.elf
if errorlevel 1 ( echo FAIL: link & goto :error )

echo [BIN] Generating .bin
C:\arm\bin\arm-none-eabi-objcopy.exe -O binary Debug/FreeRTOSTest.elf Debug/FreeRTOSTest.bin

echo [SIZE]
C:\arm\bin\arm-none-eabi-size.exe Debug/FreeRTOSTest.elf

echo BUILD_SUCCESS
goto :eof

:error
echo BUILD_FAILED
exit /b 1
