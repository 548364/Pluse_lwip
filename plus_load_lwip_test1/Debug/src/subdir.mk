################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
LD_SRCS += \
../src/lscript.ld 

C_SRCS += \
../src/Pulse_load_9_3_2.c \
../src/Pulse_load_9_3_2_data.c \
../src/mian.c \
../src/platform.c \
../src/pmu_timer.c 

OBJS += \
./src/Pulse_load_9_3_2.o \
./src/Pulse_load_9_3_2_data.o \
./src/mian.o \
./src/platform.o \
./src/pmu_timer.o 

C_DEPS += \
./src/Pulse_load_9_3_2.d \
./src/Pulse_load_9_3_2_data.d \
./src/mian.d \
./src/platform.d \
./src/pmu_timer.d 


# Each subdirectory must supply rules for building sources it contributes
src/%.o: ../src/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: ARM v7 gcc compiler'
	arm-none-eabi-gcc -Wall -O0 -g3 -c -fmessage-length=0 -MT"$@" -mcpu=cortex-a9 -mfpu=vfpv3 -mfloat-abi=hard -IF:/Material/case/18_daq967x_wave_fdma/soc_sdk/soc_base/export/soc_base/sw/soc_base/standalone_domain/bspinclude/include -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


