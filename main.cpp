#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#endif

#include <SFML/Graphics.hpp>
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>

#include "Module1.h"
#include "Module2.h"
#include "Module3.h"
#include "Module4.h"
#include "Module5.h"
#include "Module6.h"

using namespace std;
using namespace sf;

const int MAX_WORDS = 2500;
const int MAX_TRIES = 6;
const float PI = 3.14159265f;

const unsigned int WIN_W = 500;
const unsigned int WIN_H = 680;

struct KeyButton {
    string label;
    FloatRect rect;
};

void showError(const string &msg) {
#ifdef _WIN32
    MessageBoxA(NULL, msg.c_str(), "Wordle Error", MB_OK | MB_ICONERROR);
#else
    cerr << msg << endl;
#endif
}

// draws centered text snapped to whole pixels so edges stay sharp
void drawText(RenderWindow &window, const Font &font,
              const string &str, unsigned int size,
              Color color, Vector2f centerPos) {
    Text text(font, str, size);
    text.setFillColor(color);
    Vector2f c = text.getLocalBounds().getCenter();
    text.setOrigin({round(c.x), round(c.y)});
    text.setPosition({round(centerPos.x), round(centerPos.y)});
    window.draw(text);
}

// builds a rounded rectangle for tiles, buttons, and bars
ConvexShape makeRoundedBox(Vector2f size, float radius, int pts = 8) {
    radius = min(radius, min(size.x, size.y) / 2.f);
    ConvexShape shape;
    shape.setPointCount(pts * 4);

    Vector2f centers[4] = {
        {size.x - radius, radius},
        {size.x - radius, size.y - radius},
        {radius,          size.y - radius},
        {radius,          radius}
    };
    float startAngles[4] = {-PI / 2.f, 0.f, PI / 2.f, PI};

    int idx = 0;
    for (int c = 0; c < 4; c++) {
        for (int i = 0; i < pts; i++) {
            float t = (float)i / (pts - 1);
            float angle = startAngles[c] + t * (PI / 2.f);
            shape.setPoint(idx++, {
                centers[c].x + radius * cos(angle),
                centers[c].y + radius * sin(angle)
            });
        }
    }
    return shape;
}

// builds the 28 on-screen QWERTY keyboard button positions once
void buildKeyboard(KeyButton keys[]) {
    const string row1[10] = {"Q","W","E","R","T","Y","U","I","O","P"};
    const string row2[9]  = {"A","S","D","F","G","H","J","K","L"};
    const string row3[9]  = {"ENT","Z","X","C","V","B","N","M","DEL"};

    const float keyW = 40.f;
    const float wideW = 62.f;
    const float keyH = 42.f;
    const float gap = 6.f;

    int k = 0;

    // Row 1
    float x = (WIN_W - (10 * keyW + 9 * gap)) / 2.f;
    float y = 492.f;
    for (int i = 0; i < 10; i++) {
        keys[k].label = row1[i];
        keys[k].rect = FloatRect({round(x), y}, {keyW, keyH});
        x += keyW + gap;
        k++;
    }

    // Row 2
    x = (WIN_W - (9 * keyW + 8 * gap)) / 2.f;
    y = 540.f;
    for (int i = 0; i < 9; i++) {
        keys[k].label = row2[i];
        keys[k].rect = FloatRect({round(x), y}, {keyW, keyH});
        x += keyW + gap;
        k++;
    }

    // Row 3
    float row3Width = wideW * 2 + 7 * keyW + 8 * gap;
    x = (WIN_W - row3Width) / 2.f;
    y = 588.f;
    for (int i = 0; i < 9; i++) {
        float w = (i == 0 || i == 8) ? wideW : keyW;
        keys[k].label = row3[i];
        keys[k].rect = FloatRect({round(x), y}, {w, keyH});
        x += w + gap;
        k++;
    }
}

void resetRound(box &grids, string dictionary[], int wordsloaded,
                string &randomword, string &currentGuess, string &statusMessage,
                int &currentRow, bool &roundOver, int keyState[]) {
    newtable(grids);
    randomword = getRandomWord(dictionary, wordsloaded);
    currentGuess.clear();
    currentRow = 0;
    roundOver = false;
    statusMessage = "Type a 5-letter word and press Enter";
    for (int i = 0; i < 26; i++) {
        keyState[i] = 0;
    }
}

