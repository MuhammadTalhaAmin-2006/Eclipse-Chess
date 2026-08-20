#include "board.h"
#include <iostream>
#include <iomanip>
#include <windows.h> 
#include <conio.h>
#include "fstream"
using namespace std;

void Board::initializeboard() {
    for (int r = 0; r < 8; r++)
    {
        for (int c = 0; c < 8; c++)
        {
            grid[r][c] = nullptr;
        }
    }

    for (int i = 0; i < 8; i++) {
        grid[1][i] = new pawn(1, i, CBLACK, this);
    }
    grid[0][0] = new rook(0, 0, CBLACK, this);
    grid[0][7] = new rook(0, 7, CBLACK, this);
    grid[0][1] = new knight(0, 1, CBLACK, this);
    grid[0][6] = new knight(0, 6, CBLACK, this);
    grid[0][2] = new bishop(0, 2, CBLACK, this);
    grid[0][5] = new bishop(0, 5, CBLACK, this);
    grid[0][3] = new queen(0, 3, CBLACK, this);
    grid[0][4] = new king(0, 4, CBLACK, this);

    for (int i = 0; i < 8; i++) {
        grid[6][i] = new pawn(6, i, CWHITE, this);
    }
    grid[7][0] = new rook(7, 0, CWHITE, this);
    grid[7][7] = new rook(7, 7, CWHITE, this);
    grid[7][1] = new knight(7, 1, CWHITE, this);
    grid[7][6] = new knight(7, 6, CWHITE, this);
    grid[7][2] = new bishop(7, 2, CWHITE, this);
    grid[7][5] = new bishop(7, 5, CWHITE, this);
    grid[7][3] = new queen(7, 3, CWHITE, this);
    grid[7][4] = new king(7, 4, CWHITE, this);
    saveState();

}
Board::Board() {
    Turn = CWHITE;
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            grid[i][j] = nullptr;
            Hpos[i][j] = false;
        }
    }
    LastFrom = { -1, -1 };
    LastTo = { -1, -1 };
    enpassantsquare = { -1,-1 };
    enpassantavailable = false;
}

Board::~Board() {
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            delete grid[r][c];
        }
    }
}

