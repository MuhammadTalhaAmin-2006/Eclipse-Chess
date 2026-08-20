#pragma once
#pragma once
#include "raylib.h"
#include "rlgl.h"
#include <string>

#include "board.h"
#include "player.h"

enum GameState
{

    MAIN_MENU,
    PLAYER_SETUP,
    THEME_SELECT,
    PLAYING,
    PROMOTION,
    GAME_OVER
};

enum Theme
{
    THEME_AURORA_BLUE,
    THEME_INTERSTELLAR,
    THEME_COSMIC_CYAN,
    THEME_NEBULA_PURPLE,
    THEME_LUNAR_STEEL,
    THEME_COUNT
};

class Game
{
private:

    Board board;
    player players[2];
    Font font;
    Font titleFont;
    Font uiFont;
    COLOR Turn;
    GameState state;

    bool Hpos[8][8];
    position selected;
    bool pieceselected;
    bool lastMoveWasCapture = false;
    string whitename;
    string blackname;
    bool isDraw = false;
    string drawReason = "";
    bool enteringwhite;
    bool enteringblack;
    Sound moveSound;
    Sound captureSound;
    Music bgm;
    bool promotionPending;
    position promotionPos;
    COLOR promotionColor;
    Rectangle promotionCards[4];
    int hoveredPromotion;

    int selectedTheme = -1;
    int hoveredTheme = -1;
    Rectangle themeCards[THEME_COUNT];

    const int ScreenWidth = 1600;
    const int ScreenHeight = 900;
    const int CellSize = 100;
    RenderTexture2D gameTexture;
    Texture2D b_bishop;
    Texture2D b_king;
    Texture2D b_knight;
    Texture2D b_pawn;
    Texture2D b_queen;
    Texture2D b_rook;

    Texture2D wallpaper;

    Texture2D w_bishop;
    Texture2D w_king;
    Texture2D w_knight;
    Texture2D w_pawn;
    Texture2D w_queen;
    Texture2D w_rook;

    bool cachedCheck = false;
    bool cachedCheckmate = false;

public:

    Game();
    ~Game();

    void Init();
    void Run();

    void Update();
    void Draw();
    void DrawPromotionWindow();
    void HandlePromotion();
    void DrawMenu();
    void Menu();
    void DrawLastMove();
    void DrawPlayerSetup();
    void SetupPlayers();

    void DrawThemeSelect();
    void SelectTheme();
    Color GetLightSquareColor();
    Color GetDarkSquareColor();

    void DrawBoard();
    void DrawPieces();
    void DrawSidePanel();

    void HandleMouse();

    void Highlight(position);
    void UnHighlight();

    void DrawGameOver();

    void LoadTextures();
    void UnloadTextures();
};