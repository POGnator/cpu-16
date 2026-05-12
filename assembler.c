#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <assert.h>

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
    for (uint16_t i = 0; i < label_count; i++) {
        if (strncmp(label_names[i], label, 255) == 0) {
            return label_values[i];
        }
    }
    return 0;
}

void parse_args(char *buffer, uint16_t *x, uint16_t *y) {
    char *endptr;
    uint64_t x_len = 0, y_len = 0;
    char *label = malloc(255 * sizeof(char));
    memset(label, 0, 255);
    if (buffer[0] == ':') {
        while (buffer[x_len] != ',') {
            x_len++;
        }
        strncpy(label, buffer, x_len);
        *x = label_to_address(label);
        endptr = &buffer[x_len + 2];
    }
    else {
        *x = strtol(buffer, &endptr, 16);
        endptr += 2;
    }

    memset(label, 0, 255);
    if (endptr[0] == ':') {
        strncpy(label, endptr, strlen(endptr) - 1);
        printf("label: %s\n", label);
        *y = label_to_address(label);
    }
    else {
        *y = strtol(endptr, &endptr, 16);
    }
    free(label);
}

int main(int argc, char **argv) {
    FILE *fpin, *fpout;
    int bufferLength = 255;
    uint16_t x, y;
    uint16_t instruction;
    uint32_t instruction32;
    uint16_t address = 0;
    char buffer[bufferLength];
    char *endptr;
    label_names = malloc(255 * sizeof(char*));
    for (int i = 0; i < 255; i++) {
        label_names[i] = malloc(bufferLength);
        memset(label_names[i], 0, 255);
    }
    label_values = malloc(255 * sizeof(uint16_t));
    label_count = 0;

    fpin = fopen(argv[1], "r");
    assert(fpin != NULL);
    char *outname = malloc(strlen(argv[1]) + strlen(EXTENSION) * sizeof(char));
    snprintf(outname, strlen(argv[1]) + strlen(EXTENSION) + 1, "%s%s", argv[1], EXTENSION);
    fpout = fopen(outname, "wb");
    assert(fpout != NULL);

    while(fgets(buffer, bufferLength, fpin)) {
        if (buffer[0] == ':') { // labels
            strncpy(label_names[label_count], buffer, strlen(buffer) - 1); // removes newline
            label_values[label_count] = address;
            printf("label count = 0x%x\nlabel name = %s\nlabel address = 0x%x\n", label_count, label_names[label_count], address);
            label_count++;
        }
        else if (strncmp(buffer, "mvcr", 4) == 0) address += 3;
        else if ((strncmp(buffer, "halt", 4) == 0) || (strncmp(buffer, "in", 2) == 0) || (strncmp(buffer, "load", 4) == 0)) address += 1;
        else if ((strncmp(buffer, "add", 3) == 0) ||
                (strncmp(buffer, "sub", 3) == 0) ||
                (strncmp(buffer, "mvrr", 4) == 0) ||
                (strncmp(buffer, "sto", 3) == 0) ||
                (strncmp(buffer, "cmp", 3) == 0) ||
                (strncmp(buffer, "jnz", 3) == 0) ||
                (strncmp(buffer, "jz", 2) == 0) ||
                (strncmp(buffer, "out", 3) == 0) ||
                (strncmp(buffer, "long", 4) == 0)) address += 2;
    }

    fseek(fpin, 0, SEEK_SET);

    while(fgets(buffer, bufferLength, fpin)) {
        printf("> %s", buffer);
        if (strncmp(buffer, "add", 3) == 0) {
            parse_args(&buffer[4], &x, &y);
            instruction = ((uint8_t)y << 8) + (add << 4) + (uint8_t)x;
            fwrite(&instruction, 2, 1, fpout);
            printf("x = 0x%x\ny = 0x%x\n", x, y);
        }
        else if (strncmp(buffer, "sub", 3) == 0) {
            parse_args(&buffer[4], &x, &y);
            instruction = ((uint8_t)y << 8) + (sub << 4) + (uint8_t)x;
            fwrite(&instruction, 2, 1, fpout);
            printf("x = 0x%x\ny = 0x%x\n", x, y);
        }
        else if (strncmp(buffer, "mvrr", 4) == 0) {
            parse_args(&buffer[5], &x, &y);
            instruction = ((uint8_t)y << 8) + (mvrr << 4) + (uint8_t)x;
            fwrite(&instruction, 2, 1, fpout);
            printf("x = 0x%x\ny = 0x%x\n", x, y);
        }
        else if (strncmp(buffer, "mvcr", 4) == 0) {
            parse_args(&buffer[5], &x, &y);
            instruction32 = ((y & 0xFF) << 16) + (y & 0xFF00) + (mvcr << 4) + (uint8_t)x;
            fwrite(&instruction32, 3, 1, fpout);
            printf("x = 0x%x\ny = 0x%x\n", x, y);
        }
        else if (strncmp(buffer, "load", 4) == 0) {
            parse_args(&buffer[5], &x, &y);
            instruction = ((y & 0xFF00) << 8) + ((y & 0xFF) << 8) + (load << 4) + (uint8_t)x;
            fwrite(&instruction, 1, 1, fpout);
            printf("x = 0x%x\n", x);
        }
        else if (strncmp(buffer, "sto", 3) == 0) {
            parse_args(&buffer[4], &x, &y);
            instruction = ((uint8_t)y << 8) + (sto << 4) + (uint8_t)x;
            fwrite(&instruction, 2, 1, fpout);
            printf("x = 0x%x\ny = 0x%x\n", x, y);
        }
        else if (strncmp(buffer, "cmp", 3) == 0) {
            parse_args(&buffer[4], &x, &y);
            instruction = ((uint8_t)y << 8) + (cmp << 4) + (uint8_t)x;
            fwrite(&instruction, 2, 1, fpout);
            printf("x = 0x%x\ny = 0x%x\n", x, y);
        }
        else if (strncmp(buffer, "jnz", 3) == 0) {
            parse_args(&buffer[4], &x, &y);
            instruction = ((uint8_t)y << 8) + (jnz << 4) + (uint8_t)x;
            fwrite(&instruction, 2, 1, fpout);
            printf("x = 0x%x\ny = 0x%x\n", x, y);
        }
        else if (strncmp(buffer, "jz", 2) == 0) {
            parse_args(&buffer[3], &x, &y);
            instruction = ((uint8_t)y << 8) + (jz << 4) + (uint8_t)x;
            fwrite(&instruction, 2, 1, fpout);
            printf("x = 0x%x\ny = 0x%x\n", x, y);
        }
        else if (strncmp(buffer, "in", 2) == 0) {
            x = (uint8_t)strtol(&buffer[3], &endptr, 16);
            instruction = (in << 4) + x;
            fwrite(&instruction, 1, 1, fpout);
            printf("x = 0x%x\n", x);
        }
        else if (strncmp(buffer, "out", 3) == 0) {
            parse_args(&buffer[4], &x, &y);
            instruction = ((uint8_t)y << 8) + (out << 4) + (uint8_t)x;
            fwrite(&instruction, 2, 1, fpout);
            printf("x = 0x%x\ny = 0x%x\n", x, y);
        }
        else if (strncmp(buffer, "halt", 4) == 0) {
            instruction = halt << 4;
            fwrite(&instruction, 1, 1, fpout);
            printf("no arguments\n");
        }
        else if (strncmp(buffer, "long", 4) == 0) {
            if (buffer[5] == ':') {
                x = label_to_address(&buffer[5]);
                printf("label to address: 0x%x", x);
            } else {
                x = strtol(&buffer[5], &endptr, 16);
            }
            instruction = ((x & 0xFF) << 8) + ((x & 0xFF00) >> 8);
            fwrite(&instruction, 2, 1, fpout);
        }
    }

    free(label_names);
    free(label_values);
    fclose(fpin);
    fclose(fpout);
}