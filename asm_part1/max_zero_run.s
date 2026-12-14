.intel_syntax noprefix

.section .data
.global input_word, max_zero_run
.balign 4
input_word:
    .long 0xF00F0FFF
max_zero_run:
    .long 0

.section .text
.global _start
_start:
    mov eax, DWORD PTR [rip + input_word]
    mov ecx, 32
    xor edx, edx
    xor r8d, r8d

next_bit:
    test eax, 0x80000000
    jnz one_bit
    inc edx
    cmp edx, r8d
    jbe shift_word
    mov r8d, edx
    jmp shift_word

one_bit:
    xor edx, edx

shift_word:
    shl eax, 1
    dec ecx
    jnz next_bit

store_result:
    mov DWORD PTR [rip + max_zero_run], r8d
    mov eax, 60                 # номер системного вызова exit
    xor edi, edi
    syscall

.section .note.GNU-stack,"",@progbits
