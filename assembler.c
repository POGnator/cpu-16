#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define EXTENSION ".bin"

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

char **label_names;
uint16_t *label_values;
uint16_t label_count;

uint16_t label_to_address(char *label) {
    return 0;
}

int main(int argc, char **argv) {
    FILE *fpin, *fpout;
    int bufferLength = 255;
    uint16_t x, y;
    uint16_t instruction;
    uint32_t instruction32;
    uint16_t address;
    char buffer[bufferLength];
    char *endptr;
    label_names = malloc(255 * bufferLength * sizeof(char));
    label_values = malloc(255 * sizeof(uint16_t));
    label_count = 0;

    fpin = fopen(argv[1], "r");
    fpout = fopen(strcat(argv[1], EXTENSION), "wb");

    while(fgets(buffer, bufferLength, fpin)) {
        printf("%s", buffer);
        if (strncmp(buffer, "add", 3) == 0) {
            x = (uint8_t)strtol(&buffer[4], &endptr, 16);
            y = (uint8_t)strtol(&endptr[1], NULL, 16);
            instruction = (y << 8) + (add << 4) + x;
            fwrite(&instruction, 2, 1, fpout);
            printf("x = 0x%x\ny = 0x%x\n", x, y);
            address += 2;
        }
        else if (strncmp(buffer, "sub", 3) == 0) {
            x = (uint8_t)strtol(&buffer[4], &endptr, 16);
            y = (uint8_t)strtol(&endptr[1], NULL, 16);
            instruction = (y << 8) + (sub << 4) + x;
            fwrite(&instruction, 2, 1, fpout);
            printf("x = 0x%x\ny = 0x%x\n", x, y);
            address += 2;
        }
        else if (strncmp(buffer, "mvrr", 4) == 0) {
            x = (uint8_t)strtol(&buffer[5], &endptr, 16);
            y = (uint8_t)strtol(&endptr[1], NULL, 16);
            instruction = (y << 8) + (mvrr << 4) + x;
            fwrite(&instruction, 2, 1, fpout);
            printf("x = 0x%x\ny = 0x%x\n", x, y);
            address += 2;
        }
        else if (strncmp(buffer, "mvcr", 4) == 0) {
            x = (uint8_t)strtol(&buffer[5], &endptr, 16);
            y = (uint16_t)strtol(&endptr[1], NULL, 16);
            instruction32 = ((y & 0xFF) << 16) + (y & 0xFF00) + (mvcr << 4) + x;
            fwrite(&instruction32, 3, 1, fpout);
            printf("x = 0x%x\ny = 0x%x\n", x, y);
            address += 3;
        }
        else if (strncmp(buffer, "load", 4) == 0) {
            x = (uint8_t)strtol(&buffer[5], &endptr, 16);
            y = (uint16_t)strtol(&endptr[1], NULL, 16);
            instruction = ((y & 0xFF00) << 8) + ((y & 0xFF) << 8) + (load << 4) + x;
            fwrite(&instruction, 1, 1, fpout);
            printf("x = 0x%x\n", x);
            address += 1;
        }
        else if (strncmp(buffer, "sto", 3) == 0) {
            x = (uint8_t)strtol(&buffer[4], &endptr, 16);
            y = (uint8_t)strtol(&endptr[1], NULL, 16);
            instruction = (y << 8) + (sto << 4) + x;
            fwrite(&instruction, 2, 1, fpout);
            printf("x = 0x%x\ny = 0x%x\n", x, y);
            address += 2;
        }
        else if (strncmp(buffer, "cmp", 3) == 0) {
            x = (uint8_t)strtol(&buffer[4], &endptr, 16);
            y = (uint8_t)strtol(&endptr[1], NULL, 16);
            instruction = (y << 8) + (cmp << 4) + x;
            fwrite(&instruction, 2, 1, fpout);
            printf("x = 0x%x\ny = 0x%x\n", x, y);
            address += 2;
        }
        else if (strncmp(buffer, "jnz", 3) == 0) {
            x = (uint8_t)strtol(&buffer[4], &endptr, 16);
            y = (uint8_t)strtol(&endptr[1], NULL, 16);
            instruction = (y << 8) + (jnz << 4) + x;
            fwrite(&instruction, 2, 1, fpout);
            printf("x = 0x%x\ny = 0x%x\n", x, y);
            address += 2;
        }
        else if (strncmp(buffer, "jz", 2) == 0) {
            x = (uint8_t)strtol(&buffer[3], &endptr, 16);
            y = (uint8_t)strtol(&endptr[1], NULL, 16);
            instruction = (y << 8) + (jz << 4) + x;
            fwrite(&instruction, 2, 1, fpout);
            printf("x = 0x%x\ny = 0x%x\n", x, y);
            address += 2;
        }
        else if (strncmp(buffer, "in", 2) == 0) {
            x = (uint8_t)strtol(&buffer[3], &endptr, 16);
            instruction = (in << 4) + x;
            fwrite(&instruction, 1, 1, fpout);
            printf("x = 0x%x\n", x);
            address += 1;
        }
        else if (strncmp(buffer, "out", 3) == 0) {
            x = (uint8_t)strtol(&buffer[4], &endptr, 16);
            y = (uint8_t)strtol(&endptr[1], NULL, 16);
            instruction = (y << 8) + (out << 4) + x;
            fwrite(&instruction, 2, 1, fpout);
            printf("x = 0x%x\ny = 0x%x\n", x, y);
            address += 2;
        }
        else if (strncmp(buffer, "halt", 4) == 0) {
            instruction = halt << 4;
            fwrite(&instruction, 1, 1, fpout);
            printf("no arguments\n");
            address += 1;
        }
        else if (strncmp(buffer, "long", 4) == 0) {
            if (buffer[5] == '.') {
                x = label_to_address(&buffer[5]);
            } else {
                x = strtol(&buffer[5], &endptr, 16);
            }
            instruction = ((x & 0xFF) << 8) + ((x & 0xFF00) >> 8);
            fwrite(&instruction, 2, 1, fpout);
            address += 2;
        }
        else if (buffer[0] == '.') { // labels
            strncpy(label_names[label_count], buffer, strlen(buffer));
            label_values[label_count] = address;
            label_count++;
        }
    }

    free(label_names);
    free(label_values);
    fclose(fpin);
    fclose(fpout);
}