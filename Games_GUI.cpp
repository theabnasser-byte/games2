#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <array>
#include <cstdlib>
#include <memory>
#include <string>

// Unchanged framework and all 11 game headers
#include "BoardGame_Framework.h"
#include "SUS_Game.h"
#include "FourInARow_Game.h"
#include "FiveByFive_Game.h"
#include "WordXO_Game.h"
#include "Misere_Tic_Tac_Toe.h"
#include "Diamond_Tic_Tac_Toe.h"
#include "FourByFour_TicTacToe.h"
#include "Pyramid_TicTacToe.h"
#include "InfinityGame.h"
#include "Memory_Game.h"
#include "Numerical_TicTacToe.h"

// UI Handles & Game State
HWND g_cells[6][7] = {};
HWND g_statusText = nullptr;
HWND g_letterLabel = nullptr;
HWND g_letterEdit = nullptr;
HFONT g_font = nullptr;

std::unique_ptr<bgf::GameEngine<char>> g_game;
std::unique_ptr<bgf::GameEngine<int>> g_numGame; // Engine for Numerical Tic-Tac-Toe (<int>)

int g_currentGame = 1;
bool g_vsAI = true;
int g_rows = 3;
int g_cols = 3;

// Used only for 4x4 Sliding XO (Game 7)
int g_selR = -1;
int g_selC = -1;

const char* GetGameTitle(int id) {
    switch (id) {
    case 1: return "SUS (3x3)";
    case 2: return "Four-in-a-Row (6x7)";
    case 3: return "5x5 Tic-Tac-Toe";
    case 4: return "Word Tic-Tac-Toe";
    case 5: return "Misere Tic-Tac-Toe";
    case 6: return "Diamond Tic-Tac-Toe";
    case 7: return "4x4 Sliding XO";
    case 8: return "Pyramid Tic-Tac-Toe";
    case 9: return "Infinity Tic-Tac-Toe";
    case 10: return "Memory Tic-Tac-Toe";
    case 11: return "Numerical Tic-Tac-Toe";
    default: return "Board Game";
    }
}

// Refresh all visible board buttons and the status label
void UpdateScreen(HWND hwnd) {
    // Special refresh for Numerical Tic-Tac-Toe (#11) because it uses <int>
    if (g_currentGame == 11) {
        const auto board = g_numGame->get_board().get_display_matrix();
        bool isOver = (g_numGame->get_status() != bgf::GameStatus::IN_PROGRESS);

        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 3; ++c) {
                if (!g_cells[r][c]) continue;
                char ch = (board[r][c] == 0) ? ' ' : char('0' + board[r][c]);
                char label[2] = { ch, '\0' };
                SetWindowTextA(g_cells[r][c], label);
                EnableWindow(g_cells[r][c], !isOver);
            }
        }

        if (isOver) {
            std::string msg = g_numGame->get_status_message();
            SetWindowTextA(g_statusText, msg.c_str());
            MessageBoxA(hwnd, msg.c_str(), "Game Over", MB_OK);
        }
        else {
            int kind = g_numGame->get_current_player().get_symbol();
            SetWindowTextA(g_letterLabel, (kind == 1) ? "Odd (1,3,5,7,9):" : "Even (2,4,6,8):");

            std::string mode = g_vsAI ? "[vs Bot] " : "[2 Players] ";
            std::string turn = mode + std::string(GetGameTitle(11)) +
                "  |  Turn: " + g_numGame->get_current_player().get_name();
            SetWindowTextA(g_statusText, turn.c_str());
        }
        return;
    }

    // Standard refresh for all <char> games (1..10)
    const auto board = g_game->get_board().get_display_matrix();
    bool isOver = (g_game->get_status() != bgf::GameStatus::IN_PROGRESS);

    for (int r = 0; r < g_rows; ++r) {
        for (int c = 0; c < g_cols; ++c) {
            if (!g_cells[r][c]) continue;
            char label[2] = { board[r][c], '\0' };
            SetWindowTextA(g_cells[r][c], label);
            EnableWindow(g_cells[r][c], !isOver);
        }
    }

    if (isOver) {
        std::string msg = g_game->get_status_message();
        SetWindowTextA(g_statusText, msg.c_str());
        MessageBoxA(hwnd, msg.c_str(), "Game Over", MB_OK);
    }
    else {
        std::string mode = g_vsAI ? "[vs AI/Bot] " : "[2 Players] ";
        std::string turn = mode + std::string(GetGameTitle(g_currentGame)) +
            "  |  Turn: " + g_game->get_current_player().get_name();
        SetWindowTextA(g_statusText, turn.c_str());
    }
}

