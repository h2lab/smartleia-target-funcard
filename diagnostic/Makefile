MCU := atmega8515
SOSSE := ../src/SOSSE

version.hex: version.elf
	avr-objcopy -O ihex -j .text -j .data $< $@

version.elf: version.o io.o
	avr-gcc -mmcu=$(MCU) $^ -o $@

version.o: version.c
	avr-gcc -mmcu=$(MCU) -Os -Wall -Wextra -Werror -c $< -o $@

io.o: $(SOSSE)/io.s
	# The legacy source declares atmega16; assemble for the actual Funcard MCU.
	sed 's/^[[:space:]]*\.arch[[:space:]]*atmega16$$/.arch $(MCU)/' $< > io.s
	avr-gcc -mmcu=$(MCU) -c io.s -o $@