//void Board::displayboard() {
//    cout << setw(5) << "A" << setw(3) << "B" << setw(3) << "C" << setw(3) << "D" << setw(3) << "E" << setw(3)
//        << "F" << setw(3) << "G" << setw(3) << "H" << "\n\n\n";
//    for (int i = 0;i < 8;i++)
//    {
//        cout << i + 1 << "|";
//        for (int j = 0; j < 8; j++)
//        {
//            if (Hpos[i][j] == true)
//            {
//                cout << setw(3) << "x";
//            }
//            else if (grid[i][j] == nullptr)
//            {
//                cout << setw(3) << "-";
//            }
//            else
//            {
//                cout << setw(3);
//                grid[i][j]->draw();
//            }
//        }
//
//        cout << setw(3) << "|" << 8 - i;
//        cout << "\t\n\n";
//    }
//    cout << endl << setw(5) << "A" << setw(3) << "B" << setw(3) << "C" << setw(3) << "D" << setw(3) << "E" << setw(3)
//        << "F" << setw(3) << "G" << setw(3) << "H";
//}
piece* Board::PieceAt(position p)
{
    return grid[p.ri][p.ci];
}
//void Board::highlight(position s) {
//    unhighlight();
//    for (int i = 0; i < 8; i++) {
//        for (int j = 0; j < 8; j++) {
//            position d;
//            d.ri = i;
//            d.ci = j;
//            if (islegalmove(s, d)) {
//                Hpos[i][j] = true;
//            }
//        }
//    }
//}
//
//void Board::unhighlight() {
//    for (int i = 0; i < 8; i++) {
//        for (int j = 0; j < 8; j++) {
//            Hpos[i][j] = false;
//        }
//    }
//}
bool Board::isvalidsource(COLOR Turn, position s) {
    if ((s.ci < 0) or (s.ci > 7) or (s.ri < 0) or (s.ri > 7)) {
        return false;
    }
    if (grid[s.ri][s.ci] == nullptr) {
        return false;
    }
    if (Turn == CWHITE and grid[s.ri][s.ci]->getcolor() == CBLACK) {
        return false;
    }

    if (Turn == CBLACK and grid[s.ri][s.ci]->getcolor() == CWHITE) {
        return false;
    }

    return true;
}
// New: raw attack test, no self-check recursion
bool Board::attackssquare(position s, position d)
{
    if (grid[s.ri][s.ci] == nullptr) {
        return false;
    }
    if ((d.ci < 0) or (d.ci > 7) or (d.ri < 0) or (d.ri > 7)) {
        return false;
    }
    if (grid[d.ri][d.ci] != nullptr and grid[s.ri][s.ci]->getcolor() == grid[d.ri][d.ci]->getcolor()) {
        return false;
    }
    return grid[s.ri][s.ci]->islegal(d);
}
bool Board::isvaliddestination(position s, position d) {
    if ((d.ci < 0) or (d.ci > 7) or (d.ri < 0) or (d.ri > 7)) {
        return false;
    }

    if (grid[d.ri][d.ci] != nullptr and grid[s.ri][s.ci]->getcolor() == grid[d.ri][d.ci]->getcolor())
    {
        return false;
    }
    if (!grid[s.ri][s.ci]->islegal(d))
    {
        return false;
    }
    if (selfcheck(s, d))
    {
        return false;
    }
    return true;
}
bool Board::islegalmove(position s, position d) {
    return isvaliddestination(s, d) and !selfcheck(s, d);
}
void Board::findking(COLOR turn, int& kr, int& kc)
{
    char kingchar;
    if (turn == CWHITE)
    {
        kingchar = 'K';
    }
    else {
        kingchar = 'k';
    }

    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            if (grid[i][j] != nullptr and grid[i][j]->getype() == kingchar)
            {
                kr = i;
                kc = j;
                return;
            }
        }
    }
}
bool Board::cancastle(position s, position d)
{
    piece* king = grid[s.ri][s.ci];
    if (king == nullptr) {
        return false;
    }
    if (toupper(king->getype()) != 'K') {
        return false;
    }
    if (king->hasmoved()) {
        return false;
    }
    if (check(king->getcolor())) {
        return false;
    }
    if (d.ci == s.ci + 2)
    {
        piece* rook = grid[s.ri][7];
        if (rook == nullptr) {
            return false;
        }
        if (toupper(rook->getype()) != 'R') {
            return false;
        }
        if (rook->hasmoved()) {
            return false;
        }
        if (grid[s.ri][5] != nullptr) {
            return false;
        }
        if (grid[s.ri][6] != nullptr) {
            return false;
        }
        if (selfcheck(s, { s.ri,5 })) {
            return false;
        }
        if (selfcheck(s, d)) {
            return false;
        }
        return true;
    }
    if (d.ci == s.ci - 2)
    {
        piece* rook = grid[s.ri][0];

        if (rook == nullptr) {
            return false;
        }
        if (toupper(rook->getype()) != 'R') {
            return false;
        }
        if (rook->hasmoved()) {
            return false;
        }
        if (grid[s.ri][1] != nullptr) {
            return false;
        }
        if (grid[s.ri][2] != nullptr) {
            return false;
        }
        if (grid[s.ri][3] != nullptr) {
            return false;
        }
        if (selfcheck(s, { s.ri,3 })) {
            return false;
        }
        if (selfcheck(s, d)) {
            return false;
        }
        return true;
    }
    return false;
}
void Board::docastle(position s, position d)
{
    grid[d.ri][d.ci] = grid[s.ri][s.ci];
    grid[s.ri][s.ci] = nullptr;
    grid[d.ri][d.ci]->setpos(d.ri, d.ci);
    grid[d.ri][d.ci]->setmoved();
    if (d.ci > s.ci)
    {
        grid[d.ri][5] = grid[d.ri][7];
        grid[d.ri][7] = nullptr;

        grid[d.ri][5]->setpos(d.ri, 5);
        grid[d.ri][5]->setmoved();
    }
    else
    {
        grid[d.ri][3] = grid[d.ri][0];
        grid[d.ri][0] = nullptr;
        grid[d.ri][3]->setpos(d.ri, 3);
        grid[d.ri][3]->setmoved();
    }
    SetLastMove(s, d);
    positionHistory.push_back(boardToString());
    redoHistory.clear();
}
bool Board::check(COLOR turn)
{
    int kr, kc;
    findking(turn, kr, kc);

    position king{ kr, kc };

    COLOR king2;
    if (turn == CWHITE) {
        king2 = CBLACK;
    }
    else { king2 = CWHITE; }

    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            if (grid[i][j] != nullptr and grid[i][j]->getcolor() == king2)
            {
                position s{ i, j };

                if (attackssquare(s, king))
                {
                    return true;
                }
            }
        }
    }
    return false;
}
bool Board::selfcheck(position s, position d)
{
    piece* os = grid[s.ri][s.ci];
    piece* od = grid[d.ri][d.ci];

    grid[d.ri][d.ci] = os;
    grid[s.ri][s.ci] = nullptr;

    os->setpos(d.ri, d.ci);

    COLOR turn = os->getcolor();
    bool result = check(turn);

    grid[s.ri][s.ci] = os;
    grid[d.ri][d.ci] = od;

    os->setpos(s.ri, s.ci);
    return result;

}
void Board::upgradeboard(position s, position d)
{
    if (grid[d.ri][d.ci] != nullptr)
        delete grid[d.ri][d.ci];

    enpassantavailable = false;

    grid[d.ri][d.ci] = grid[s.ri][s.ci];
    grid[s.ri][s.ci] = nullptr;

    if (toupper(grid[d.ri][d.ci]->getype()) == 'P')
    {
        if (abs(s.ri - d.ri) == 2)
        {
            enpassantavailable = true;
            enpassantsquare = { (s.ri + d.ri) / 2, s.ci };
        }
    }

    grid[d.ri][d.ci]->setpos(d.ri, d.ci);
    grid[d.ri][d.ci]->setmoved();

    SetLastMove(s, d);
    positionHistory.push_back(boardToString());
    redoHistory.clear();
}
void Board::doenpassant(position s, position d)
{
    delete grid[s.ri][d.ci];
    grid[s.ri][d.ci] = nullptr;

    enpassantavailable = false;

    grid[d.ri][d.ci] = grid[s.ri][s.ci];
    grid[s.ri][s.ci] = nullptr;

    grid[d.ri][d.ci]->setpos(d.ri, d.ci);
    grid[d.ri][d.ci]->setmoved();

    SetLastMove(s, d);
    positionHistory.push_back(boardToString());
    redoHistory.clear();
    saveState();
}
void Board::changeturn()
{
    if (Turn == CWHITE)
    {
        Turn = CBLACK;
    }
    else if (Turn == CBLACK)
    {
        Turn = CWHITE;
    }
}
bool Board::checkmate(COLOR turn)
{
    if (!check(turn))
        return false;

    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            if (grid[i][j] != nullptr and grid[i][j]->getcolor() == turn)
            {
                position s{ i, j };

                for (int x = 0; x < 8; x++)
                {
                    for (int y = 0; y < 8; y++)
                    {
                        position d{ x, y };

                        if (isvaliddestination(s, d) and !selfcheck(s, d))
                        {
                            return false;
                        }
                    }

                }
            }
        }
    }
    return true;
}
bool Board::stalemate(COLOR turn)
{
    if (check(turn))
        return false;

    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            if (grid[i][j] != nullptr and grid[i][j]->getcolor() == turn)
            {
                position s{ i, j };

                for (int x = 0; x < 8; x++)
                {
                    for (int y = 0; y < 8; y++)
                    {
                        position d{ x, y };

                        if (isvaliddestination(s, d) and !selfcheck(s, d))
                        {
                            return false;
                        }
                    }
                }
            }
        }
    }
    return true;
}
bool Board::pawnpromotion(position p)
{
    if (grid[p.ri][p.ci] == nullptr)
        return false;

    piece* pawn = grid[p.ri][p.ci];

    if (pawn->getcolor() == CWHITE and pawn->getype() == 'P' and p.ri == 0)
        return true;

    if (pawn->getcolor() == CBLACK and pawn->getype() == 'p' and p.ri == 7)
        return true;

    return false;
}
void Board::savefile(player players[], COLOR turn)
{
    ofstream wrt("chess.txt");

    if (!wrt)
    {
        cout << "file not found";
        exit(1);
    }
    string name0 = players[0].getname();
    string name1 = players[1].getname();

    if (name0.empty()) {
        name0 = "Player1";
    }
    if (name1.empty()) {
        name1 = "Player2";
    }

    wrt << name0 << endl;
    wrt << name1 << endl;
    wrt << turn << endl;
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            if (grid[i][j] == nullptr)
            {
                wrt << "- ";
            }
            else
            {
                wrt << grid[i][j]->getype() << " ";
                wrt << grid[i][j]->hasmoved() << " ";
            }
        }
        wrt << endl;
    }

    wrt.close();
}
void Board::loadfile(player players[], COLOR& turn)
{
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            delete grid[i][j];
            grid[i][j] = nullptr;
        }
    }
    ifstream rdr("chess.txt");

    if (!rdr)
    {
        cout << "file not found";
        exit(1);
    }
    string n1, n2;
    getline(rdr, n1);
    getline(rdr, n2);
    players[0].init(n1, CWHITE);
    players[1].init(n2, CBLACK);
    int t;
    rdr >> t;
    if (t == 0)
        turn = CWHITE;
    else
        turn = CBLACK;
    Turn = turn;
    char chr;
    bool moved;

    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            rdr >> chr;

            COLOR color;

            if (chr >= 'A' and chr <= 'Z') {
                color = CWHITE;
            }
            else {
                color = CBLACK;
            }
            if (chr == '-')
            {
                grid[i][j] = nullptr;
            }
            else
            {
                rdr >> moved;

                if (chr == 'p' or chr == 'P') {
                    grid[i][j] = new pawn(i, j, color, this);
                }
                else if (chr == 'r' or chr == 'R') {
                    grid[i][j] = new rook(i, j, color, this);
                }
                else if (chr == 'n' or chr == 'N') {
                    grid[i][j] = new knight(i, j, color, this);
                }
                else if (chr == 'b' or chr == 'B') {
                    grid[i][j] = new bishop(i, j, color, this);
                }

                else if (chr == 'q' or chr == 'Q') {
                    grid[i][j] = new queen(i, j, color, this);
                }
                else if (chr == 'k' or chr == 'K') {
                    grid[i][j] = new king(i, j, color, this);
                }

                if (moved) {
                    grid[i][j]->setmoved();
                }
            }
        }
    }
}
void Board::dopawnpromotion(position d)
{
    char chr;
    cout << "enter Q/q for Queen" << endl;
    cout << "enter N/n for Knight" << endl;
    cout << "enter B/b for Bishop" << endl;
    cout << "enter R/r for Rook" << endl;

    cin >> chr;
    chr = toupper(chr);

    delete grid[d.ri][d.ci];

    if (chr == 'Q')
    {
        if (Turn == CWHITE)
        {
            grid[d.ri][d.ci] = new queen(d.ri, d.ci, CWHITE, this);
            return;
        }
        else if (Turn == CBLACK)
        {
            grid[d.ri][d.ci] = new queen(d.ri, d.ci, CBLACK, this);
            return;
        }
    }
    else if (chr == 'N')
    {
        if (Turn == CWHITE)
        {
            grid[d.ri][d.ci] = new knight(d.ri, d.ci, CWHITE, this);
            return;
        }
        else if (Turn == CBLACK)
        {
            grid[d.ri][d.ci] = new knight(d.ri, d.ci, CBLACK, this);
            return;
        }
    }
    else if (chr == 'B')
    {
        if (Turn == CWHITE)
        {
            grid[d.ri][d.ci] = new bishop(d.ri, d.ci, CWHITE, this);
            return;
        }
        else if (Turn == CBLACK)
        {
            grid[d.ri][d.ci] = new bishop(d.ri, d.ci, CBLACK, this);
            return;
        }
    }
    else if (chr == 'R')
    {
        if (Turn == CWHITE)
        {
            grid[d.ri][d.ci] = new rook(d.ri, d.ci, CWHITE, this);
            return;
        }
        else if (Turn == CBLACK)
        {
            grid[d.ri][d.ci] = new rook(d.ri, d.ci, CBLACK, this);
            return;
        }
    }
}
void Board::SetLastMove(position from, position to)
{
    LastFrom = from;
    LastTo = to;
}

