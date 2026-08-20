#include "queen.h"
#include "bishop.h"
#include"rook.h"
queen::queen(int _r, int _c, COLOR c, Board* b) :
    piece(_r, _c, c, b)
{

}
char queen::getype()
{
    if (color == CWHITE)
    {
        return'Q';
    }
    else  return'q';
}
void queen::draw()  const {
    if (color == CWHITE)
    {
        cout << "Q";
    }
    else cout << "q";
}
bool queen::islegal(position d) {
    bishop bishop1(p.ri, p.ci, color, board);
    rook rook1(p.ri, p.ci, color, board);

    return (bishop1.islegal(d) or rook1.islegal(d));
}