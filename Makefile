CC = gcc
ASM = nasm
CFLAGS = -Wall -Wextra -O2 -Isrc
ASMFLAGS = -f elf64
TARGET = grayscale

C_SRCS = src/main.c
ASM_SRCS = src/imgCvtGrayDoubleToInt.asm
OBJS = main.o imgCvtGrayDoubleToInt.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET)

main.o: $(C_SRCS) src/imgCvtGrayDoubleToInt.h
	$(CC) $(CFLAGS) -c $(C_SRCS) -o main.o

imgCvtGrayDoubleToInt.o: $(ASM_SRCS)
	$(ASM) $(ASMFLAGS) $(ASM_SRCS) -o imgCvtGrayDoubleToInt.o

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET) $(TARGET).exe
