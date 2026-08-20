#include "pawn.h"
#include "board.h"
pawn::pawn(int _r, int _c, COLOR c, Board* b) :
    piece(_r, _c, c, b)
{

}
char pawn::getype()
{
    if (color == CWHITE)
    {
        return'P';
    }
    else  return'p';
}
void pawn::draw()  const {
    if (color == CWHITE)
    {
        cout << "P";
    }
    else cout << "p";
}
bool pawn::islegal(position d) {
    int dr = d.ri - p.ri;
    int dc = d.ci - p.ci;

    if (color == CWHITE)
    {
        if (dr == -1 and dc == 0 and board->PieceAt(d) == nullptr) {
            return true;
        }

        if (dr == -2 and dc == 0 and p.ri == 6 and board->PieceAt(position{ p.ri - 1, p.ci }) == nullptr and board->PieceAt(d) == nullptr)
        {
            return true;
        }

        if (dr == -1 and (dc == 1 or dc == -1) and board->PieceAt(d) != nullptr and board->PieceAt(d)->getcolor() == CBLACK)
        {
            return true;
        }
        if (dr == -1 and (dc == 1 or dc == -1))
        {
            if (board->enpassantavailable and d.ri == board->enpassantsquare.ri and d.ci == board->enpassantsquare.ci)
            {
                return true;
            }
        }
    }
    if (color == CBLACK)
    {
        if (dr == 1 and dc == 0 and board->PieceAt(d) == nullptr)
        {
            return true;
        }
        if (dr == 2 and dc == 0 and p.ri == 1 and board->PieceAt(position{ p.ri + 1, p.ci }) == nullptr and board->PieceAt(d) == nullptr)
        {
            return true;
        }
        if (dr == 1 and (dc == 1 or dc == -1) and board->PieceAt(d) != nullptr and board->PieceAt(d)->getcolor() == CWHITE)
        {
            return true;
        }
        if (dr == 1 and (dc == 1 or dc == -1))
        {
            if (board->enpassantavailable and d.ri == board->enpassantsquare.ri and d.ci == board->enpassantsquare.ci)
            {
                return true;
            }
        }
    }

    return false;
}