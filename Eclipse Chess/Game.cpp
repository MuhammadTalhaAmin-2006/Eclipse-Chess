#include "Game.h"
#include <iostream>
#include <cstring>
using namespace std;

static string toastMessage = "";
static float toastTimer = 0.0f;
static Color toastColor = GREEN;
static bool Cpos[8][8];

static void ShowToast(const string& msg, Color color, float duration = 1.0f)
{
    toastMessage = msg;
    toastColor = color;
    toastTimer = duration;
}

struct ThemeData
{
    const char* name;
    const char* medal;
    Color medalColor;
    Color light;
    Color dark;
};

static const ThemeData themes[THEME_COUNT] = {
    { "Aurora Blue",   "1st", GOLD,                     { 110,146,255,255 }, { 26,34,50,255 } },
    { "Interstellar",  "2nd", LIGHTGRAY,                { 93,116,170,255 },  { 31,38,56,255 } },
    { "Cosmic Cyan",   "3rd", Color{ 205,127,50,255 },  { 88,176,255,255 },  { 20,29,44,255 } },
    { "Nebula Purple", "4th", GRAY,                     { 160,110,255,255 }, { 35,26,50,255 } },
    { "Lunar Steel",   "5th", GRAY,                     { 180,185,195,255 }, { 40,42,48,255 } }
};

static Vector2 GetVirtualMouse()
{
    Vector2 m = GetMousePosition();
    m.x -= (GetScreenWidth() - 1600) / 2;
    m.y -= (GetScreenHeight() - 900) / 2;
    return m;
}

static void DrawCenteredText(Font font, const char* text, float centerX, float y,
    float fontSize, float spacing, Color color)
{
    float w = MeasureTextEx(font, text, fontSize, spacing).x;
    DrawTextEx(font, text, { centerX - w / 2, y }, fontSize, spacing, color);
}

static Color HoverColor(Vector2 mouse, Rectangle rect, Color baseColor, Color hoverColor)
{
    return CheckCollisionPointRec(mouse, rect) ? hoverColor : baseColor;
}
static void DrawCommanderBox(Font uiFont, Vector2 mouse, Rectangle box, const char* label, float labelY, const string& name, bool entering)
{
    bool hover = CheckCollisionPointRec(mouse, box) or entering;
    Color fill = hover ? Color{ 32,45,70,245 } : Color{ 18,22,30,235 };
    Color border = hover ? Color{ 80,170,255,255 } : Color{ 70,120,190,255 };

    DrawCenteredText(uiFont, label, 800, labelY, 22, 1, LIGHTGRAY);
    DrawRectangleRounded(box, 0.25f, 8, fill);
    DrawRectangleRoundedLines(box, 0.25f, 8, border);
    DrawTextEx(uiFont, name.c_str(), { box.x + 20, box.y + 15 }, 28, 1, WHITE);

    if (entering and ((int)(GetTime() * 2) % 2 == 0))
    {
        float x = box.x + 20 + MeasureTextEx(uiFont, name.c_str(), 28, 1).x + 3;
        DrawRectangle(x, box.y + 15, 2, 30, SKYBLUE);
    }
}

// Counts pieces on the board; used to figure out whether an undo/redo restored
// or removed a captured piece, so we can play the right sound for it.
static int CountPieces(Board& board)
{
    int count = 0;
    for (int r = 0; r < 8; r++)
        for (int c = 0; c < 8; c++)
            if (board.PieceAt({ r,c }) != nullptr)
                count++;
    return count;
}

Game::Game()
{
    state = MAIN_MENU;
    Turn = CWHITE;
    pieceselected = false;
    selected = { -1,-1 };
    whitename = "";
    blackname = "";
    enteringwhite = true;
    enteringblack = false;
    promotionPending = false;
    promotionPos = { -1,-1 };
    promotionColor = CWHITE;
    hoveredPromotion = -1;
    selectedTheme = -1;
    hoveredTheme = -1;
    for (int i = 0; i < THEME_COUNT; i++)
        themeCards[i] = { 0,0,0,0 };
    for (int r = 0; r < 8; r++)
        for (int c = 0; c < 8; c++)
            Hpos[r][c] = false;
}
Game::~Game()
{
    UnloadTextures();
    UnloadFont(titleFont);
    UnloadFont(uiFont);
    UnloadSound(moveSound);
    UnloadSound(captureSound);
    StopMusicStream(bgm);
    UnloadMusicStream(bgm);
    CloseAudioDevice();
    CloseWindow();
}

