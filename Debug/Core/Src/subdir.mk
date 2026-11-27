################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (9-2020-q2-update)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/app_tasks.c \
../Core/Src/automaticfsm.c \
../Core/Src/button.c \
../Core/Src/dht20.c \
../Core/Src/display.c \
../Core/Src/global.c \
../Core/Src/lcd.c \
../Core/Src/main.c \
../Core/Src/manualfsm.c \
../Core/Src/phasefsm.c \
../Core/Src/scheduler_o1.c \
../Core/Src/stm32f1xx_hal_msp.c \
../Core/Src/stm32f1xx_it.c \
../Core/Src/syscalls.c \
../Core/Src/sysmem.c \
../Core/Src/system_stm32f1xx.c \
../Core/Src/traffic_light.c 

OBJS += \
./Core/Src/app_tasks.o \
./Core/Src/automaticfsm.o \
./Core/Src/button.o \
./Core/Src/dht20.o \
./Core/Src/display.o \
./Core/Src/global.o \
./Core/Src/lcd.o \
./Core/Src/main.o \
./Core/Src/manualfsm.o \
./Core/Src/phasefsm.o \
./Core/Src/scheduler_o1.o \
./Core/Src/stm32f1xx_hal_msp.o \
./Core/Src/stm32f1xx_it.o \
./Core/Src/syscalls.o \
./Core/Src/sysmem.o \
./Core/Src/system_stm32f1xx.o \
./Core/Src/traffic_light.o 

C_DEPS += \
./Core/Src/app_tasks.d \
./Core/Src/automaticfsm.d \
./Core/Src/button.d \
./Core/Src/dht20.d \
./Core/Src/display.d \
./Core/Src/global.d \
./Core/Src/lcd.d \
./Core/Src/main.d \
./Core/Src/manualfsm.d \
./Core/Src/phasefsm.d \
./Core/Src/scheduler_o1.d \
./Core/Src/stm32f1xx_hal_msp.d \
./Core/Src/stm32f1xx_it.d \
./Core/Src/syscalls.d \
./Core/Src/sysmem.d \
./Core/Src/system_stm32f1xx.d \
./Core/Src/traffic_light.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/%.o: ../Core/Src/%.c Core/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

