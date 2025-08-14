################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/driver/Buzzer/buzzer.c 

OBJS += \
./Core/driver/Buzzer/buzzer.o 

C_DEPS += \
./Core/driver/Buzzer/buzzer.d 


# Each subdirectory must supply rules for building sources it contributes
Core/driver/Buzzer/%.o Core/driver/Buzzer/%.su Core/driver/Buzzer/%.cyclo: ../Core/driver/Buzzer/%.c Core/driver/Buzzer/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F411xE -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I"C:/STM32_Harman/20250626_TimeWatch_StopWatch_in_Proc_out_Structure/Core/ap" -I"C:/STM32_Harman/20250626_TimeWatch_StopWatch_in_Proc_out_Structure/Core/driver/Button" -I"C:/STM32_Harman/20250626_TimeWatch_StopWatch_in_Proc_out_Structure/Core/driver/LedBar" -I"C:/STM32_Harman/20250626_TimeWatch_StopWatch_in_Proc_out_Structure/Core/ap/src" -I"C:/STM32_Harman/20250626_TimeWatch_StopWatch_in_Proc_out_Structure/Core/ap/inc" -I"C:/STM32_Harman/20250626_TimeWatch_StopWatch_in_Proc_out_Structure/Core/driver/FND" -I"C:/STM32_Harman/20250626_TimeWatch_StopWatch_in_Proc_out_Structure/Core/driver/LCD" -I"C:/STM32_Harman/20250626_TimeWatch_StopWatch_in_Proc_out_Structure/Core/driver/Buzzer" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-driver-2f-Buzzer

clean-Core-2f-driver-2f-Buzzer:
	-$(RM) ./Core/driver/Buzzer/buzzer.cyclo ./Core/driver/Buzzer/buzzer.d ./Core/driver/Buzzer/buzzer.o ./Core/driver/Buzzer/buzzer.su

.PHONY: clean-Core-2f-driver-2f-Buzzer