void Game::Init()
{
    InitWindow(GetMonitorWidth(0), GetMonitorHeight(0), "Chess");
    ToggleFullscreen();
    SetTargetFPS(120);
    InitAudioDevice();

    moveSound = LoadSound("ChessSounds/move.mp3");
    captureSound = LoadSound("ChessSounds/capture.mp3");
    bgm = LoadMusicStream("ChessSounds/bgm.mp3");
    PlayMusicStream(bgm);
    SetMusicVolume(bgm, 1.0f);
    LoadTextures();
    gameTexture = LoadRenderTexture(1600, 900);
    titleFont = LoadFontEx("Assets/Fonts/Oxanium-ExtraBold.ttf", 80, 0, 0);
    uiFont = LoadFontEx("Assets/Fonts/Oxanium-Medium.ttf", 40, 0, 0);
    SetTextureFilter(titleFont.texture, TEXTURE_FILTER_BILINEAR);
    SetTextureFilter(uiFont.texture, TEXTURE_FILTER_BILINEAR);
}

void Game::LoadTextures()
{
    wallpaper = LoadTexture("Assets/wallpaper.png");
    b_king = LoadTexture("Assets/b_king.png");
    b_queen = LoadTexture("Assets/b_queen.png");
    b_rook = LoadTexture("Assets/b_rook.png");
    b_bishop = LoadTexture("Assets/b_bishop.png");
    b_knight = LoadTexture("Assets/b_knight.png");
    b_pawn = LoadTexture("Assets/b_pawn.png");

    w_king = LoadTexture("Assets/w_king.png");
    w_queen = LoadTexture("Assets/w_queen.png");
    w_rook = LoadTexture("Assets/w_rook.png");
    w_bishop = LoadTexture("Assets/w_bishop.png");
    w_knight = LoadTexture("Assets/w_knight.png");
    w_pawn = LoadTexture("Assets/w_pawn.png");
}
void Game::UnloadTextures()
{
    UnloadTexture(b_bishop);
    UnloadTexture(b_king);
    UnloadTexture(b_knight);
    UnloadTexture(b_pawn);
    UnloadTexture(b_queen);
    UnloadTexture(b_rook);
    UnloadTexture(wallpaper);
    UnloadTexture(w_bishop);
    UnloadTexture(w_king);
    UnloadTexture(w_knight);
    UnloadTexture(w_pawn);
    UnloadTexture(w_queen);
    UnloadTexture(w_rook);
    UnloadRenderTexture(gameTexture);
}

void Game::Update()
{
    UpdateMusicStream(bgm);
    if (toastTimer > 0.0f)
    {
        toastTimer -= GetFrameTime();
        if (toastTimer <= 0.0f)
            toastMessage = "";
    }

    switch (state)
    {
    case MAIN_MENU:      Menu(); break;
    case PLAYER_SETUP:   SetupPlayers(); break;
    case THEME_SELECT:   SelectTheme(); break;
    case PLAYING:
        if (promotionPending) HandlePromotion();
        else                  HandleMouse();
        break;
    case GAME_OVER:
        if (IsKeyPressed(KEY_ENTER))
            state = MAIN_MENU;
        break;
    }
}

void Game::DrawPromotionWindow()
{
    DrawRectangle(0, 0, 1600, 900, Fade(BLACK, 0.65f));
    Rectangle window = { 430,220,740,360 };
    DrawRectangleRounded(window, 0.03f, 8, { 32,36,46,255 });
    DrawRectangleRoundedLines(window, 0.03f, 8, GOLD);
    DrawCenteredText(titleFont, "PROMOTE PAWN", window.x + window.width / 2, window.y + 20, 42, 2, WHITE);
    DrawCenteredText(uiFont, "Choose a piece for promotion", window.x + window.width / 2, window.y + 65, 24, 1, LIGHTGRAY);

    const int startX = 470, startY = 320, w = 140, h = 170, gap = 30;
    Texture2D tex[4];
    if (promotionColor == CWHITE)
    {
        tex[0] = w_queen; tex[1] = w_rook; tex[2] = w_bishop; tex[3] = w_knight;
    }
    else
    {
        tex[0] = b_queen; tex[1] = b_rook; tex[2] = b_bishop; tex[3] = b_knight;
    }
    const char* names[4] = { "Queen","Rook","Bishop","Knight" };
    Vector2 mouse = GetVirtualMouse();
    hoveredPromotion = -1;
    for (int i = 0; i < 4; i++)
    {
        Rectangle r = { (float)(startX + i * (w + gap)), (float)startY, (float)w, (float)h };
        promotionCards[i] = r;
        bool hover = CheckCollisionPointRec(mouse, r);
        if (hover) hoveredPromotion = i;
        Color card = hover ? Color{ 37,99,235,255 } : Color{ 48,54,68,255 };
        DrawRectangleRounded(r, 0.15f, 8, card);
        Rectangle src = { 0,0,(float)tex[i].width,(float)tex[i].height };
        Rectangle dst = { r.x + 30,r.y + 15,80,80 };
        DrawTexturePro(tex[i], src, dst, { 0,0 }, 0, WHITE);
        DrawCenteredText(uiFont, names[i], r.x + r.width / 2, r.y + 120, 20, 1, WHITE);
    }
    DrawCenteredText(uiFont, "Click a piece", 800, 540, 18, 1, LIGHTGRAY);
}

