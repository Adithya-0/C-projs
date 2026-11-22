CC      = arm-none-eabi-gcc
MACH    = cortex-m4
CFLAGS  = -c -mcpu=$(MACH) -mthumb -std=gnu11 -Wall -O0
LDFLAGS = -nostdlib -T stm32_ls.ld -Wl,-Map=4_makefile_project.map

all: main.o stm32f411_startup.o 4_makefile_project.elf

main.o: main.c
	$(CC) $(CFLAGS) $^ -o $@

stm32f411_startup.o: stm32f411_startup.c
	$(CC) $(CFLAGS) $^ -o $@

4_makefile_project.elf: main.o stm32f411_startup.o
	$(CC) $(LDFLAGS) $^ -o $@

clean:
	rm -f *.o *.elf *.map

load:
	openocd -f board/st_nucleo_f4.cfg
