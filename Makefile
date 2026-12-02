CC=arm-none-eabi-gcc
MACH=cortex-m3
CFLAGS=-c -mcpu=$(MACH) -mthumb -std=gnu11 -Wall -O0
LDFLAGS= -nostdlib -T stm32_ls.ld -Wl,-Map=final.map
all: final.elf

main.o: main.c
	$(CC) $(CFLAGS) -c $< -o $@

led.o: led.c
	$(CC) $(CFLAGS) -c $< -o $@

stm32_startup.o: stm32_startup.c
	$(CC) $(CFLAGS) -c $< -o $@

final.elf: main.o led.o stm32_startup.o
	$(CC) $(LDFLAGS) $^ -lc -lgcc -o $@
clean:
	rm -rf *.o* .elf
	rm -rf *.elf* .elf
