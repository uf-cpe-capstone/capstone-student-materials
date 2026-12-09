#include <iostream>
#include <conio.h>
#include "vga.h"

// Video mode constants
#define VIDEO_INTERRUPT 0x10
#define SET_MODE 0x00

// Video refresh constants
#define STATUS_REG_PORT 0x03DA
#define REFRESH_FLAG 0x08

// Video palette constants
#define MASK_PORT  0x03C6
#define COLOR_PORT 0x03C8
#define RGB_PORT   0x03C9

uint8_t *getAddress();
void getPaletteEntry(uint8_t index, uint8_t *r, uint8_t *g, uint8_t *b);
void setPaletteEntry(uint8_t index, uint8_t r, uint8_t g, uint8_t b);
void setPaletteMask(uint8_t mask);
void verticalSync();

uint8_t *Vga::getAddress()
{
    return (uint8_t *) 0xA0000000;
}

// Get a particular palette color's RGB values
void Vga::getPaletteEntry(uint8_t index, uint8_t *r, uint8_t *g, uint8_t *b)
{
    outp(COLOR_PORT, index);
    *r = inp(RGB_PORT);
    *g = inp(RGB_PORT);
    *b = inp(RGB_PORT);
}

// Set a particular palette color's RGB values
void Vga::setPaletteEntry(uint8_t index, uint8_t r, uint8_t g, uint8_t b)
{
    outp(COLOR_PORT, index);
    outp(RGB_PORT, r);
    outp(RGB_PORT, g);
    outp(RGB_PORT, b);
}

// Set palette mask
void Vga::setPaletteMask(uint8_t mask)
{
    outp(MASK_PORT, mask);
}

// Set the graphics mode
void Vga::setMode(uint8_t mode)
{
    _asm
    {
        mov ah, SET_MODE
        mov al, [mode]
        int VIDEO_INTERRUPT
    }
}

// Wait for the VGA refresh
void Vga::verticalSync()
{
    _asm
    {
        mov dx, STATUS_REG_PORT
    wait_end:
        in al, dx
        and al, REFRESH_FLAG
        jnz wait_end
    wait_start:
        in al, dx
        and al, REFRESH_FLAG
        jz wait_start
    }
}