void Game::HandlePromotion()
{
    if (!promotionPending)
        return;
    if (!IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        return;

    Vector2 mouse = GetVirtualMouse();

    for (int i = 0; i < 4; i++)
    {
        if (!CheckCollisionPointRec(mouse, promotionCards[i]))
            continue;

        char promotedPiece = (promotionColor == CWHITE) ? "QRBN"[i] : "qrbn"[i];

        board.promotePawn(promotionPos, promotedPiece);

        promotionPending = false;
        pieceselected = false;
        UnHighlight();

        Turn = (Turn == CWHITE) ? CBLACK : CWHITE;
        board.getturn() = Turn;
        board.saveState();
        board.redoHistory.clear();
        cachedCheck = board.check(Turn);
        cachedCheckmate = board.checkmate(Turn);

        if (cachedCheckmate)
        {
            isDraw = false;
            state = GAME_OVER;
        }
        else if (board.stalemate(Turn))
        {
            isDraw = true;
            drawReason = "STALEMATE";
            state = GAME_OVER;
        }
        else if (board.threefoldRepetition())
        {
            isDraw = true;
            drawReason = "Draw by Threefold Repetition";
            state = GAME_OVER;
        }
        return;
    }
}

void Game::Draw()
{
    BeginTextureMode(gameTexture);
    ClearBackground(BLANK);

    switch (state)
    {
    case MAIN_MENU:    DrawMenu(); break;
    case PLAYER_SETUP: DrawPlayerSetup(); break;
    case THEME_SELECT: DrawThemeSelect(); break;
    case PLAYING:
        DrawBoard();
        DrawPieces();
        DrawSidePanel();
        DrawLastMove();
        if (promotionPending)
            DrawPromotionWindow();
        break;
    case GAME_OVER:
        DrawBoard();
        DrawPieces();
        DrawSidePanel();
        DrawLastMove();
        DrawGameOver();
        break;
    }

    EndTextureMode();
    BeginDrawing();
    ClearBackground(BLACK);

    DrawTexturePro(
        wallpaper,
        { 0,0,(float)wallpaper.width,(float)wallpaper.height },
        { 0,0,(float)GetScreenWidth(),(float)GetScreenHeight() },
        { 0,0 }, 0, WHITE
    );

    int x = (GetScreenWidth() - 1600) / 2;
    int y = (GetScreenHeight() - 900) / 2;

    DrawTextureRec(gameTexture.texture, { 0,0,1600,-900 }, { (float)x,(float)y }, WHITE);

    EndDrawing();
}

void Game::Run()
{
    Init();
    while (!WindowShouldClose())
    {
        Update();
        Draw();
    }
}

void Game::DrawSidePanel()
{
    const int PanelX = 30;
    const float centerX = 1190.0f + PanelX;

    Color panel = { 32,36,46,255 };
    Color card = { 45,50,63,255 };
    Color active = { 37,99,235,255 };
    Color button = { 60,66,80,255 };
    Color hover = { 37,99,235,255 };

    Vector2 m = GetVirtualMouse();

    DrawRectangleRounded({ 840 + PanelX,20,700,860 }, 0.03f, 8, panel);
    DrawCenteredText(titleFont, "ECLIPSE CHESS", centerX, 35, 40, 2, WHITE);

    DrawLine(865 + PanelX, 90, 1515 + PanelX, 90, GRAY);

    struct PlayerCard { float y; COLOR who; const char* label; const string* name; };
    PlayerCard players_[2] = {
        { 120, CWHITE, "WHITE", &whitename },
        { 230, CBLACK, "BLACK", &blackname }
    };
    for (auto& pc : players_)
    {
        DrawRectangleRounded({ 865 + PanelX,pc.y,650,90 }, 0.2f, 8, Turn == pc.who ? active : card);
        DrawTextEx(uiFont, pc.label, { 890 + PanelX,pc.y + 15 }, 20, 1, LIGHTGRAY);
        DrawTextEx(uiFont, pc.name->c_str(), { 890 + PanelX,pc.y + 45 }, 28, 1, WHITE);
    }

    if (cachedCheck)
        DrawCenteredText(uiFont, "CHECK!", centerX, 325, 30, 1, RED);

    struct SideButton { float y; const char* label; };
    SideButton buttons[4] = { {510,"SAVE"}, {585,"UNDO"}, {660,"REDO"}, {735,"MENU"} };
    for (auto& b : buttons)
    {
        Rectangle rect = { 920.0f + PanelX, b.y, 540, 55 };
        DrawRectangleRounded(rect, 0.2f, 8, HoverColor(m, rect, button, hover));
        DrawCenteredText(uiFont, b.label, centerX, b.y + 13, 24, 1, WHITE);
    }

    DrawLine(865 + PanelX, 820, 1515 + PanelX, 820, GRAY);
    DrawCenteredText(uiFont, "Beyond Checkmate.", centerX, 840, 18, 1, LIGHTGRAY);

    if (!toastMessage.empty())
        DrawCenteredText(uiFont, toastMessage.c_str(), centerX, 460, 26, 1, toastColor);
}

Color Game::GetLightSquareColor()
{
    int idx = (selectedTheme >= 0) ? selectedTheme : 0;
    return themes[idx].light;
}

Color Game::GetDarkSquareColor()
{
    int idx = (selectedTheme >= 0) ? selectedTheme : 0;
    return themes[idx].dark;
}

void Game::DrawBoard()
{
    const int BoardX = 40;
    const int BoardY = 40;
    Color lightSquare = GetLightSquareColor();
    Color darkSquare = GetDarkSquareColor();
    Color selectedClr = { 255,215,0,180 };
    Color moveClr = { 50,205,50,180 };
    Color border = { 45,45,45,255 };

    DrawRectangleRounded(
        { (float)(BoardX - 2), (float)(BoardY + 8), (float)(CellSize * 8 + 16), (float)(CellSize * 8 + 16) },
        0.02f, 8, Fade(BLACK, 0.35f));
    DrawRectangleRounded(
        { (float)(BoardX - 8), (float)(BoardY - 8), (float)(CellSize * 8 + 16), (float)(CellSize * 8 + 16) },
        0.02f, 8, border);

    for (int r = 0; r < 8; r++)
    {
        for (int c = 0; c < 8; c++)
        {
            Rectangle square = { (float)(BoardX + c * CellSize), (float)(BoardY + r * CellSize), (float)CellSize, (float)CellSize };
            Color clr = ((r + c) % 2 == 0) ? lightSquare : darkSquare;
            DrawRectangleRec(square, clr);

            if (Hpos[r][c])
            {
                if (Cpos[r][c])
                {
                    int cx = BoardX + c * CellSize + CellSize / 2, cy = BoardY + r * CellSize + CellSize / 2;
                    DrawRing({ (float)cx,(float)cy }, 38, 44, 0, 360, 32, Fade(RED, 0.35f));
                    DrawRing({ (float)cx,(float)cy }, 30, 38, 0, 360, 32, RED);
                }
                else
                {
                    DrawCircle(BoardX + c * CellSize + CellSize / 2, BoardY + r * CellSize + CellSize / 2, 10, moveClr);
                }
            }

            if (pieceselected and selected.ri == r and selected.ci == c)
                DrawRectangleLinesEx(square, 4, selectedClr);
        }
    }

    for (int i = 0; i < 8; i++)
    {
        char s[2] = { char('A' + i), '\0' };
        DrawTextEx(uiFont, s, Vector2{ (float)(BoardX + i * CellSize + 44), (float)(BoardY + 8 * CellSize + 8) }, 20, 1, WHITE);
    }
    for (int i = 0; i < 8; i++)
    {
        char s[2] = { char('8' - i), '\0' };
        DrawTextEx(uiFont, s, Vector2{ 12.0f, (float)(BoardY + i * CellSize + 40) }, 20, 1, WHITE);
    }
}

void Game::DrawLastMove()
{
    position f = board.GetLastFrom(), t = board.GetLastTo();
    if (f.ri == -1 or t.ri == -1)
        return;

    const int PanelX = 30;
    Rectangle box = { 950 + PanelX, 355, 480, 80 };
    DrawRectangleRounded(box, 0.15f, 8, { 52,58,72,255 });
    DrawCenteredText(uiFont, "LAST MOVE", box.x + box.width / 2, box.y + 12, 16, 1, { 180,190,205,255 });

    string move;
    piece* moved = board.PieceAt(t);
    char pt = moved ? toupper(moved->getype()) : 0;

    if (pt == 'K' and abs(f.ci - t.ci) == 2)
    {
        move = (t.ci > f.ci) ? "O-O" : "O-O-O";
    }
    else
    {
        string destSq = string(1, 'a' + t.ci) + char('1' + (7 - t.ri));

        if (lastMoveWasCapture)
            move = (pt == 'P') ? (string(1, 'a' + f.ci) + "x" + destSq) : (string(1, pt) + "x" + destSq);
        else
            move = (pt == 'P') ? destSq : (string(1, pt) + destSq);

        if (pt == 'P' and (t.ri == 0 or t.ri == 7))
            move += "=Q";
    }

    if (cachedCheckmate)
        move += "#";
    else if (cachedCheck)
        move += "+";

    DrawCenteredText(uiFont, move.c_str(), box.x + box.width / 2, box.y + 36, 28, 1, WHITE);
}

void Game::Highlight(position s)
{
    for (int r = 0; r < 8; r++)
    {
        for (int c = 0; c < 8; c++)
        {
            Hpos[r][c] = false;
            position d{ r, c };
            if (board.islegalmove(s, d))
            {
                Hpos[r][c] = true;
                Cpos[r][c] = board.PieceAt(d) != nullptr;
            }
        }
    }
}

void Game::UnHighlight()
{
    for (int r = 0; r < 8; r++)
        for (int c = 0; c < 8; c++)
        {
            Hpos[r][c] = false;
            Cpos[r][c] = false;
        }
}

void Game::DrawPieces()
{

    for (int r = 0; r < 8; r++)
    {
        for (int c = 0; c < 8; c++)
        {
            piece* p = board.PieceAt({ r, c });
            if (p == nullptr)
                continue;

            Texture2D texture;
            switch (p->getype())
            {
            case 'K': texture = w_king;   break;
            case 'Q': texture = w_queen;  break;
            case 'R': texture = w_rook;   break;
            case 'B': texture = w_bishop; break;
            case 'N': texture = w_knight; break;
            case 'P': texture = w_pawn;   break;

            case 'k': texture = b_king;   break;
            case 'q': texture = b_queen;  break;
            case 'r': texture = b_rook;   break;
            case 'b': texture = b_bishop; break;
            case 'n': texture = b_knight; break;
            case 'p': texture = b_pawn;   break;
            default:
                continue;
            }
            Rectangle src = { 0,0,(float)texture.width,(float)texture.height };
            Rectangle dest = { (float)(40 + c * CellSize + 5),(float)(40 + r * CellSize + 5),(float)(CellSize - 10),(float)(CellSize - 10) };
            DrawTexturePro(texture, src, dest, { 0,0 }, 0, WHITE);
        }
    }
}

void Game::DrawMenu()
{
    Color button = { 24,28,36,245 };
    Color hover = { 34,98,210,255 };
    Color border = { 120,185,255,255 };
    Color text = RAYWHITE;
    Color subtext = { 195,200,210,255 };

    Vector2 m = GetVirtualMouse();

    struct MenuItem { Rectangle rect; const char* title; const char* subtitle; };

    MenuItem items[3] =
    {
        { {455,250,690,88}, "NEW MISSION", "Begin a New Journey" },
        { {455,365,690,88}, "RESUME MISSION", "Continue Your Adventure" },
        { {455,480,690,88}, "EXIT", "Return to Reality" }
    };

    DrawCenteredText(titleFont, "ECLIPSE CHESS", 800, 45, 76, 2, WHITE);
    DrawCenteredText(uiFont, "Master the Board. Conquer the Cosmos.", 800, 145, 25, 1, subtext);
    DrawLineEx({ 560,192 }, { 1040,192 }, 3, border);
    for (auto& item : items)
    {
        bool hover_ = CheckCollisionPointRec(m, item.rect);
        DrawRectangleRounded(item.rect, 0.15f, 12, hover_ ? hover : button);
        DrawRectangleLinesEx({ item.rect.x + 3,item.rect.y + 3,item.rect.width - 6,item.rect.height - 6 }, 2, border);
        DrawTextEx(uiFont, item.title, { item.rect.x + 50, item.rect.y + 16 }, 36, 1, text);
        DrawTextEx(uiFont, item.subtitle, { item.rect.x + 52, item.rect.y + 55 }, 20, 1, subtext);
        if (hover_) DrawTextEx(uiFont, ">", { item.rect.x + 625, item.rect.y + 26 }, 42, 1, border);
    }

}

void Game::Menu()
{
    Vector2 mouse = GetVirtualMouse();

    if (!IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        return;

    if (CheckCollisionPointRec(mouse, { 470,245,660,80 }))
    {
        whitename = "";
        blackname = "";
        isDraw = false;
        drawReason = "";
        enteringwhite = true;
        enteringblack = false;

        pieceselected = false;
        selected = { -1,-1 };
        UnHighlight();

        board = Board();
        Turn = CWHITE;
        cachedCheck = false;
        cachedCheckmate = false;
        selectedTheme = -1;
        hoveredTheme = -1;

        state = PLAYER_SETUP;
    }
    else if (CheckCollisionPointRec(mouse, { 470,355,660,80 }))
    {
        board.loadfile(players, board.getturn());
        Turn = board.getturn();
        whitename = players[0].getname();
        blackname = players[1].getname();
        cachedCheck = board.check(Turn);
        cachedCheckmate = board.checkmate(Turn);
        state = PLAYING;
    }
    else if (CheckCollisionPointRec(mouse, { 470,465,660,80 }))
    {
        CloseWindow();
        exit(0);
    }
}

void Game::SetupPlayers()
{
    const int MAX_NAME_LENGTH = 45;

    int key = GetCharPressed();
    while (key > 0)
    {
        if (key >= 32 and key <= 126)
        {
            if (enteringwhite and whitename.length() < MAX_NAME_LENGTH)
                whitename += (char)key;
            else if (enteringblack and blackname.length() < MAX_NAME_LENGTH)
                blackname += (char)key;
        }

        key = GetCharPressed();
    }

    if (IsKeyPressed(KEY_BACKSPACE))
    {
        if (enteringwhite and !whitename.empty()) whitename.pop_back();
        else if (enteringblack and !blackname.empty()) blackname.pop_back();
    }

    if (IsKeyPressed(KEY_ENTER))
    {
        if (enteringwhite)
        {
            enteringwhite = false;
            enteringblack = true;
        }
        else if (enteringblack)
        {
            if (whitename.empty()) whitename = "Commander 1";
            if (blackname.empty()) blackname = "Commander 2";

            players[0].init(whitename, CWHITE);
            players[1].init(blackname, CBLACK);
            board.initializeboard();
            state = THEME_SELECT;
        }
    }

    Vector2 mouse = GetVirtualMouse();
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) and
        mouse.x >= 610 and mouse.x <= 990 and mouse.y >= 485 and mouse.y <= 550)
    {
        players[0].init(whitename, CWHITE);
        players[1].init(blackname, CBLACK);
        board.initializeboard();
        state = THEME_SELECT;
    }
}

