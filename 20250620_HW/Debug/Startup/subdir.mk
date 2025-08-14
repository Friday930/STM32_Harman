################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
S_SRCS += \
../Startup/startup_stm32f411retx.s 

OBJS += \
./Startup/startup_stm32f411retx.o 

S_DEPS += \
./Startup/startup_stm32f411retx.d 


# Each subdirectory must supply rules for building sources it contributes
Startup/%.o: ../Startup/%.s Startup/subdir.mk
	arm-none-eabi-gcc -mcpu=cortex-m4 -g3 -DDEBUG -c -I"C:/STM32_Harman/20250620_HW/Src/driver/Button" -I"C:/STM32_Harman/20250620_HW/Src/driver/Clock" -I"C:/STM32_Harman/20250620_HW/Src/driver/FND" -I"C:/STM32_Harman/20250620_HW/Src/driver/GPIO" -I"C:/STM32_Harman/20250620_HW/Src/driver/LedBar" -I"C:/STM32_Harman/20250620_HW/Src/driver/Stopwatch" -I"C:/STM32_Harman/20250620_HW/Src/driver/SystemClock" -I"C:/STM32_Harman/20250620_HW/Src/driver/SysTick" -I"C:/STM32_Harman/20250620_HW/Src/driver/TIM" -I"C:/STM32_Harman/20250620_HW/Src/ap" -x assembler-with-cpp -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@" "$<"

clean: clean-Startup

clean-Startup:
	-$(RM) ./Startup/startup_stm32f411retx.d ./Startup/startup_stm32f411retx.o

.PHONY: clean-Startup

