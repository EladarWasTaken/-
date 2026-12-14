.intel_syntax noprefix

.section .text
.global max_mod32_index
.type max_mod32_index, @function

# в rdi адрес массива, в rsi его длина (не меньше 1)
# в rax позиция с 1, в edx лучший остаток, в rcx индекс с 0
max_mod32_index:
    mov edx, DWORD PTR [rdi]
    and edx, 31
    mov eax, 1
    mov ecx, 1

scan_array:
    cmp rcx, rsi
    jae search_done
    mov r8d, DWORD PTR [rdi + rcx * 4]
    and r8d, 31

compare_remainder:
    cmp r8d, edx
    jbe advance_index
    mov edx, r8d
    lea rax, [rcx + 1]

advance_index:
    inc rcx
    jmp scan_array

search_done:
    ret

.size max_mod32_index, . - max_mod32_index
.section .note.GNU-stack,"",@progbits
