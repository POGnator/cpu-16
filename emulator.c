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

#define MAX_ADDRESS 0xFFFF
#define RET 0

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

uint16_t portread(uint16_t port) {}

void portwrite(uint16_t port, uint16_t payload) {}

void step(struct CPU *cpu) {
    uint8_t x, y, type;
    uint16_t addr = 0;
    type = cpu->memory[cpu->pc] >> 4;
    x = cpu->memory[cpu->pc] & 0b00000111;
    y = cpu->memory[++cpu->pc];
    switch (type) {
    case add:
        cpu->gp[RET] = cpu->gp[x] + cpu->gp[y];
        printf("add: 0x%x + 0x%x = 0x%x\n", cpu->gp[x], cpu->gp[y], cpu->gp[RET]);
        break;
    
    case sub:
        cpu->gp[RET] = cpu->gp[y] - cpu->gp[x];
        printf("sub: 0x%x - 0x%x = 0x%x\n", cpu->gp[y], cpu->gp[x], cpu->gp[RET]);
        break;
    
    case mvrr:
        cpu->gp[y] = cpu->gp[x];
        printf("mvrr: GP%x = 0x%x\n", y, cpu->gp[x]);
        break;

    case mvcr:
        cpu->gp[x] = (cpu->memory[cpu->pc] << 8) | cpu->memory[++cpu->pc];
        printf("mvcr: GP%x = 0x%x\n", x, cpu->gp[x]);
        break;
    
    case load:
        addr = cpu->gp[x];
        cpu->gp[RET] = ((uint16_t)cpu->memory[addr + 1] << 8) | cpu->memory[addr];
        printf("load: GP0 = 0x%x\n", cpu->gp[RET]);
        cpu->pc--;
        break;

    case sto: // byte 2: # of register that stores address
        addr = cpu->gp[y];
        cpu->memory[addr] = cpu->gp[x] & 0xFF;
        cpu->memory[addr + 1] = (cpu->gp[x] >> 8) & 0xFF;
        printf("sto: $%x = 0x%x\n", addr, cpu->gp[x]);
        break;

    case cmp:
        cpu->gp[RET] = !(cpu->gp[x] == cpu->gp[y]);
        printf("cmp: GP%i == GP%i = %s\n", x, y, !cpu->gp[RET] ? "True" : "False");
        break;
    
    case jnz:
        if (cpu->gp[x] != 0) cpu->pc = cpu->gp[y];
        printf("jnz: %s to 0x%x\n", cpu->gp[x] != 0 ? "Jumped" : "Didn't jump", cpu->gp[y]);
        break;
    
    case jz:
        if (cpu->gp[x] == 0) cpu->pc = cpu->gp[y];
        printf("jz: %s to 0x%x\n", cpu->gp[x] == 0 ? "Jumped" : "Didn't jump", cpu->gp[y]);
        break;
    
    case in:
        cpu->gp[RET] = portread(cpu->gp[x]);
        printf("in: read 0x%x from port 0x%x\n", cpu->gp[RET], cpu->gp[x]);
        break;

    case out:
        portwrite(cpu->gp[x], cpu->gp[y]);
        printf("out: write 0x%x to port 0x%x\n", cpu->gp[x], cpu->gp[y]);
        break;

    case halt:
        puts("halt");
        exit(0);
        break;

    default:
        printf("Invalid bytecode 0x%x\n", type);
        break;
    }
    cpu->pc++;
    //printf("pc = %i\n", cpu->pc);
}

int main() {
    uint8_t code[] = {
        // GP1: number target 
        (mvcr << 4) + 1, 0, 0x10,
        // GP2: jump point (address 11)
        (mvcr << 4) + 2, 0, 11,
        // GP3: incrementor
        (mvcr << 4) + 3, 0, 1,
        // GP4: i
        (mvcr << 4) + 4, 0, 0,

        // ret = gp4 + gp3
        (add << 4) + 4, 3,
        // gp4 = ret
        (mvrr << 4) + 0, 4,
        // if gp4 != gp1 jump to beginning 
        (cmp << 4) + 4, 1,
        (jnz << 4) + 0, 2,


        (halt << 4) 
    };
    struct CPU *cpu = malloc(sizeof(struct CPU));
    assert(cpu != NULL);
    memset(cpu, 0, sizeof(struct CPU));
    memcpy(cpu->memory, code, sizeof(code));

    while (1) {
        step(cpu);
    }
}