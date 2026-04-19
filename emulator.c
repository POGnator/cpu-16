/*
Registers:
PC (RO except for jnz and jz)
RET (=GP0)
GP1-6

Instructions:
add GPx, GPy
sub GPx, GPy    gpy-gpx
mvrr GPx, GPy   move register -> register
mvcr const, GPx move constant -> register
load GPx        move address -> GP0
sto GPx, GPy    move register -> address #GPy
cmp GPx, GPy    0 if matching
jnz GPx, GPy    if GPx != 0, PC = content of GPy
jz  GPx, GPy
in  GPx
out GPx, GPy

bitcode format:

byte 0:
    0-3: instruction type
    5-7: register type

if arg #2 = register:
    byte 1: register type (6 unused bits)
if arg #2 = constant or address:
    byte 1-2: said constant or address
*/

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>

// Uncomment to see logs
//#define DEBUG

#define MAX_ADDRESS 0xFFFF
#define RET 0

#define USED_PORTS 2
enum ports {
    controller = 0,
    terminal_out = 1
};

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

struct CPU {
    uint16_t pc, gp[7];
    uint8_t memory[MAX_ADDRESS];
};

uint16_t portread(uint16_t port) {
    switch (port) {
    case controller:
        return USED_PORTS;
        break;
    
    default:
    #ifdef DEBUG    
    printf("portread: invalid port 0x%x\n", port);
    #endif
    break;
    }
}

void portwrite(uint16_t port, uint16_t payload) {
    switch (port) {
    case terminal_out: // terminal writes 1 char per 
        putchar(payload & 0xFF);
        break;
    
    default:
    #ifdef DEBUG    
    printf("portwrite: invalid port 0x%x\n", port);
    #endif
    break;
    }
}

void step(struct CPU *cpu) {
    #ifdef DEBUG
    printf("pc = 0x%X: ", cpu->pc);
    #endif
    uint8_t x, y, type;
    uint16_t addr = 0;
    type = cpu->memory[cpu->pc] >> 4;
    x = cpu->memory[cpu->pc] & 0b00000111;
    y = cpu->memory[++cpu->pc];
    switch (type) {
    case add:
        cpu->gp[RET] = cpu->gp[x] + cpu->gp[y];
        #ifdef DEBUG
        printf("add: 0x%x + 0x%x = 0x%x\n", cpu->gp[x], cpu->gp[y], cpu->gp[RET]);
        #endif
        break;
    
    case sub:
        cpu->gp[RET] = cpu->gp[y] - cpu->gp[x];
        #ifdef DEBUG
        printf("sub: 0x%x - 0x%x = 0x%x\n", cpu->gp[y], cpu->gp[x], cpu->gp[RET]);
        #endif
        break;
    
    case mvrr:
        cpu->gp[y] = cpu->gp[x];
        #ifdef DEBUG
        printf("mvrr: GP%x = 0x%x\n", y, cpu->gp[x]);
        #endif
        break;

    case mvcr:
        cpu->gp[x] = (y << 8) + cpu->memory[++cpu->pc];
        #ifdef DEBUG
        printf("mvcr: GP%x = 0x%x\n", x, cpu->gp[x]);
        #endif
        break;
    
    case load:
        addr = cpu->gp[x];
        cpu->gp[RET] = ((uint16_t)cpu->memory[addr + 1] << 8) | cpu->memory[addr];
        #ifdef DEBUG
        printf("load: GP0 = 0x%x\n", cpu->gp[RET]);
        #endif
        cpu->pc--;
        break;

    case sto: // byte 2: # of register that stores address
        addr = cpu->gp[y];
        cpu->memory[addr] = cpu->gp[x] & 0xFF;
        cpu->memory[addr + 1] = (cpu->gp[x] >> 8) & 0xFF;
        #ifdef DEBUG
        printf("sto: $%x = 0x%x\n", addr, cpu->gp[x]);
        #endif
        break;

    case cmp:
        cpu->gp[RET] = !(cpu->gp[x] == cpu->gp[y]);
        #ifdef DEBUG
        printf("cmp: GP%i == GP%i = %s\n", x, y, !cpu->gp[RET] ? "True" : "False");
        #endif
        break;
    
    case jnz:
        if (cpu->gp[x] != 0) cpu->pc = cpu->gp[y] - 1;
        #ifdef DEBUG
        printf("jnz: %s to 0x%x\n", cpu->gp[x] != 0 ? "Jumped" : "Didn't jump", cpu->gp[y]);
        #endif
        break;
    
    case jz:
        if (cpu->gp[x] == 0) cpu->pc = cpu->gp[y] - 1;
        #ifdef DEBUG
        printf("jz: %s to 0x%x\n", cpu->gp[x] == 0 ? "Jumped" : "Didn't jump", cpu->gp[y]);
        #endif
        break;
    
    case in:
        cpu->gp[RET] = portread(cpu->gp[x]);
        #ifdef DEBUG
        printf("in: read 0x%x from port 0x%x\n", cpu->gp[RET], cpu->gp[x]);
        #endif
        break;

    case out:
        portwrite(cpu->gp[x], cpu->gp[y]);
        #ifdef DEBUG
        printf("out: write 0x%x to port 0x%x\n", cpu->gp[x], cpu->gp[y]);
        #endif
        break;

    case halt:
        #ifdef DEBUG
        puts("halt");
        #endif
        exit(0);
        break;

    default:
    #ifdef DEBUG    
    printf("Invalid bytecode 0x%x\n", type);
    #endif
    break;
    }
    cpu->pc++;
    //printf("pc = %i\n", cpu->pc);
}

int main(int argc, char **argv) {
    uint8_t code[] = {
        // GP1: number target 
        (mvcr << 4) + 1, 0, 0x10,
        // GP2: jump point (address 11)
        (mvcr << 4) + 2, 0, 11,
        // GP3: incrementor & port number of stdout
        (mvcr << 4) + 3, 0, 1,
        // GP4: i
        (mvcr << 4) + 4, 0, 0,
        // GP5: ASCII char 'a'
        (mvcr << 4) + 5, 0, (uint8_t)'a',

        // ret = gp4 + gp3
        (add << 4) + 4, 3,
        // gp4 = ret
        (mvrr << 4) + 0, 4,
        // print "ab"
        (out << 4) + 3, 5,
        
        // if gp4 != gp1 jump to beginning 
        (cmp << 4) + 4, 1,
        (jnz << 4) + 0, 2,


        (halt << 4) 
    };
    struct CPU *cpu = malloc(sizeof(struct CPU));
    assert(cpu != NULL);
    memset(cpu, 0, sizeof(struct CPU));
    FILE *fptr = fopen(argv[1], "rb");
    assert(fptr != NULL);
    fseek(fptr, 0, SEEK_END);
    long size = ftell(fptr);
    fseek(fptr, 0L, SEEK_SET);
    fread(cpu->memory, size, sizeof(uint8_t), fptr);
    fclose(fptr);
    // for (int i = 0; i < 0x19; i++) {
    //     printf("0x%X ", cpu->memory[i]);
    // }
    // puts(" ");
    // memcpy(cpu->memory, code, sizeof(code));

    while (1) {
        step(cpu);
    }
}