// Destroy old board buttons and build a fresh grid for the selected game
void BuildGrid(HWND hwnd) {
    for (int r = 0; r < 6; ++r) {
        for (int c = 0; c < 7; ++c) {
            if (g_cells[r][c]) {
                DestroyWindow(g_cells[r][c]);
                g_cells[r][c] = nullptr;
            }
        }
    }

    int areaX = 235, areaY = 115, areaW = 490, areaH = 400;
    int gap = 5;
    int cellW = (areaW - (g_cols - 1) * gap) / g_cols;
    int cellH = (areaH - (g_rows - 1) * gap) / g_rows;
    int cellSize = (cellW < cellH) ? cellW : cellH;
    if (cellSize > 110) cellSize = 110;

    int totalW = g_cols * cellSize + (g_cols - 1) * gap;
    int totalH = g_rows * cellSize + (g_rows - 1) * gap;
    int startX = areaX + (areaW - totalW) / 2;
    int startY = areaY + (areaH - totalH) / 2;

    for (int r = 0; r < g_rows; ++r) {
        for (int c = 0; c < g_cols; ++c) {
            // Hide non-playable cells for Diamond (#6) and Pyramid (#8)
            if (g_currentGame == 6 && (std::abs(r - 2) + std::abs(c - 2) > 2)) continue;
            if (g_currentGame == 8 && (std::abs(c - 2) > r)) continue;

            int id = 100 + (r * g_cols + c);
            g_cells[r][c] = CreateWindowA("BUTTON", " ", WS_VISIBLE | WS_CHILD,
                startX + c * (cellSize + gap), startY + r * (cellSize + gap),
                cellSize, cellSize, hwnd, (HMENU)(INT_PTR)id, nullptr, nullptr);
            SendMessageA(g_cells[r][c], WM_SETFONT, (WPARAM)g_font, TRUE);
        }
    }
}

// Start or restart the currently selected game
void StartGame(HWND hwnd) {
    g_selR = -1;
    g_selC = -1;

    // Special setup for Numerical Tic-Tac-Toe (#11)
    if (g_currentGame == 11) {
        g_rows = 3;
        g_cols = 3;
        auto board = std::make_shared<NumericalBoard>();
        auto p1 = std::make_shared<bgf::Player<int>>("Player 1 (Odd)", 1, bgf::PlayerType::HUMAN);

        std::shared_ptr<bgf::Player<int>> p2;
        if (g_vsAI)
            p2 = std::make_shared<bgf::RandomPlayer<int>>("Computer (Even)", 2);
        else
            p2 = std::make_shared<bgf::Player<int>>("Player 2 (Even)", 2, bgf::PlayerType::HUMAN);

        g_game.reset();
        g_numGame = std::make_unique<bgf::GameEngine<int>>(
            board, std::array<std::shared_ptr<bgf::Player<int>>, 2>{ p1, p2 }, nullptr);

        SetWindowTextA(g_letterLabel, "Odd (1,3,5,7,9):");
        SetWindowTextA(g_letterEdit, "");
        ShowWindow(g_letterLabel, SW_SHOW);
        ShowWindow(g_letterEdit, SW_SHOW);

        BuildGrid(hwnd);
        UpdateScreen(hwnd);
        return;
    }

    // Standard setup for <char> games (1..10)
    g_numGame.reset();
    std::shared_ptr<bgf::Board<char>> board;
    char s1 = 'X', s2 = 'O';
    std::string n1 = "Player X", n2 = "Player O";

    switch (g_currentGame) {
    case 1: // SUS
        board = std::make_shared<SUSBoard>();
        g_rows = 3; g_cols = 3; s1 = 'S'; s2 = 'U'; n1 = "Player S"; n2 = "Player U";
        break;
    case 2: // Four-in-a-Row
        board = std::make_shared<FourInARowBoard>();
        g_rows = 6; g_cols = 7;
        break;
    case 3: // 5x5 XO
        board = std::make_shared<FiveByFiveBoard>();
        g_rows = 5; g_cols = 5;
        break;
    case 4: // Word XO
        board = std::make_shared<WordXOBoard>("dic.txt");
        g_rows = 3; g_cols = 3; s1 = '1'; s2 = '2'; n1 = "Player 1"; n2 = "Player 2";
        break;
    case 5: // Misere XO
        board = std::make_shared<MisereBoard>();
        g_rows = 3; g_cols = 3;
        break;
    case 6: // Diamond XO
        board = std::make_shared<DiamondBoard>();
        g_rows = 5; g_cols = 5;
        break;
    case 7: // 4x4 Sliding XO
        board = std::make_shared<FourByFourBoard>();
        g_rows = 4; g_cols = 4;
        break;
    case 8: // Pyramid XO
        board = std::make_shared<PyramidTicTacToeBoard>();
        g_rows = 3; g_cols = 5;
        break;
    case 9: // Infinity XO
        board = std::make_shared<InfinityBoard>();
        g_rows = 3; g_cols = 3;
        break;
    case 10: // Memory XO
        board = std::make_shared<MemoryBoard>();
        g_rows = 3; g_cols = 3;
        break;
    }

    auto p1 = std::make_shared<bgf::Player<char>>(n1, s1, bgf::PlayerType::HUMAN);
    std::shared_ptr<bgf::Player<char>> p2;

    if (g_vsAI) {
        if (g_currentGame == 1)
            p2 = std::make_shared<SUSAIPlayer>("Smart AI (U)", 'U');
        else if (g_currentGame == 2)
            p2 = std::make_shared<FourInARowAIPlayer>("Smart AI (O)", 'O');
        else
            p2 = std::make_shared<bgf::RandomPlayer<char>>("Computer", s2);
    }
    else {
        p2 = std::make_shared<bgf::Player<char>>(n2, s2, bgf::PlayerType::HUMAN);
    }

    if (g_currentGame == 4) {
        SetWindowTextA(g_letterLabel, "Letter (A-Z):");
        SetWindowTextA(g_letterEdit, "A");
        ShowWindow(g_letterLabel, SW_SHOW);
        ShowWindow(g_letterEdit, SW_SHOW);
    }
    else {
        ShowWindow(g_letterLabel, SW_HIDE);
        ShowWindow(g_letterEdit, SW_HIDE);
    }

    // Pass nullptr for UI because Windows handles the screen
    g_game = std::make_unique<bgf::GameEngine<char>>(
        board, std::array<std::shared_ptr<bgf::Player<char>>, 2>{ p1, p2 }, nullptr);

    BuildGrid(hwnd);
    UpdateScreen(hwnd);
}

