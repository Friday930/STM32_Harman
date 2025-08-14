################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/driver/hypersonic/hypersonic.c 

OBJS += \
./Core/driver/hypersonic/hypersonic.o 

C_DEPS += \
./Core/driver/hypersonic/hypersonic.d 


# Each subdirectory must supply rules for building sources it contributes
Core/driver/hypersonic/%.o Core/driver/hypersonic/%.su Core/driver/hypersonic/%.cyclo: ../Core/driver/hypersonic/%.c Core/driver/hypersonic/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F411xE -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I"C:/STM32_Harman/20250806_hypersonic/Core/ap/Inc" -I"C:/STM32_Harman/20250806_hypersonic/Core/ap/Src" -I"C:/STM32_Harman/20250806_hypersonic/Core/driver/Button" -I"C:/STM32_Harman/20250806_hypersonic/Core/driver/Buzzer" -I"C:/STM32_Harman/20250806_hypersonic/Core/driver/FND" -I"C:/STM32_Harman/20250806_hypersonic/Core/driver/LCD" -I"C:/STM32_Harman/20250806_hypersonic/Core/driver/LedBar" -I"C:/STM32_Harman/20250806_hypersonic/Core/driver/dfp_mini" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-driver-2f-hypersonic

clean-Core-2f-driver-2f-hypersonic:
	-$(RM) ./Core/driver/hypersonic/hypersonic.cyclo ./Core/driver/hypersonic/hypersonic.d ./Core/driver/hypersonic/hypersonic.o ./Core/driver/hypersonic/hypersonic.su

.PHONY: clean-Core-2f-driver-2f-hypersonic

