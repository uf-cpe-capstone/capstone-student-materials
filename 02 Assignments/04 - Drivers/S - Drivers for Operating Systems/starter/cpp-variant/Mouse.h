#pragma once

class Mouse
{
    int16_t x, y;
    bool left, middle, right;

    uint8_t mickeyScale;
    uint16_t xLimit, yLimit;

    int16_t xMickeys, yMickeys;
    int16_t leftPresses, leftReleases, rightPresses, rightReleases;

    static Mouse *instance;
    static bool isPresent();

    Mouse();

public:
    static Mouse *getInstance();

    uint16_t getX();
    uint16_t getY();
    bool getLeft();
    bool getRight();
    bool getMiddle();

    void update();
    void reset(uint16_t _xLimit, uint16_t _yLimit, uint8_t _mickeyScale = 8);
};
