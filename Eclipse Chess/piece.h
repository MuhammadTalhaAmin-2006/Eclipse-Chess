#define WIN32_LEAN_AND_MEAN
#pragma once

#include <iostream>
using namespace std;
#include "Header.h"

class Board;

class piece {
protected:
    position p;
    COLOR color;
    Board* board;
    bool moved;
    static  bool isvertical(position s, position d);
    static  bool ishorizontal(position s, position d);
    static  bool isdiagnol(position s, position d);

    static bool isverticalpathclear(position s, position d, Board* b);
    static bool ishorizontalpathclear(position s, position d, Board* b);
    static bool isdiagnolpathclear(position s, position d, Board* b);

public:
    piece(int _r, int _c, COLOR c, Board* b)
    {
        p.ri = _r;
        p.ci = _c;
        board = b;
        color = c;
        moved = false;
    }

    virtual ~piece() {}
    virtual void draw() const = 0;
    virtual bool islegal(position d) = 0;
    virtual char getype() = 0;
    COLOR getcolor() const {
        return color;
    }
    void setpos(int _r, int _c)
    {
        p.ri = _r; p.ci = _c;
    }
    position getpos()const {
        return p;
    }
    bool hasmoved() const
    {
        return moved;
    }

    void setmoved(bool x = true)
    {
        moved = x;
    }
};