position Board::GetLastFrom() const
{
    return LastFrom;
}

position Board::GetLastTo() const
{
    return LastTo;
}
//void Board::play() {
//    position s, d;
//    char sourceci, sourceri;
//    char destinationci, destinationri;
//    player playername[2];
//    string n1, n2;
//    cout << "enter L or l if u want to load previous game or not" << endl;
//    char chr;
//    cin >> chr;
//
//    cin.ignore();
//
//    chr = toupper(chr);
//
//    if (chr == 'L') {
//        loadfile(playername, Turn);
//    }
//    else {
//        initializeboard();
//    }
//    cout << "Enter player 1 name who will play as White " << endl;
//    cin >> n1;
//    cout << "Enter player 2 name who will play as Black " << endl;
//    cin >> n2;
//    playername[0].init(n1, CWHITE);
//    playername[1].init(n2, CBLACK);
//    _getch();
//    system("cls");
//
//    displayboard();
//    do {
//
//        cout << endl << endl;
//        cout << playername[Turn].getname() << "'s turn " << endl;
//        if (Turn == CWHITE) {
//            cout << "(White)" << endl;
//        }
//        else {
//            cout << "(Black)" << endl;
//        }
//        do {
//            cout << "enter coordinates for choosing eg A4 ";
//            cin >> sourceci >> sourceri;
//
//            s.ci = toupper(sourceci) - 'A';
//            s.ri = sourceri - '1';
//
//            if (!isvalidsource(Turn, s)) {
//                cout << "invalid choosing, choose correct piece accrding to the turn." << endl;
//            }
//        } while (!isvalidsource(Turn, s));
//        /*highlight(s);*/
//        char c;
//        cin >> c;
//        cout << "enter h to see legal moves of the peice";
//       if (c == 'H')
//        {
//            highlight(s);
//        }
//        else {
//            unhighlight();
//        }
//        system("cls");
//        displayboard();
//        do {
//            cout << "enter coordinates for moving eg A4 ";
//            cin >> destinationci >> destinationri;
//
//            d.ci = toupper(destinationci) - 'A';
//            d.ri = destinationri - '1';
//
//            if (!isvaliddestination(s, d)) {
//                cout << "invalid move enter cordinate again accoriding to rules ." << endl;
//            }
//        } while (!isvaliddestination(s, d));
//        unhighlight();
//
//        upgradeboard(s, d);
//
//        if (pawnpromotion(d))
//        {
//            dopawnpromotion(d);
//        }
//
//        changeturn();
//        savefile(playername, Turn);
//        system("cls");
//        if (checkmate(Turn))
//        {
//            cout << "game over" << endl;
//            cout << "kazanan " << playername[1 - Turn].getname() << endl;
//            break;
//        }
//        else if (check(Turn))
//        {
//            cout << "check" << endl;
//        }
//        else if (stalemate(Turn))
//        {
//            cout << "draw" << endl;
//            break;
//        }
//        displayboard();
//
//    } while (true);
//}
COLOR& Board::getturn()
{
    return Turn;
}


