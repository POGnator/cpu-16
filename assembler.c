#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <strings.h>

#define OUTPUT_NAME "a.bin"

enum instructions {
    add  = 0,
    sub  = 1,
    mvrr = 2,
    mvcr = 3,
    load = 4,
    sto  = 5,
    cmp  = 6,
    jnz  = 7,
    jz   = 8,
    in   = 9,
    out  = 10,
    halt = 11
};

int main(int argc, char **argv) {
    FILE *fpin, *fpout;
    int bufferLength = 255;
    char buffer[bufferLength];
    char *endptr;

    fpin = fopen(argv[1], "r");
    fpout = fopen(OUTPUT_NAME, "wb");

    while(fgets(buffer, bufferLength, fpin)) {
        uint8_t x = 0, y = 0;
        printf("%s", buffer);
        if (strncmp(buffer, "add", 3) == 0) {
            uint8_t x = (uint8_t)strtol(&buffer[4], &endptr, 16);
            uint8_t y = (uint8_t)strtol(&endptr[1], NULL, 16);
            uint16_t instruction = (y << 8) + (add << 4) + x;
            fwrite(&instruction, 2, 1, fpout);
            printf("x = 0x%x\ny = 0x%x\n", x, y);
        }
    }

    fclose(fpin);
    fclose(fpout);
}