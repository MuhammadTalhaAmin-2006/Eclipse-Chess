#include "rook.h"
rook::rook(int _r, int _c, COLOR c, Board* b) :
    piece(_r, _c, c, b)
{

}
char rook::getype()
{
    if (color == CWHITE)
    {
        return'R';
    }
    else  return'r';
}
void rook::draw()  const {
    if (color == CWHITE)
    {
        cout << "R";
    }
    else cout << "r";
}
bool rook::islegal(position d) {
    return ((ishorizontal(p, d) and ishorizontalpathclear(p, d, board))
        or
        (isvertical(p, d) and isverticalpathclear(p, d, board)));
}