string Board::boardToString()
{
    string s;
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            if (grid[i][j] == nullptr)
            {
                s += '-';
            }
            else
            {
                s += grid[i][j]->getype();
            }
        }
    }
    s += (Turn == CWHITE) ? 'W' : 'B';
    return s;
}

bool Board::threefoldRepetition()
{
    string current = boardToString();
    int count = 0;

    for (size_t i = 0; i < positionHistory.size(); i++)
    {
        if (positionHistory[i] == current)
        {
            count++;
        }
    }

    if (count >= 3)
    {
        return true;
    }
    return false;
}

void Board::promotePawn(position p, char piece)
{
    delete grid[p.ri][p.ci];

    switch (piece)
    {
    case 'Q': grid[p.ri][p.ci] = new queen(p.ri, p.ci, CWHITE, this); break;
    case 'R': grid[p.ri][p.ci] = new rook(p.ri, p.ci, CWHITE, this); break;
    case 'B': grid[p.ri][p.ci] = new bishop(p.ri, p.ci, CWHITE, this); break;
    case 'N': grid[p.ri][p.ci] = new knight(p.ri, p.ci, CWHITE, this); break;

    case 'q': grid[p.ri][p.ci] = new queen(p.ri, p.ci, CBLACK, this); break;
    case 'r': grid[p.ri][p.ci] = new rook(p.ri, p.ci, CBLACK, this); break;
    case 'b': grid[p.ri][p.ci] = new bishop(p.ri, p.ci, CBLACK, this); break;
    case 'n': grid[p.ri][p.ci] = new knight(p.ri, p.ci, CBLACK, this); break;
    }
    redoHistory.clear();
}
piece* Board::ClonePiece(char type, int r, int c, bool moved)
{
    piece* p = nullptr;
    COLOR clr = (type >= 'A' and type <= 'Z') ? CWHITE : CBLACK;
    switch (toupper(type))
    {
    case 'P':
        p = new pawn(r, c, clr, this);
        break;
    case 'R':
        p = new rook(r, c, clr, this);
        break;
    case 'N':
        p = new knight(r, c, clr, this);
        break;
    case 'B':
        p = new bishop(r, c, clr, this);
        break;
    case 'Q':
        p = new queen(r, c, clr, this);
        break;
    case 'K':
        p = new king(r, c, clr, this);
        break;
    }
    if (p != nullptr and moved)
        p->setmoved();
    return p;
}
Board::BoardState Board::currentState()
{
    BoardState state;

    for (int r = 0; r < 8; r++)
    {
        for (int c = 0; c < 8; c++)
        {
            if (grid[r][c] == nullptr)
            {
                state.pieceType[r][c] = '-';
                state.moved[r][c] = false;
            }
            else
            {
                state.pieceType[r][c] = grid[r][c]->getype();
                state.moved[r][c] = grid[r][c]->hasmoved();
            }
        }
    }

    state.turn = Turn;

    state.lastFrom = LastFrom;
    state.lastTo = LastTo;

    state.enPassantAvailable = enpassantavailable;
    state.enPassantSquare = enpassantsquare;

    return state;
}
void Board::saveState()
{
    undoHistory.push_back(currentState());
}
void Board::restoreState(const BoardState& state)
{
    for (int r = 0; r < 8; r++)
    {
        for (int c = 0; c < 8; c++)
        {
            delete grid[r][c];
            grid[r][c] = nullptr;

            if (state.pieceType[r][c] != '-')
            {
                grid[r][c] = ClonePiece(
                    state.pieceType[r][c],
                    r,
                    c,
                    state.moved[r][c]
                );
            }
        }
    }

    Turn = state.turn;

    LastFrom = state.lastFrom;
    LastTo = state.lastTo;

    enpassantavailable = state.enPassantAvailable;
    enpassantsquare = state.enPassantSquare;
}
void Board::Undo()
{
    if (undoHistory.size() <= 1)
        return;

    redoHistory.push_back(currentState());

    undoHistory.pop_back();

    restoreState(undoHistory.back());
}
void Board::Redo()
{
    if (redoHistory.empty())
        return;

    BoardState state = redoHistory.back();

    redoHistory.pop_back();

    undoHistory.push_back(state);

    restoreState(state);
}