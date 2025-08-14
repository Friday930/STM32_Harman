################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/ap/Src/Controller.c \
../Core/ap/Src/Listener.c \
../Core/ap/Src/Presenter.c \
../Core/ap/Src/ap_main.c \
../Core/ap/Src/distance.c \
../Core/ap/Src/drum.c 

OBJS += \
./Core/ap/Src/Controller.o \
./Core/ap/Src/Listener.o \
./Core/ap/Src/Presenter.o \
./Core/ap/Src/ap_main.o \
./Core/ap/Src/distance.o \
./Core/ap/Src/drum.o 

C_DEPS += \
./Core/ap/Src/Controller.d \
./Core/ap/Src/Listener.d \
./Core/ap/Src/Presenter.d \
./Core/ap/Src/ap_main.d \
./Core/ap/Src/distance.d \
./Core/ap/Src/drum.d 


# Each subdirectory must supply rules for building sources it contributes
Core/ap/Src/%.o Core/ap/Src/%.su Core/ap/Src/%.cyclo: ../Core/ap/Src/%.c Core/ap/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F411xE -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I"C:/STM32_Harman/20250806_hypersonic/Core/ap/Inc" -I"C:/STM32_Harman/20250806_hypersonic/Core/ap/Src" -I"C:/STM32_Harman/20250806_hypersonic/Core/driver/Button" -I"C:/STM32_Harman/20250806_hypersonic/Core/driver/Buzzer" -I"C:/STM32_Harman/20250806_hypersonic/Core/driver/FND" -I"C:/STM32_Harman/20250806_hypersonic/Core/driver/LCD" -I"C:/STM32_Harman/20250806_hypersonic/Core/driver/LedBar" -I"C:/STM32_Harman/20250806_hypersonic/Core/driver/dfp_mini" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-ap-2f-Src

clean-Core-2f-ap-2f-Src:
	-$(RM) ./Core/ap/Src/Controller.cyclo ./Core/ap/Src/Controller.d ./Core/ap/Src/Controller.o ./Core/ap/Src/Controller.su ./Core/ap/Src/Listener.cyclo ./Core/ap/Src/Listener.d ./Core/ap/Src/Listener.o ./Core/ap/Src/Listener.su ./Core/ap/Src/Presenter.cyclo ./Core/ap/Src/Presenter.d ./Core/ap/Src/Presenter.o ./Core/ap/Src/Presenter.su ./Core/ap/Src/ap_main.cyclo ./Core/ap/Src/ap_main.d ./Core/ap/Src/ap_main.o ./Core/ap/Src/ap_main.su ./Core/ap/Src/distance.cyclo ./Core/ap/Src/distance.d ./Core/ap/Src/distance.o ./Core/ap/Src/distance.su ./Core/ap/Src/drum.cyclo ./Core/ap/Src/drum.d ./Core/ap/Src/drum.o ./Core/ap/Src/drum.su

.PHONY: clean-Core-2f-ap-2f-Src

