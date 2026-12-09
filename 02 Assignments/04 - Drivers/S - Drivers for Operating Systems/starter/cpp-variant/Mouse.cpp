#include <unistd.h>
#include "Mouse.h"

#define MOUSE_INTERRUPT 0x33
#define MOUSE_VERIFY 0x00
#define MOUSE_MOVEMENT 0x0B
#define MOUSE_PRESS 0x05
#define MOUSE_RELEASE 0x06
#define MOUSE_LEFT 0
#define MOUSE_RIGHT 1

#define DEFAULT_X_LIMIT 320
#define DEFAULT_Y_LIMIT 200
#define DEFAULT_MICKEY_SCALE 5

Mouse *Mouse::instance = 0;

Mouse::Mouse()
{
    xLimit = DEFAULT_X_LIMIT;
    yLimit = DEFAULT_Y_LIMIT;
    mickeyScale = DEFAULT_MICKEY_SCALE;
    xMickeys = yMickeys = leftPresses = leftReleases = rightPresses = rightReleases = 0;

    x = DEFAULT_X_LIMIT / 2;
    y = DEFAULT_Y_LIMIT / 2;
    left = middle = right = false;
}

bool Mouse::isPresent()
{
    uint16_t result;

    _asm
    {
        mov ax, MOUSE_VERIFY
        int MOUSE_INTERRUPT
        mov [result], ax
    }

    return (result == 0xffff);
}

Mouse *Mouse::getInstance()
{
    if (!instance && isPresent())
        instance = new Mouse();

    return instance;
}

uint16_t Mouse::getX() { return x; }
uint16_t Mouse::getY() { return y; }
bool Mouse::getLeft() { return left; }
bool Mouse::getRight() { return right; }
bool Mouse::getMiddle() { return middle; }

void Mouse::update()
{
    uint16_t xNewMickeys, yNewMickeys;
    uint16_t leftNewPresses, leftNewReleases, rightNewPresses, rightNewReleases;

    // Get updated movement
    _asm
    {
        mov ax, MOUSE_MOVEMENT
        int MOUSE_INTERRUPT
        mov [xNewMickeys], cx
        mov [yNewMickeys], dx
    }

    // Get updated button presses / releases
    _asm
    {
        // Get left button presses
        mov ax, MOUSE_PRESS
        mov bx, MOUSE_LEFT
        int MOUSE_INTERRUPT
        mov [leftNewPresses], bx

        // Get right button presses
        mov ax, MOUSE_PRESS
        mov bx, MOUSE_RIGHT
        int MOUSE_INTERRUPT
        mov [rightNewPresses], bx

        // Get left button releases
        mov ax, MOUSE_RELEASE
        mov bx, MOUSE_LEFT
        int MOUSE_INTERRUPT
        mov [leftNewReleases], bx

        // Get rigt button presses
        mov ax, MOUSE_RELEASE
        mov bx, MOUSE_RIGHT
        int MOUSE_INTERRUPT
        mov [rightNewReleases], bx
    }

    // Update counts with "leftovers" from previous
    xMickeys += xNewMickeys;
    yMickeys += yNewMickeys;

    leftPresses += leftNewPresses;
    leftReleases += leftNewReleases;
    rightPresses += rightNewPresses;
    rightReleases += rightNewReleases;

    // Update (x,y) position and track "leftover" mickeys, along with press / release state.
    x += xMickeys / mickeyScale;
    y += yMickeys / mickeyScale;
    xMickeys %= mickeyScale;
    yMickeys %= mickeyScale;

    left = (leftPresses > leftReleases);
    right = (rightPresses > rightReleases);

    // Apply limits to x / y (to keep the mouse on screen)
    x = x < 0 ? 0 : x >= xLimit ? xLimit : x;
    y = y < 0 ? 0 : y >= xLimit ? xLimit : y;
}

void Mouse::reset(uint16_t _xLimit, uint16_t _yLimit, uint8_t _mickeyScale)
{
    xLimit = _xLimit;
    yLimit = _yLimit;
    mickeyScale = _mickeyScale;
}
