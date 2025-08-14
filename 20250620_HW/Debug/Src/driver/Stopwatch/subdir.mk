################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Src/driver/Stopwatch/StopWatch.c 

OBJS += \
./Src/driver/Stopwatch/StopWatch.o 

C_DEPS += \
./Src/driver/Stopwatch/StopWatch.d 


# Each subdirectory must supply rules for building sources it contributes
Src/driver/Stopwatch/%.o Src/driver/Stopwatch/%.su Src/driver/Stopwatch/%.cyclo: ../Src/driver/Stopwatch/%.c Src/driver/Stopwatch/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F4 -DSTM32F411RETx -c -I../Inc -I"C:/STM32_Harman/20250620_HW/Src/driver/Button" -I"C:/STM32_Harman/20250620_HW/Src/driver/Clock" -I"C:/STM32_Harman/20250620_HW/Src/driver/FND" -I"C:/STM32_Harman/20250620_HW/Src/driver/GPIO" -I"C:/STM32_Harman/20250620_HW/Src/driver/LedBar" -I"C:/STM32_Harman/20250620_HW/Src/driver/Stopwatch" -I"C:/STM32_Harman/20250620_HW/Src/driver/SystemClock" -I"C:/STM32_Harman/20250620_HW/Src/driver/SysTick" -I"C:/STM32_Harman/20250620_HW/Src/driver/TIM" -I"C:/STM32_Harman/20250620_HW/Src/ap" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Src-2f-driver-2f-Stopwatch

clean-Src-2f-driver-2f-Stopwatch:
	-$(RM) ./Src/driver/Stopwatch/StopWatch.cyclo ./Src/driver/Stopwatch/StopWatch.d ./Src/driver/Stopwatch/StopWatch.o ./Src/driver/Stopwatch/StopWatch.su

.PHONY: clean-Src-2f-driver-2f-Stopwatch