// Handles all window events (creation, clicks, closing)
LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_CREATE) {
        g_font = CreateFontA(34, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");

        // Left Menu Title
        CreateWindowA("STATIC", "FCAI Games Menu", WS_VISIBLE | WS_CHILD | SS_CENTER,
            15, 12, 195, 24, hwnd, nullptr, nullptr, nullptr);

        // 11 Game Buttons (IDs 1 to 11)
        const char* labels[11] = {
            "1. SUS (3x3)",
            "2. Four-in-a-Row (6x7)",
            "3. 5x5 Tic-Tac-Toe",
            "4. Word Tic-Tac-Toe",
            "5. Misere XO",
            "6. Diamond (5x5)",
            "7. 4x4 Sliding XO",
            "8. Pyramid XO",
            "9. Infinity XO",
            "10. Memory XO",
            "11. Numerical XO"
        };
        for (int i = 0; i < 11; ++i) {
            CreateWindowA("BUTTON", labels[i], WS_VISIBLE | WS_CHILD,
                15, 42 + i * 41, 195, 34, hwnd, (HMENU)(INT_PTR)(i + 1), nullptr, nullptr);
        }

        // Top Mode Controls (IDs 50, 51, 52)
        CreateWindowA("BUTTON", "Mode: vs AI / Bot", WS_VISIBLE | WS_CHILD,
            235, 15, 155, 32, hwnd, (HMENU)50, nullptr, nullptr);
        CreateWindowA("BUTTON", "Mode: 2 Players", WS_VISIBLE | WS_CHILD,
            400, 15, 155, 32, hwnd, (HMENU)51, nullptr, nullptr);
        CreateWindowA("BUTTON", "Restart", WS_VISIBLE | WS_CHILD,
            565, 15, 110, 32, hwnd, (HMENU)52, nullptr, nullptr);

        // Status label
        g_statusText = CreateWindowA("STATIC", "", WS_VISIBLE | WS_CHILD | SS_CENTER,
            235, 55, 490, 24, hwnd, nullptr, nullptr, nullptr);

        // Input box for Word XO (#4) and Numerical XO (#11)
        g_letterLabel = CreateWindowA("STATIC", "Letter (A-Z):", WS_CHILD | SS_RIGHT,
            335, 84, 125, 22, hwnd, nullptr, nullptr, nullptr);
        g_letterEdit = CreateWindowA("EDIT", "A", WS_CHILD | WS_BORDER | ES_CENTER | ES_UPPERCASE,
            468, 81, 45, 25, hwnd, (HMENU)60, nullptr, nullptr);

        StartGame(hwnd);
        return 0;
    }

    if (msg == WM_COMMAND) {
        int id = LOWORD(wParam);

        // Clicked a game from the left menu (1..11)
        if (id >= 1 && id <= 11) {
            g_currentGame = id;
            StartGame(hwnd);
            return 0;
        }

        // Clicked mode / restart buttons
        if (id == 50) { g_vsAI = true; StartGame(hwnd); return 0; }
        if (id == 51) { g_vsAI = false; StartGame(hwnd); return 0; }
        if (id == 52) { StartGame(hwnd); return 0; }

        // Clicked a board cell
        if (id >= 100 && id < 100 + g_rows * g_cols) {
            int row = (id - 100) / g_cols;
            int col = (id - 100) % g_cols;

            // Special handling for Numerical Tic-Tac-Toe (#11)
            if (g_currentGame == 11) {
                char buf[4] = {};
                GetWindowTextA(g_letterEdit, buf, 4);
                int num = buf[0] - '0';
                int kind = g_numGame->get_current_player().get_symbol(); // 1 = Odd, 2 = Even

                if (buf[1] != '\0' || num < 1 || num > 9 || (num % 2 != kind % 2)) {
                    MessageBoxA(hwnd,
                        (kind == 1) ? "Enter an unused ODD number (1, 3, 5, 7, 9)!"
                                    : "Enter an unused EVEN number (2, 4, 6, 8)!",
                        "Numerical Tic-Tac-Toe", MB_OK);
                    return 0;
                }

                if (g_numGame->submit_move(bgf::Move<int>(row, col, num))) {
                    SetWindowTextA(g_letterEdit, "");
                    if (g_numGame->get_status() == bgf::GameStatus::IN_PROGRESS)
                        g_numGame->step_ai();
                    UpdateScreen(hwnd);
                }
                else {
                    MessageBoxA(hwnd, "Invalid move! Cell is occupied or number was already used.",
                        "Numerical Tic-Tac-Toe", MB_OK);
                }
                return 0;
            }

            char sym = g_game->get_current_player().get_symbol();

            // Special handling for 4x4 Sliding XO (#7): 2-click move
            if (g_currentGame == 7) {
                const auto board = g_game->get_board().get_display_matrix();
                if (board[row][col] == sym) {
                    g_selR = row;
                    g_selC = col;
                    std::string hint = "Selected (" + std::to_string(row) + "," +
                        std::to_string(col) + ") -> click an empty neighbor cell";
                    SetWindowTextA(g_statusText, hint.c_str());
                    return 0;
                }
                if (g_selR == -1) {
                    SetWindowTextA(g_statusText, "Click one of YOUR pieces first, then an empty neighbor!");
                    return 0;
                }
                if (g_game->submit_move(bgf::Move<char>(row, col, sym, g_selR, g_selC))) {
                    g_selR = -1;
                    g_selC = -1;
                    if (g_game->get_status() == bgf::GameStatus::IN_PROGRESS)
                        g_game->step_ai();
                    UpdateScreen(hwnd);
                }
                return 0;
            }

            // Special handling for Word XO (#4): read letter from text box
            if (g_currentGame == 4) {
                char buf[4] = {};
                GetWindowTextA(g_letterEdit, buf, 4);
                char ch = buf[0];
                if (!((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z'))) {
                    MessageBoxA(hwnd, "Type a letter (A-Z) in the box first!", "Word XO", MB_OK);
                    return 0;
                }
                sym = ch;
            }

            // Standard move for all other games
            if (g_game->submit_move(bgf::Move<char>(row, col, sym))) {
                if (g_game->get_status() == bgf::GameStatus::IN_PROGRESS)
                    g_game->step_ai();
                UpdateScreen(hwnd);
            }
        }
        return 0;
    }

    if (msg == WM_DESTROY) {
        DeleteObject(g_font);
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
    WNDCLASSA wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = "FCAIGamesWindow";
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    RegisterClassA(&wc);

    HWND hwnd = CreateWindowA("FCAIGamesWindow", "FCAI Board Games Suite (11 Games)",
        WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 760, 560,
        nullptr, nullptr, hInstance, nullptr);

    ShowWindow(hwnd, nCmdShow);

    MSG msg;
    while (GetMessageA(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return 0;
}