void Game::DrawThemeSelect()
{
    DrawCenteredText(titleFont, "SELECT YOUR THEME", 800, 55, 54, 2, WHITE);
    DrawCenteredText(uiFont, "Choose a board style for Eclipse Chess", 800, 128, 24, 1, LIGHTGRAY);
    DrawLineEx({ 560,172 }, { 1040,172 }, 3, SKYBLUE);
    DrawCircle(800, 173, 4, SKYBLUE);

    const float cardW = 280.0f, cardH = 540.0f, gap = 20.0f;
    const float totalW = cardW * THEME_COUNT + gap * (THEME_COUNT - 1);
    const float startX = (1600.0f - totalW) / 2.0f;
    const float startY = 210.0f;

    Vector2 mouse = GetVirtualMouse();
    hoveredTheme = -1;

    for (int i = 0; i < THEME_COUNT; i++)
    {
        Rectangle card = { startX + i * (cardW + gap), startY, cardW, cardH };
        themeCards[i] = card;

        bool hover = CheckCollisionPointRec(mouse, card);
        bool isSelected = (selectedTheme == i);
        if (hover) hoveredTheme = i;

        Color bg = isSelected ? Color{ 37,99,235,255 } : (hover ? Color{ 48,60,90,255 } : Color{ 32,36,46,255 });
        Color borderClr = (hover or isSelected) ? GOLD : GRAY;

        DrawRectangleRounded(card, 0.06f, 8, bg);
        DrawRectangleRoundedLines(card, 0.06f, 8, borderClr);

        DrawCenteredText(uiFont, themes[i].medal, card.x + card.width / 2, card.y + 16, 20, 1, themes[i].medalColor);

        const float boardSize = 200.0f;
        const float cell = boardSize / 4.0f;
        const float bx = card.x + (cardW - boardSize) / 2.0f;
        const float by = card.y + 58.0f;

        for (int r = 0; r < 4; r++)
        {
            for (int c = 0; c < 4; c++)
            {
                Color sq = ((r + c) % 2 == 0) ? themes[i].light : themes[i].dark;
                DrawRectangle((int)(bx + c * cell), (int)(by + r * cell), (int)cell, (int)cell, sq);
            }
        }
        DrawRectangleLines((int)bx, (int)by, (int)boardSize, (int)boardSize, Fade(BLACK, 0.4f));

        DrawCenteredText(uiFont, themes[i].name, card.x + card.width / 2, by + boardSize + 28, 24, 1, WHITE);

        if (isSelected)
            DrawCenteredText(uiFont, "SELECTED", card.x + card.width / 2, card.y + cardH - 40, 18, 1, GOLD);
    }

    DrawCenteredText(uiFont, "Click a theme to begin your ", 800, startY + cardH + 25, 20, 1, LIGHTGRAY);
}

