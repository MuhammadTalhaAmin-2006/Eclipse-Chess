#pragma once
#include "piece.h"

class pawn :public piece {
public:
    pawn(int r, int c, COLOR col, Board* board);
    void draw() const override;
    virtual bool islegal(position d)override;
    virtual char getype() override;

};
