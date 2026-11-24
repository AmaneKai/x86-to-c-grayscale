CC = gcc
ASM = nasm
CFLAGS = -Wall -Wextra -O0 -Isrc
ASMFLAGS = -f elf64
LDFLAGS = -no-pie -lm
TARGET = grayscale

C_SRCS = src/main.c
ASM_SRCS = src/imgCvtGrayDoubleToInt.asm
OBJS = main.o imgCvtGrayDoubleToInt.o

.PHONY: all debug run clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) $(LDFLAGS)

debug: CFLAGS = -Wall -Wextra -O0 -g -Isrc
debug: ASMFLAGS = -f elf64 -g -F dwarf
debug: clean all

main.o: $(C_SRCS) src/imgCvtGrayDoubleToInt.h
	$(CC) $(CFLAGS) -c $(C_SRCS) -o main.o

imgCvtGrayDoubleToInt.o: $(ASM_SRCS)
	$(ASM) $(ASMFLAGS) $(ASM_SRCS) -o imgCvtGrayDoubleToInt.o

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)
