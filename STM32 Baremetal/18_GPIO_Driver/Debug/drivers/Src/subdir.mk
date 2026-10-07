################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../drivers/Src/main.c \
../drivers/Src/stm32f407xx_gpio_driver.c \
../drivers/Src/ultrasonic.c 

OBJS += \
./drivers/Src/main.o \
./drivers/Src/stm32f407xx_gpio_driver.o \
./drivers/Src/ultrasonic.o 

C_DEPS += \
./drivers/Src/main.d \
./drivers/Src/stm32f407xx_gpio_driver.d \
./drivers/Src/ultrasonic.d 


# Each subdirectory must supply rules for building sources it contributes
drivers/Src/%.o drivers/Src/%.su drivers/Src/%.cyclo: ../drivers/Src/%.c drivers/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32L4 -DSTM32 -DNUCLEO_L476RG -DSTM32L476RGTx -c -I"E:/Training at Bitsilica/STM32 Baremetal/18_GPIO_Driver/drivers/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-drivers-2f-Src

clean-drivers-2f-Src:
	-$(RM) ./drivers/Src/main.cyclo ./drivers/Src/main.d ./drivers/Src/main.o ./drivers/Src/main.su ./drivers/Src/stm32f407xx_gpio_driver.cyclo ./drivers/Src/stm32f407xx_gpio_driver.d ./drivers/Src/stm32f407xx_gpio_driver.o ./drivers/Src/stm32f407xx_gpio_driver.su ./drivers/Src/ultrasonic.cyclo ./drivers/Src/ultrasonic.d ./drivers/Src/ultrasonic.o ./drivers/Src/ultrasonic.su

.PHONY: clean-drivers-2f-Src

