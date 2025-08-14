################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Src/driver/Segment/Segment.c 

OBJS += \
./Src/driver/Segment/Segment.o 

C_DEPS += \
./Src/driver/Segment/Segment.d 


# Each subdirectory must supply rules for building sources it contributes
Src/driver/Segment/%.o Src/driver/Segment/%.su Src/driver/Segment/%.cyclo: ../Src/driver/Segment/%.c Src/driver/Segment/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F4 -DSTM32F411RETx -c -I../Inc -I"C:/STM32_Harman/20250619_HW2/Src/ap" -I"C:/STM32_Harman/20250619_HW2/Src/driver" -I"C:/STM32_Harman/20250619_HW2/Src/driver/Button" -I"C:/STM32_Harman/20250619_HW2/Src/driver/GPIO" -I"C:/STM32_Harman/20250619_HW2/Src/driver/LedBar" -I"C:/STM32_Harman/20250619_HW2/Src/driver/Segment" -I"C:/STM32_Harman/20250619_HW2/Src/driver/SystemClock" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Src-2f-driver-2f-Segment

clean-Src-2f-driver-2f-Segment:
	-$(RM) ./Src/driver/Segment/Segment.cyclo ./Src/driver/Segment/Segment.d ./Src/driver/Segment/Segment.o ./Src/driver/Segment/Segment.su

.PHONY: clean-Src-2f-driver-2f-Segment