void submitGuess(box &grids, string dictionary[], int wordsloaded,
                 string &randomword, string &currentGuess, string &statusMessage,
                 int &currentRow, bool &roundOver, int keyState[], GameStats &stats) {
    if (roundOver) {
        resetRound(grids, dictionary, wordsloaded, randomword, currentGuess,
                   statusMessage, currentRow, roundOver, keyState);
        return;
    }

    if (!iswordvalid(currentGuess)) {
        statusMessage = "Word must be 5 letters";
        return;
    }

    if (!doeswordexistindic(dictionary, wordsloaded, currentGuess)) {
        statusMessage = "Word doesnt exist in dictionary";
        return;
    }

    int status[5] = {0};
    bool won = colour(currentGuess, randomword, status);
    wordinsidegrid(grids, currentRow, currentGuess, status);

    // upgrade keyboard letter colors (1=red < 2=yellow < 3=green)
    for (int i = 0; i < 5; i++) {
        int idx = currentGuess[i] - 'A';
        if (idx >= 0 && idx < 26 && status[i] > keyState[idx]) {
            keyState[idx] = status[i];
        }
    }

    currentRow++;
    currentGuess.clear();

    if (won) {
        roundOver = true;
        statusMessage = "Solved! " + randomword + "  |  Enter to play again";
        updateStats(stats, true, currentRow);
        saveGameHistory(true, currentRow);
    }
    else if (currentRow == MAX_TRIES) {
        roundOver = true;
        statusMessage = "Word was " + randomword + "  |  Enter to play again";
        updateStats(stats, false, MAX_TRIES);
        saveGameHistory(false, MAX_TRIES);
    }
    else {
        statusMessage = "";
    }
}

