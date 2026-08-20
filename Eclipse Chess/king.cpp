#include "king.h"
#include"board.h"
#include"queen.h"

king::king(int _r, int _c, COLOR c, Board* b) :
    piece(_r, _c, c, b)
{

}
void king::draw()  const {
    if (color == CWHITE)
    {
        cout << "K";
    }
    else cout << "k";
}
char king::getype()
{
    if (color == CWHITE)
    {
        return'K';
    }
    else  return'k';
}
bool king::islegal(position d)
{
    int dr = p.ri - d.ri;
    int dc = p.ci - d.ci;

    if (dr == 0 and abs(dc) == 2)
        return board->cancastle(p, d);

    queen queen1(p.ri, p.ci, color, board);

    return queen1.islegal(d) and abs(dr) <= 1 and abs(dc) <= 1;
}
