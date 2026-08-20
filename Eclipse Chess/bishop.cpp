#include "bishop.h"
bishop::bishop(int _r, int _c, COLOR c, Board* b) :
    piece(_r, _c, c, b)
{

}
char bishop::getype()
{
    if (color == CWHITE)
    {
        return'B';
    }
    else  return'b';
}
void bishop::draw()  const {
    if (color == CWHITE)
    {
        cout << "B";
    }
    else cout << "b";
}
bool bishop::islegal(position d) {
    return (isdiagnol(p, d) and isdiagnolpathclear(p, d, board));
}