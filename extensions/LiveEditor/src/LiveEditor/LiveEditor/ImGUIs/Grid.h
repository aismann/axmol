#pragma once

#include "axmol/axmol.h"

class Grid
{
public:
    enum GritType
    {
        normal,
        isometric,
        hexametric,
    };

    Grid();
    ~Grid();
    void drawGrid();

//private:
    ax::Color color;
    ax::Vec2 start = ax::Vec2(0, 0);
    ax::Vec2 size  = ax::Vec2(20,20);
    GritType gritType;
    bool snap;
    bool flip;
    bool visible;
    bool cross = true;
    float globalZOrder;
};
