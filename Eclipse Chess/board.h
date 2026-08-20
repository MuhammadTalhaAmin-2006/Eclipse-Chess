#pragma once
#include "piece.h"
#include "player.h"
#include "pawn.h"
#include "bishop.h"
#include "king.h"
#include "queen.h"
#include "knight.h"
#include "rook.h"
#include<string>
#include<vector>

class piece;
class Board {
    COLOR Turn;
    piece* grid[8][8];
    position LastFrom;
    position LastTo;
    bool Hpos[8][8];

    vector<string> positionHistory;
public:
    struct BoardState
    {
        char pieceType[8][8];
        bool moved[8][8];

        COLOR turn;

        position lastFrom;
        position lastTo;

        position enPassantSquare;
        bool enPassantAvailable;
    };
    vector<BoardState> undoHistory;
    vector<BoardState> redoHistory;
    position enpassantsquare;
    bool enpassantavailable;
    Board();
    ~Board();
    void findking(COLOR turn, int& kr, int& kc);
    bool check(COLOR turn);
    bool selfcheck(position s, position d);
    bool checkmate(COLOR turn);
    bool stalemate(COLOR turn);
    bool pawnpromotion(position p);
    void dopawnpromotion(position d);
    void savefile(player players[], COLOR turn);
    void loadfile(player players[], COLOR& turn);
    //void highlight(position s);
    void SetLastMove(position from, position to);
    position GetLastFrom() const;
    position GetLastTo() const;
    void doenpassant(position s, position d);
    //void unhighlight();
    bool cancastle(position s, position d);
    void docastle(position s, position d);
    void initializeboard();
    //void displayboard();
    piece* PieceAt(position p);
    bool isvalidsource(COLOR Turn, position s);
    // New: raw attack test, no self-check recursion
    bool attackssquare(position s, position d);
    bool isvaliddestination(position s, position d);
    bool islegalmove(position s, position d);
    void upgradeboard(position s, position d);
    void changeturn();
    string boardToString();
    COLOR& getturn();
    void promotePawn(position p, char piece);
    bool threefoldRepetition();
    void saveState();
    void restoreState(const BoardState& state);
    BoardState currentState();
    void Undo();
    int historySize() const { return (int)undoHistory.size(); }
    void gotoHistory(int index);
    void Redo();
    piece* ClonePiece(char type, int r, int c, bool moved);
    // void play();
};