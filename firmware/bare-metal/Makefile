PROGRAM_BIN = program.bin
BAUD_RATE = 115200

ASM = arm-none-eabi-as
GCC = arm-none-eabi-gcc

# Flags
ASMFLAGS = -g -mcpu=cortex-m4 -mthumb
CFLAGS = -c -mcpu=cortex-m4 -Wall -Wextra -lgcc -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -O0 -g

# Files
OBJS = vector.o usart_debug.o I2C.o pwm.o startup.o main.o exception.o motors.o I2C_c.o mpu6500.o elrs_receive.o

all : $(PROGRAM_BIN)

$(PROGRAM_BIN) : program.elf
	arm-none-eabi-objcopy -O binary $< $@

program.elf : $(OBJS)
	arm-none-eabi-ld -T linker.ld $(OBJS) -o $@

elrs_receive.o : elrs_receive.c
	$(GCC) $(CFLAGS) $< -o $@

mpu6500.o : mpu6500.c
	$(GCC) $(CFLAGS) $< -o $@

I2C_c.o : I2C_c.c
	$(GCC) $(CFLAGS) $< -o $@

motors.o : motors.c
	$(GCC) $(CFLAGS) $< -o $@

exception.o : exception.c
	$(GCC) $(CFLAGS) $< -o $@

main.o : main.c
	$(GCC) $(CFLAGS) $< -o $@

startup.o : startup.c
	$(GCC) $(CFLAGS) $< -o $@

pwm.o : pwm.s
	$(ASM) $(ASMFLAGS) $< -o $@

# mpu6050.o : mpu6050.s
# 	$(ASM) $(ASMFLAGS) $< -o $@

I2C.o : I2C.s
	$(ASM) $(ASMFLAGS) $< -o $@

usart_debug.o : usart_debug.s
	$(ASM) $(ASMFLAGS) $< -o $@

vector.o : vector.s
	$(ASM) $(ASMFLAGS) $< -o $@

run: $(PROGRAM_BIN)
	st-flash write $(PROGRAM_BIN) 0x08000000
	rm -rf *.bin *.elf *.o
	sleep 1
	st-flash reset

info:
	st-info --probe

clean:
	rm -rfv *.bin *.elf *.o

debug:
	kgx -- bash -c "stty -F /dev/ttyUSB0 115200 raw -echo clocal -crtscts && picocom --noinit /dev/ttyUSB0; exec bash" &

gdb: program.elf $(PROGRAM_BIN)
	st-flash write $(PROGRAM_BIN) 0x08000000
	sleep 1
	st-flash reset
	sleep 1
	kgx -- bash -c "st-util; exec bash" &
	sleep 1
	kgx -- bash -c "gdb -x mb.gdb program.elf; exec bash" &

pydebug: program.elf $(PROGRAM_BIN)
	st-flash write $(PROGRAM_BIN) 0x08000000
	sleep 1
	st-flash reset
	sleep 1
	kgx -- bash -c "st-util; exec bash" &
	sleep 1
	kgx -- bash -c "gdb -q -x ~/Projects/MetalBird/firmware/pydebug/step1.py ~/Projects/MetalBird/firmware/bare-metal/program.elf; exec bash" &
# 	sleep 1
# 	kgx -- bash -c "cd ~/Projects/MetalBird/firmware/pydebug && .venv/bin/python live_plot.py; exec bash" &

reset:
	st-flash reset
