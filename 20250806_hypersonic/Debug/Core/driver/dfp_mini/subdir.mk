################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/driver/dfp_mini/dfp_mini.c 

OBJS += \
./Core/driver/dfp_mini/dfp_mini.o 

C_DEPS += \
./Core/driver/dfp_mini/dfp_mini.d 


# Each subdirectory must supply rules for building sources it contributes
Core/driver/dfp_mini/%.o Core/driver/dfp_mini/%.su Core/driver/dfp_mini/%.cyclo: ../Core/driver/dfp_mini/%.c Core/driver/dfp_mini/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F411xE -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I"C:/STM32_Harman/20250806_hypersonic/Core/ap/Inc" -I"C:/STM32_Harman/20250806_hypersonic/Core/ap/Src" -I"C:/STM32_Harman/20250806_hypersonic/Core/driver/Button" -I"C:/STM32_Harman/20250806_hypersonic/Core/driver/Buzzer" -I"C:/STM32_Harman/20250806_hypersonic/Core/driver/FND" -I"C:/STM32_Harman/20250806_hypersonic/Core/driver/LCD" -I"C:/STM32_Harman/20250806_hypersonic/Core/driver/LedBar" -I"C:/STM32_Harman/20250806_hypersonic/Core/driver/dfp_mini" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-driver-2f-dfp_mini

clean-Core-2f-driver-2f-dfp_mini:
	-$(RM) ./Core/driver/dfp_mini/dfp_mini.cyclo ./Core/driver/dfp_mini/dfp_mini.d ./Core/driver/dfp_mini/dfp_mini.o ./Core/driver/dfp_mini/dfp_mini.su

.PHONY: clean-Core-2f-driver-2f-dfp_mini