void Game::SelectTheme()
{
    if (!IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        return;

    Vector2 mouse = GetVirtualMouse();

    for (int i = 0; i < THEME_COUNT; i++)
    {
        if (CheckCollisionPointRec(mouse, themeCards[i]))
        {
            selectedTheme = i;
            state = PLAYING;
            return;
        }
    }
}

void Game::HandleMouse()
{
    if (!IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        return;

    Vector2 mouse = GetVirtualMouse();
    const int PanelX = 30;

    if (mouse.x >= 920 + PanelX and mouse.x <= 1460 + PanelX and mouse.y >= 510 and mouse.y <= 565)
    {
        board.savefile(players, Turn);
        ShowToast("MISSION SAVED", GREEN);
        return;
    }
    if (mouse.x >= 920 + PanelX and mouse.x <= 1460 + PanelX and
        mouse.y >= 585 and mouse.y <= 640)
    {
        int before = CountPieces(board);
        board.Undo();
        int after = CountPieces(board);

        PlaySound((before != after) ? captureSound : moveSound);
        ShowToast("MOVE UNDONE", SKYBLUE);

        Turn = board.getturn();
        cachedCheck = board.check(Turn);
        cachedCheckmate = board.checkmate(Turn);

        pieceselected = false;
        promotionPending = false;
        UnHighlight();

        return;
    }
    if (mouse.x >= 920 + PanelX and mouse.x <= 1460 + PanelX and
        mouse.y >= 660 and mouse.y <= 715)
    {
        int before = CountPieces(board);
        board.Redo();
        int after = CountPieces(board);

        PlaySound((before != after) ? captureSound : moveSound);
        ShowToast("MOVE REDONE", GOLD);

        Turn = board.getturn();
        cachedCheck = board.check(Turn);
        cachedCheckmate = board.checkmate(Turn);

        pieceselected = false;
        promotionPending = false;
        UnHighlight();

        return;
    }
    if (mouse.x >= 920 + PanelX and mouse.x <= 1460 + PanelX and mouse.y >= 735 and mouse.y <= 790)
    {
        pieceselected = false;
        UnHighlight();
        state = MAIN_MENU;
        return;
    }

    position p{ int((mouse.y - 40) / CellSize), int((mouse.x - 40) / CellSize) };
    if (p.ri < 0 or p.ri > 7 or p.ci < 0 or p.ci > 7)
        return;

    if (!pieceselected)
    {
        if (board.isvalidsource(Turn, p))
        {
            selected = p;
            pieceselected = true;
            Highlight(selected);
        }
        return;
    }

    if (board.islegalmove(selected, p))
    {
        bool enpassant = toupper(board.PieceAt(selected)->getype()) == 'P' and board.PieceAt(p) == nullptr and
            abs(selected.ci - p.ci) == 1 and board.enpassantavailable and p.ri == board.enpassantsquare.ri and
            p.ci == board.enpassantsquare.ci;
        bool capture = (board.PieceAt(p) != nullptr) or enpassant;
        lastMoveWasCapture = capture;
        PlaySound(capture ? captureSound : moveSound);

        if (enpassant)
        {
            board.doenpassant(selected, p);
        }
        else if (toupper(board.PieceAt(selected)->getype()) == 'K' and abs(selected.ci - p.ci) == 2)
        {
            board.docastle(selected, p);
        }
        else
        {
            board.upgradeboard(selected, p);
        }
        if (board.pawnpromotion(p))
        {
            promotionPending = true;
            promotionPos = p;
            promotionColor = Turn;
            return;
        }
        Turn = (Turn == CWHITE) ? CBLACK : CWHITE;
        board.getturn() = Turn;
        board.saveState();
        board.redoHistory.clear();
        cachedCheck = board.check(Turn);
        cachedCheckmate = board.checkmate(Turn);

        if (cachedCheckmate)
        {
            isDraw = false;
            state = GAME_OVER;
        }
        else if (board.threefoldRepetition())
        {
            isDraw = true;
            drawReason = "Mission Stalemate: Threefold Repetition";
            state = GAME_OVER;
        }
        else if (board.stalemate(Turn))
        {
            isDraw = true;
            drawReason = "STALEMATE";
            state = GAME_OVER;
        }
    }

    pieceselected = false;
    UnHighlight();
}

void Game::DrawPlayerSetup()
{
    DrawCenteredText(titleFont, "ENTER COMMANDER NAMES", 800, 70, 48, 2, WHITE);
    DrawRectangle(600, 150, 400, 2, SKYBLUE);
    DrawCircle(800, 151, 4, SKYBLUE);

    Vector2 mouse = GetVirtualMouse();
    DrawCommanderBox(uiFont, mouse, { 450,230,700,60 }, "WHITE COMMANDER", 195, whitename, enteringwhite);
    DrawCommanderBox(uiFont, mouse, { 450,370,700,60 }, "BLACK COMMANDER", 335, blackname, enteringblack);

    Rectangle launchBtn = { 570,500,460,65 };
    bool hover = CheckCollisionPointRec(mouse, launchBtn);
    DrawRectangleRounded(launchBtn, 0.25f, 8, hover ? Color{ 37,99,235,255 } : Color{ 24,28,36,245 });
    DrawRectangleRoundedLines(launchBtn, 0.25f, 8, { 120,185,255,255 });
    DrawCenteredText(uiFont, "LAUNCH MISSION", launchBtn.x + launchBtn.width / 2,
        launchBtn.y + (launchBtn.height - MeasureTextEx(uiFont, "LAUNCH MISSION", 30, 1).y) / 2, 30, 1, WHITE);

    DrawCenteredText(uiFont, "Confirm each commander with ENTER", 800, 590, 18, 1, LIGHTGRAY);
}

void Game::DrawGameOver()
{
    Color panel = { 32,36,46,240 };
    Color button = { 60,66,80,255 };

    DrawRectangleRounded({ 450,180,700,350 }, 0.03f, 8, panel);

    const char* title = isDraw ? "MISSION STALEMATE" : "MISSION COMPLETE";
    const char* line1 = isDraw ? drawReason.c_str()
        : ((Turn == CWHITE) ? "BLACK PLAYER IS VICTORIOUS" : "WHITE PLAYER IS VICTORIOUS");
    const char* line2 = isDraw ? "No winner this time." : "The battle has ended.";

    DrawCenteredText(titleFont, title, 800, 215, 52, 2, SKYBLUE);
    DrawRectangle(600, 290, 400, 2, SKYBLUE);
    DrawCircle(800, 291, 5, SKYBLUE);
    DrawCenteredText(uiFont, line1, 800, 320, 34, 1, WHITE);
    DrawCenteredText(uiFont, line2, 800, 370, 22, 1, LIGHTGRAY);

    DrawRectangleRounded({ 570,430,460,65 }, 0.2f, 8, button);
    DrawCenteredText(uiFont, "PRESS ENTER", 800, 430 + (65 - MeasureTextEx(uiFont, "PRESS ENTER", 30, 1).y) / 2, 30, 1, WHITE);
}