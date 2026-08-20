#pragma once
#include "piece.h"
class king :
    public piece
{
public:
    king(int r, int c, COLOR col, Board* board);
    void draw() const override;
    virtual bool islegal(position d)override;
    virtual char getype() override;

};

