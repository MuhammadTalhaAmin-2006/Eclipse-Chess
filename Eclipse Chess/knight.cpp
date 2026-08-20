#include "knight.h"

knight::knight(int _r, int _c, COLOR c, Board* b) :
    piece(_r, _c, c, b)
{

}
void knight::draw()  const {
    if (color == CWHITE)
    {
        cout << "N";
    }
    else cout << "n";
}
char knight::getype()
{
    if (color == CWHITE)
    {
        return'N';
    }
    else  return'n';
}
bool knight::islegal(position d) {
    int dr = p.ri - d.ri;
    int dc = p.ci - d.ci;

    if ((abs(dr) == 1 and abs(dc) == 2) or (abs(dr) == 2 and abs(dc) == 1))
    {
        return true;
    }

    return false;
}