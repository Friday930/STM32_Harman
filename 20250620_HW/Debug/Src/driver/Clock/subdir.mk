################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Src/driver/Clock/Clock.c 

OBJS += \
./Src/driver/Clock/Clock.o 

C_DEPS += \
./Src/driver/Clock/Clock.d 


# Each subdirectory must supply rules for building sources it contributes
Src/driver/Clock/%.o Src/driver/Clock/%.su Src/driver/Clock/%.cyclo: ../Src/driver/Clock/%.c Src/driver/Clock/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F4 -DSTM32F411RETx -c -I../Inc -I"C:/STM32_Harman/20250620_HW/Src/driver/Button" -I"C:/STM32_Harman/20250620_HW/Src/driver/Clock" -I"C:/STM32_Harman/20250620_HW/Src/driver/FND" -I"C:/STM32_Harman/20250620_HW/Src/driver/GPIO" -I"C:/STM32_Harman/20250620_HW/Src/driver/LedBar" -I"C:/STM32_Harman/20250620_HW/Src/driver/Stopwatch" -I"C:/STM32_Harman/20250620_HW/Src/driver/SystemClock" -I"C:/STM32_Harman/20250620_HW/Src/driver/SysTick" -I"C:/STM32_Harman/20250620_HW/Src/driver/TIM" -I"C:/STM32_Harman/20250620_HW/Src/ap" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Src-2f-driver-2f-Clock

clean-Src-2f-driver-2f-Clock:
	-$(RM) ./Src/driver/Clock/Clock.cyclo ./Src/driver/Clock/Clock.d ./Src/driver/Clock/Clock.o ./Src/driver/Clock/Clock.su

.PHONY: clean-Src-2f-driver-2f-Clock

