#pragma once
#include "piece.h"
class knight :
    public piece
{
public:
    knight(int r, int c, COLOR col, Board* board);
    void draw() const override;
    virtual bool islegal(position d)override;
    virtual char getype() override;

};

