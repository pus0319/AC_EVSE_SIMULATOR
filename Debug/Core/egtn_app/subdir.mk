################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (9-2020-q2-update)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/egtn_app/egtn_app_nonos_loop.c 

OBJS += \
./Core/egtn_app/egtn_app_nonos_loop.o 

C_DEPS += \
./Core/egtn_app/egtn_app_nonos_loop.d 


# Each subdirectory must supply rules for building sources it contributes
Core/egtn_app/egtn_app_nonos_loop.o: ../Core/egtn_app/egtn_app_nonos_loop.c Core/egtn_app/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F413xx -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../Core/egtn_config -I../Core/egtn_lib -I../Core/egtn_mw -I../Core/egtn_app -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -MMD -MP -MF"Core/egtn_app/egtn_app_nonos_loop.d" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

