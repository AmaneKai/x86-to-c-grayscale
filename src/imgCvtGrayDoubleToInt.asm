section .data
    scale dq 255.0

section .text
bits 64
default rel

global imgCvtGrayDoubleToInt

imgCvtGrayDoubleToInt:
    test ecx, ecx ; check height <= 0
    jle .done
    test edx, edx ; check width <= 0
    jle .done
    test r8, r8 ; check input == NULL
    jz .done
    test r9, r9 ; check output == NULL
    jz .done

    movsxd r10, ecx ; r10 = height (64-bit)
    movsxd r11, edx ; r11 = width (64-bit)
    imul r10, r11 ; r10 = total pixel count

    movsd xmm1, [scale] ; xmm1 = 255.0 (also the upper clamp)
    xorpd xmm2, xmm2 ; xmm2 = 0.0 (lower clamp)
    xor r11, r11 ; r11 = pixel index = 0

.loop:
    movsd xmm0, [r8 + r11*8] ; load input[index] (8 bytes per double)
    mulsd xmm0, xmm1 ; multiply by 255.0
    maxsd xmm0, xmm2 ; clamp below at 0 (NaN returns xmm2, so NaN -> 0)
    minsd xmm0, xmm1 ; clamp above at 255
    cvtsd2si eax, xmm0 ; convert to integer (rounded)
    mov [r9 + r11], al ; store output[index] (1 byte per uint8_t)

    inc r11
    cmp r11, r10
    jl .loop

.done:
    ret