int main() {
#ifdef _WIN32
    SetProcessDPIAware();
#endif

    srand((unsigned int)time(0));

    string dictionary[MAX_WORDS];
    int wordsloaded = readWords(dictionary, MAX_WORDS);
    if (wordsloaded == 0) {
        showError("words.txt not found. Keep words.txt in the same folder as the app.");
        return 1;
    }

    Font font;
    if (!font.openFromFile("font.ttf") && !font.openFromFile("../font.ttf")) {
        showError("font.ttf not found. Keep font.ttf in the same folder as the app.");
        return 1;
    }

    GameStats stats;
    loadStats(stats);

    ContextSettings settings;
    settings.antiAliasingLevel = 8;

    RenderWindow window(
        VideoMode({WIN_W, WIN_H}),
        "Wordle",
        Style::Titlebar | Style::Close,
        State::Windowed,
        settings
    );
    window.setFramerateLimit(60);

    // Colors
    const Color BG_COLOR(16, 17, 20);
    const Color SURFACE_COLOR(26, 28, 34);
    const Color KEY_BG(56, 60, 70);
    const Color DIVIDER_COLOR(45, 48, 56);
    const Color EMPTY_BORDER(58, 62, 72);
    const Color ACTIVE_BORDER(145, 152, 168);
    const Color TEXT_MUTED(145, 150, 162);
    const Color COLOR_RED(185, 62, 66);
    const Color COLOR_YELLOW(201, 168, 56);
    const Color COLOR_GREEN(78, 158, 92);

    // Header buttons and keyboard layout
    FloatRect rulesBtn({30.f, 14.f}, {72.f, 28.f});
    FloatRect statsBtn({WIN_W - 102.f, 14.f}, {72.f, 28.f});
    KeyButton keys[28];
    buildKeyboard(keys);

    // Game state (screen: 0 = Game, 1 = Stats, 2 = Rules)
    box grids;
    string randomword;
    string currentGuess;
    string statusMessage;
    int currentRow = 0;
    bool roundOver = false;
    int keyState[26] = {0};
    int screen = 0;

    resetRound(grids, dictionary, wordsloaded, randomword, currentGuess,
               statusMessage, currentRow, roundOver, keyState);

    while (window.isOpen()) {
        while (const optional event = window.pollEvent()) {
            if (event->is<Event::Closed>()) {
                window.close();
            }
            else if (const auto *key = event->getIf<Event::KeyPressed>()) {
                if (key->code == Keyboard::Key::Escape) {
                    if (screen != 0) {
                        screen = 0;
                    }
                    else {
                        window.close();
                    }
                }
                else if (key->code == Keyboard::Key::Tab) {
                    screen = (screen == 1) ? 0 : 1;
                }
                else if (key->code == Keyboard::Key::F1) {
                    screen = (screen == 2) ? 0 : 2;
                }
                else if (screen == 0) {
                    if (key->code == Keyboard::Key::Backspace) {
                        if (!roundOver && !currentGuess.empty()) {
                            currentGuess.pop_back();
                        }
                    }
                    else if (key->code == Keyboard::Key::Enter) {
                        submitGuess(grids, dictionary, wordsloaded, randomword,
                                    currentGuess, statusMessage, currentRow,
                                    roundOver, keyState, stats);
                    }
                }
            }
            else if (const auto *textEvt = event->getIf<Event::TextEntered>()) {
                if (screen == 0 && !roundOver && currentGuess.length() < 5) {
                    char32_t ch = textEvt->unicode;
                    if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z')) {
                        currentGuess += (char)toupper((unsigned char)ch);
                    }
                }
            }
            else if (const auto *mouse = event->getIf<Event::MouseButtonPressed>()) {
                if (mouse->button == Mouse::Button::Left) {
                    Vector2f clickPos((float)mouse->position.x, (float)mouse->position.y);

                    if (rulesBtn.contains(clickPos)) {
                        screen = (screen == 2) ? 0 : 2;
                    }
                    else if (statsBtn.contains(clickPos)) {
                        screen = (screen == 1) ? 0 : 1;
                    }
                    else if (screen == 0) {
                        for (int k = 0; k < 28; k++) {
                            if (keys[k].rect.contains(clickPos)) {
                                if (keys[k].label == "ENT") {
                                    submitGuess(grids, dictionary, wordsloaded, randomword,
                                                currentGuess, statusMessage, currentRow,
                                                roundOver, keyState, stats);
                                }
                                else if (keys[k].label == "DEL") {
                                    if (!roundOver && !currentGuess.empty()) {
                                        currentGuess.pop_back();
                                    }
                                }
                                else if (!roundOver && currentGuess.length() < 5) {
                                    currentGuess += keys[k].label[0];
                                }
                                break;
                            }
                        }
                    }
                }
            }
        }

        window.clear(BG_COLOR);

        // Header bar
        drawText(window, font, "W O R D L E", 24, Color::White, {WIN_W / 2.f, 28.f});

        ConvexShape rBtnShape = makeRoundedBox(rulesBtn.size, 6.f);
        rBtnShape.setPosition(rulesBtn.position);
        rBtnShape.setFillColor(screen == 2 ? COLOR_GREEN : SURFACE_COLOR);
        rBtnShape.setOutlineThickness(-1.f);
        rBtnShape.setOutlineColor(DIVIDER_COLOR);
        window.draw(rBtnShape);
        drawText(window, font, "RULES", 12, Color::White,
                 {rulesBtn.position.x + rulesBtn.size.x / 2.f,
                  rulesBtn.position.y + rulesBtn.size.y / 2.f});

        ConvexShape sBtnShape = makeRoundedBox(statsBtn.size, 6.f);
        sBtnShape.setPosition(statsBtn.position);
        sBtnShape.setFillColor(screen == 1 ? COLOR_GREEN : SURFACE_COLOR);
        sBtnShape.setOutlineThickness(-1.f);
        sBtnShape.setOutlineColor(DIVIDER_COLOR);
        window.draw(sBtnShape);
        drawText(window, font, "STATS", 12, Color::White,
                 {statsBtn.position.x + statsBtn.size.x / 2.f,
                  statsBtn.position.y + statsBtn.size.y / 2.f});

        RectangleShape divider({WIN_W - 60.f, 1.f});
        divider.setFillColor(DIVIDER_COLOR);
        divider.setPosition({30.f, 52.f});
        window.draw(divider);

        if (screen == 1) {
            // Stats screen
            double winPct = 0.0;
            if (stats.gamesPlayed > 0) {
                winPct = ((double)stats.gamesWon / stats.gamesPlayed) * 100.0;
            }
            ostringstream pctStream;
            pctStream << fixed << setprecision(0) << winPct << "%";

            drawText(window, font, "STATISTICS", 20, Color::White, {WIN_W / 2.f, 90.f});

            string labels[4] = {"PLAYED", "WIN %", "STREAK", "BEST"};
            string values[4] = {
                to_string(stats.gamesPlayed),
                pctStream.str(),
                to_string(stats.currentStreak),
                to_string(stats.longestStreak)
            };

            float cardW = 100.f, cardH = 74.f, cardGap = 12.f;
            float cardsStartX = (WIN_W - (4 * cardW + 3 * cardGap)) / 2.f;

            for (int i = 0; i < 4; i++) {
                float cx = cardsStartX + i * (cardW + cardGap);
                ConvexShape card = makeRoundedBox({cardW, cardH}, 10.f);
                card.setPosition({cx, 120.f});
                card.setFillColor(SURFACE_COLOR);
                card.setOutlineThickness(-1.f);
                card.setOutlineColor(DIVIDER_COLOR);
                window.draw(card);

                drawText(window, font, values[i], 24, Color::White, {cx + cardW / 2.f, 146.f});
                drawText(window, font, labels[i], 11, TEXT_MUTED, {cx + cardW / 2.f, 176.f});
            }

            drawText(window, font, "GUESS DISTRIBUTION", 15, TEXT_MUTED, {WIN_W / 2.f, 236.f});

            int maxDist = 1;
            for (int r = 0; r < MAX_GUESSES; r++) {
                if (stats.guessDistribution[r] > maxDist) {
                    maxDist = stats.guessDistribution[r];
                }
            }

            float barStartX = 76.f;
            float maxBarW = WIN_W - 120.f;

            for (int r = 0; r < MAX_GUESSES; r++) {
                float y = 268.f + r * 44.f;
                drawText(window, font, to_string(r + 1), 16, TEXT_MUTED, {52.f, y + 15.f});

                ConvexShape track = makeRoundedBox({maxBarW, 30.f}, 6.f);
                track.setPosition({barStartX, y});
                track.setFillColor(SURFACE_COLOR);
                window.draw(track);

                int count = stats.guessDistribution[r];
                float ratio = (float)count / maxDist;
                float fillW = max(32.f, ratio * maxBarW);

                ConvexShape bar = makeRoundedBox({fillW, 30.f}, 6.f);
                bar.setPosition({barStartX, y});
                bar.setFillColor(count > 0 ? COLOR_GREEN : DIVIDER_COLOR);
                window.draw(bar);

                drawText(window, font, to_string(count), 14, Color::White,
                         {barStartX + fillW - 15.f, y + 15.f});
            }
        }
        else if (screen == 2) {
            // Rules screen
            drawText(window, font, "HOW TO PLAY", 20, Color::White, {WIN_W / 2.f, 96.f});
            drawText(window, font, "Guess the 5-letter word in 6 tries.", 15, TEXT_MUTED, {WIN_W / 2.f, 134.f});
            drawText(window, font, "Each guess must be a valid dictionary word.", 15, TEXT_MUTED, {WIN_W / 2.f, 160.f});

            Color sampleColors[3] = {COLOR_GREEN, COLOR_YELLOW, COLOR_RED};
            string sampleLetters[3] = {"W", "O", "R"};
            string sampleDesc[3] = {
                "Green: Letter is in the correct spot",
                "Yellow: Letter is in the word, wrong spot",
                "Red: Letter is not in the word"
            };

            for (int i = 0; i < 3; i++) {
                float y = 216.f + i * 86.f;
                ConvexShape card = makeRoundedBox({420.f, 68.f}, 10.f);
                card.setPosition({40.f, y});
                card.setFillColor(SURFACE_COLOR);
                card.setOutlineThickness(-1.f);
                card.setOutlineColor(DIVIDER_COLOR);
                window.draw(card);

                ConvexShape badge = makeRoundedBox({46.f, 46.f}, 8.f);
                badge.setPosition({54.f, y + 11.f});
                badge.setFillColor(sampleColors[i]);
                window.draw(badge);

                drawText(window, font, sampleLetters[i], 22, Color::White, {77.f, y + 34.f});
                drawText(window, font, sampleDesc[i], 14, Color::White, {282.f, y + 34.f});
            }

            drawText(window, font, "Use your keyboard or click the letters below the grid.",
                     13, TEXT_MUTED, {WIN_W / 2.f, 515.f});
        }
        else {
            // 6x5 Game Grid
            const float tileSize = 56.f;
            const float gap = 7.f;
            const float gridWidth = columns * tileSize + (columns - 1) * gap;
            const float startX = round((WIN_W - gridWidth) / 2.f);
            const float startY = 66.f;

            for (int r = 0; r < rows; r++) {
                for (int c = 0; c < columns; c++) {
                    float x = startX + c * (tileSize + gap);
                    float y = startY + r * (tileSize + gap);

                    ConvexShape tile = makeRoundedBox({tileSize, tileSize}, 8.f);
                    tile.setPosition({x, y});

                    char letter = ' ';
                    int st = grids.grid[r][c].status;

                    if (r < currentRow) {
                        letter = grids.grid[r][c].letter;
                        if (st == 1) tile.setFillColor(COLOR_RED);
                        else if (st == 2) tile.setFillColor(COLOR_YELLOW);
                        else if (st == 3) tile.setFillColor(COLOR_GREEN);
                    }
                    else if (r == currentRow && !roundOver && c < (int)currentGuess.length()) {
                        letter = currentGuess[c];
                        tile.setFillColor(SURFACE_COLOR);
                        tile.setOutlineThickness(-2.f);
                        tile.setOutlineColor(ACTIVE_BORDER);
                    }
                    else {
                        tile.setFillColor(SURFACE_COLOR);
                        tile.setOutlineThickness(-2.f);
                        tile.setOutlineColor(EMPTY_BORDER);
                    }

                    window.draw(tile);

                    if (letter != ' ') {
                        drawText(window, font, string(1, letter), 26,
                                 Color::White, {x + tileSize / 2.f, y + tileSize / 2.f});
                    }
                }
            }

            // Status message pill
            if (!statusMessage.empty()) {
                ConvexShape pill = makeRoundedBox({420.f, 34.f}, 17.f);
                pill.setPosition({(WIN_W - 420.f) / 2.f, 447.f});
                pill.setFillColor(SURFACE_COLOR);
                pill.setOutlineThickness(-1.f);
                pill.setOutlineColor(DIVIDER_COLOR);
                window.draw(pill);

                drawText(window, font, statusMessage, 13, Color(230, 232, 238),
                         {WIN_W / 2.f, 464.f});
            }

            // On-screen QWERTY keyboard
            for (int k = 0; k < 28; k++) {
                Color bg = KEY_BG;
                if (keys[k].label.length() == 1) {
                    int idx = keys[k].label[0] - 'A';
                    if (keyState[idx] == 1) bg = COLOR_RED;
                    else if (keyState[idx] == 2) bg = COLOR_YELLOW;
                    else if (keyState[idx] == 3) bg = COLOR_GREEN;
                }

                ConvexShape keyShape = makeRoundedBox(keys[k].rect.size, 6.f);
                keyShape.setPosition(keys[k].rect.position);
                keyShape.setFillColor(bg);
                window.draw(keyShape);

                unsigned int textSize = (keys[k].label.length() > 1) ? 13 : 16;
                drawText(window, font, keys[k].label, textSize, Color::White,
                         {keys[k].rect.position.x + keys[k].rect.size.x / 2.f,
                          keys[k].rect.position.y + keys[k].rect.size.y / 2.f});
            }
        }

        // Bottom controls hint
        string footer = (screen == 0)
            ? "TAB: Stats   |   F1: Rules   |   ESC: Quit"
            : "ESC: Back to Game";
        drawText(window, font, footer, 13, TEXT_MUTED, {WIN_W / 2.f, 656.f});

        window.display();
    }

    return 0;
}
