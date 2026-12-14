#include <errno.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

extern size_t max_mod32_index(const uint32_t *array, size_t length);

static int read_unsigned(const char *text, uintmax_t *value)
{
    char *end;

    if (text[0] < '0' || text[0] > '9') {
        return 0;
    }
    errno = 0;
    *value = strtoumax(text, &end, 10);
    return errno != ERANGE && *end == '\0';
}

static uint32_t random_number(uint32_t lower, uint32_t upper)
{
    const uint64_t span = (uint64_t)upper - lower + 1;
    const uint64_t possible = UINT64_C(1) << 32;
    const uint64_t limit = possible - possible % span;
    uint32_t bits;

    do {
        const uint32_t high = (uint32_t)rand() & UINT32_C(0xffff);
        const uint32_t low = (uint32_t)rand() & UINT32_C(0xffff);
        bits = (high << 16) | low;
    } while (bits >= limit);

    return lower + (uint32_t)(bits % span);
}

int main(int argc, char *argv[])
{
    uintmax_t length_arg, lower_arg, upper_arg;
    uint32_t *array;

    if (argc != 4 || !read_unsigned(argv[1], &length_arg) ||
        !read_unsigned(argv[2], &lower_arg) || !read_unsigned(argv[3], &upper_arg) ||
        length_arg == 0 || length_arg > SIZE_MAX / sizeof *array ||
        lower_arg > upper_arg || upper_arg > UINT32_MAX) {
        fprintf(stderr, "Использование: %s длина минимум максимум\n", argv[0]);
        return EXIT_FAILURE;
    }

    const size_t length = (size_t)length_arg;
    array = malloc(length * sizeof *array);
    if (array == NULL) {
        fputs("Не удалось выделить память.\n", stderr);
        return EXIT_FAILURE;
    }

    srand((unsigned int)time(NULL));
    printf("Массив:");
    for (size_t i = 0; i < length; ++i) {
        array[i] = random_number((uint32_t)lower_arg, (uint32_t)upper_arg);
        printf(" %" PRIu32, array[i]);
    }
    putchar('\n');

    const size_t position = max_mod32_index(array, length);
    printf("Позиция: %zu\n", position);
    free(array);
    return EXIT_SUCCESS;
}
