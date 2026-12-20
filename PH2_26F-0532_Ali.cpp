#define _CRT_SECURE_NO_WARNINGS

// ============================================================================
//  Name        : <Ali Hassan>
//  Roll number : <26F-0532>
//  Phase       : 2  (everything inside main: no functions, no files)
//  Description : CIRCUIT CASCADE - an 8 x 8 wire puzzle. ...
// ============================================================================

#include <iostream>
#include <iomanip>
#include <cstring>
#include <cstdlib>
#include <ctime>
using namespace std;

// ===== STARTER DATA =====
const int ROWS = 8;
const int COLS = 8;
const int CELLS = ROWS * COLS;
const int STRAIGHT = 0;
const int CORNER = 1;
const int TEE = 2;
const int CROSS = 3;
const int SOURCE = 4;
const int BATTERY = 5;
const int TILE_TYPES = 6;
const char TILE_CODE[TILE_TYPES] = { 'I', 'L', 'T', 'X', 'S', 'B' };
const int DIRS = 4;
const int UP = 0, RIGHT = 1, DOWN = 2, LEFT = 3;
const int ROW_STEP[DIRS] = { -1, 0, 1, 0 };
const int COL_STEP[DIRS] = { 0, 1, 0, -1 };
const char DIR_LETTER[DIRS] = { 'U', 'R', 'D', 'L' };
const bool BASE_OPEN[TILE_TYPES][DIRS] = { { true, false, true, false },{ true, true, false, false },
                                          { true, true, true, false },{ true, true, true, true },
                                          { true, true, true, true },{ true, true, true, true } };
const int GEN_WEIGHT[4] = { 30, 35, 25, 10 };
const int MAX_STAGES = 10;
const int MAX_MULTIPLIER = 3;
const int POINTS_PER_TILE = 10;
const int POINTS_BATTERY = 100;
const int BONUS_PER_MOVE = 10;
const int START_TRIES = 500;
const int LEVELS = 3;
const char LEVEL_NAME[LEVELS][20] = { "First Spark", "Twin Cells", "Power Grid" };
const int LEVEL_MOVES[LEVELS] = { 25, 22, 20 };
const int LEVEL_TARGET[LEVELS] = { 400, 1000, 1800 };
const int LEVEL_HINTS[LEVELS] = { 3, 3, 2 };
const char LEVEL_LAYOUT[LEVELS][ROWS][COLS + 1] = { { "????????", "????????", "????????", "S??????B",
                                                    "????????", "????????", "????????", "????????" },
                                                   { "???????B", "????????", "????????", "????????",
                                                    "S???????", "????????", "????????", "???????B" },
                                                   { "B??????B", "????????", "????????", "???S????",
                                                    "????????", "????????", "????????",
                                                    "???B????" } };
const int MAX_SCORES = 5;
const int NAME_SIZE = 21;
const int LINE_SIZE = 200;
const int MAX_TOKENS = 6;
const int TOKEN_SIZE = 20;
const int DEV_TEST = 0; // Set to 1..4 only while testing; MUST be 0 for submission.
const char TEST_BOARD[4][ROWS][2 * COLS + 1] = {
    { "I0I2I2L1T0T1L3X2", "T3L2I0L3L3L1T1L1", "I1L1I2T1L3X2T2L3", "S0I1I1I0I1I1I1B0",
     "L1L1T2X3L2X3L1L2", "T0L0I0I0L1T0X1L1", "I0L0I2L1L0I0I0I0", "L2I1X1T0L0L1I0L0" },
    { "I0I2I2L1T0T1L3X2", "T3L2I0L3L3L1T1L1", "I1L1I2I1L3X2T2L3", "S0I1I1I0I1I1I1B0",
     "L1L1T2X3L2X3L1L2", "T0L0I0I0L1T0X1L1", "I0L0I2L1L0I0I0I0", "L2I1X1T0L0L1I0L0" },
    { "L3T3L3L3I1L3B0L1", "I3X3T1X3L1I2I0X3", "I3X3L0I1L3I1I0L3", "S0I1I1I0I1I1T2T3",
     "I3T1T3L0L1T2I0X1", "I1L0T3L2T0I1I0I0", "I1L2L1T0I2I3I0X1", "T1T1I0T3L2I0B0L1" },
    { "T0L3T0I3L2T1I3B0", "L2I3I2L3L2L1T2T2", "I3X1L3I0L1I2T2X1", "L3L3I2L1I3L0I3L0",
     "S0I1L1T1I0L1I2L3", "L1T2I0I2L2I1X1L2", "L3I1L3L2L0L3L1L3", "T1X2T3T3I1L3L1L2" } };

int main() {
    const int ROWS = 8, COLS = 8, DIRS = 4;
    const int UP = 0, RIGHT = 1, DOWN = 2, LEFT = 3;
    const int DR[4] = { -1, 0, 1, 0 };
    const int DC[4] = { 0, 1, 0, -1 };

    const int STRAIGHT = 0, CORNER = 1, TJUNCTION = 2;
    const int CROSS = 3, SOURCE = 4, BATTERY = 5;

    const int TILE_POINTS = 10, BATTERY_POINTS = 100;
    const int MAX_MULTIPLIER = 3, MAX_STAGES = 10;
    const int BONUS_PER_MOVE = 10, MAX_HIGH_SCORES = 5;

    const int NUM_LEVELS = 3;
    const char LEVEL_NAMES[3][20] = { "First Spark", "Twin Cells", "Power Grid" };
    const int LEVEL_MOVES[3] = { 25, 22, 20 };
    const int LEVEL_TARGETS[3] = { 400, 1000, 1800 };
    const int LEVEL_HINTS[3] = { 3, 3, 2 };

    const bool BASE_OPEN[6][4] = {
        { true, false, true, false },   // I: straight
        { true, true, false, false },   // L: corner
        { true, true, true, false },    // T: T-junction
        { true, true, true, true },     // X: cross
        { true, true, true, true },     // S: source
        { true, true, true, true }      // B: battery
    };

    const char SEPARATOR[] =
        "======================================================================";

    const char RESET[] = "\033[0m";
    const char YELLOW[] = "\033[1;93m";
    const char WHITE[] = "\033[97m";
    const char PURPLE[] = "\033[1;95m";
    const char BLUE[] = "\033[1;96m";
    const char GREEN[] = "\033[1;92m";
    const char GREY[] = "\033[90m";
    const char RED[] = "\033[1;91m";
    const char CYAN[] = "\033[1;96m";

    int type[ROWS][COLS], rotation[ROWS][COLS];
    bool powered[ROWS][COLS];

    int tempType[ROWS][COLS], tempRotation[ROWS][COLS];
    bool tempPowered[ROWS][COLS];


    int row = 0, col = 0, direction = 0;
    int nextRow = 0, nextCol = 0;

    int i = 0;

    int level = 0, movesLeft = 0, hintsLeft = 0;
    int score = 0, target = 0, movesUsed = 0;
    int bestStage = 0, cascadeMoves = 0, bonus = 0;
    int stage = 0, multiplier = 0, points = 0;
    int poweredTiles = 0, poweredBatteries = 0;

    int hintBestTiles = 0;
    int hintRow = -1, hintCol = -1, hintKind = -1;
    int hintGrowRow = -1, hintGrowCol = -1, hintGrowKind = -1;
    bool hintFound = false, legalMove = false;

    char playerName[21], command[20], directionText[20], confirmation[20], inputLine[200];
    char tokens[6][30];
    int tokenCount = 0;
    int highScoreCount = 0;
    char highScoreNames[MAX_HIGH_SCORES][21] = {};
    int highScores[MAX_HIGH_SCORES] = { 0 };
    int highScoreLevels[MAX_HIGH_SCORES] = { 0 };

    bool exitGame = false, levelOver = false, moveDone = false;

    int menuChoice = -1, result = 0;

    srand((unsigned int)time(0));

    cout << SEPARATOR << endl;
    cout << YELLOW << "    C I R C U I T   C A S C A D E" << endl << RESET;
    cout << "    Connect the source to batteries. Trigger cascades!" << endl;
    cout << SEPARATOR << endl;

    while (true) {
        cout << "Enter your name: ";
        cin.getline(playerName, 21);
        while (playerName[0] == ' ') {
            for (i = 0; playerName[i] != '\0'; i++)
                playerName[i] = playerName[i + 1];
        }
        while (strlen(playerName) > 0 && playerName[strlen(playerName) - 1] == ' ')
            playerName[strlen(playerName) - 1] = '\0';
        bool validName = true;
        bool hasLetter = false;
        if (strlen(playerName) > 20) {
            validName = false;
        }
        for (int i = 0; playerName[i] != '\0'; i++) {
            char ch = playerName[i];
            bool letter = false;
            bool digit = false;
            if ((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z')) {
                letter = true;
            }
            if (ch >= '0' && ch <= '9') {
                digit = true;
            }
            if (letter)
                hasLetter = true;
            else if (!digit && ch != ' ')
                validName = false;
        }

        if (validName && hasLetter)
            break;

        cout << "Invalid name. Use 1 to 20 letters, digits or spaces, with at least one letter." << endl;
    }

    cout << "Welcome, " << playerName << "!" << endl;

    while (!exitGame) {
        cout << endl << "MAIN MENU" << endl;
        cout << "  1  Play a level" << endl;
        cout << "  2  How to play" << endl;
        cout << "  3  High scores" << endl;
        cout << "  0  Exit" << endl;
        cout << "Choice: ";
        cin.getline(inputLine, 200);
        tokenCount = 0;
        for (i = 0; inputLine[i] != '\0';) {
            while (inputLine[i] == ' ' || inputLine[i] == '\t') i++;
            if (inputLine[i] == '\0') break;
            int k = 0;
            while (inputLine[i] != '\0' && inputLine[i] != ' ' && inputLine[i] != '\t') {
                if (k < 29) tokens[tokenCount][k++] = inputLine[i];
                i++;
            }
            tokens[tokenCount][k] = '\0';
            tokenCount++;
            if (tokenCount == 6) break;
        }
        menuChoice = -1;
        bool validMenu = (tokenCount == 1);
        for (i = 0; validMenu && tokens[0][i] != '\0'; i++)
            if (tokens[0][i] < '0' || tokens[0][i] > '9') validMenu = false;
        if (!validMenu) {
            cout << "Please enter one menu number." << endl;
            continue;
        }
        menuChoice = atoi(tokens[0]);

        if (menuChoice == 0) {
            cout << "Goodbye, " << playerName << "!" << endl;
            exitGame = true;
        }
        else if (menuChoice == 2) {
            cout << endl << "HOW TO PLAY" << endl;
            cout << "The board has 8 x 8 wire tiles. Energy starts at S." << endl;
            cout << "Two neighbouring tiles connect only when BOTH have matching arms." << endl;
            cout << "R row col          Rotate a tile clockwise (one move)." << endl;
            cout << "S row col U/D/L/R  Swap a tile with its neighbour (one move)." << endl;
            cout << "H                  Hint (free, limited per level)." << endl;
            cout << "HELP               Show command instructions." << endl;
            cout << "Q                  Quit the level (not scored)." << endl;
            cout << "I straight, L corner, T junction, X cross, S source, B battery." << endl;
            cout << "Powered wires are yellow. Grey wires are not powered." << endl;
            cout << "A circuit scores 10 per powered wire and 100 per battery." << endl;
            cout << "Cascade multipliers are x1, x2, then x3 for later stages." << endl;
            cout << "Powered wire tiles are replaced with random tiles after each circuit." << endl;
        }
        else if (menuChoice == 3) {
            cout << endl << "HIGH SCORES" << endl;
            if (highScoreCount == 0)
                cout << "No levels completed yet." << endl;
            else {
                cout << left << setw(7) << "Rank" << setw(22) << "Name"
                    << setw(9) << "Score" << "Level" << endl;

                for (i = 0; i < highScoreCount; i++) {
                    cout << left << setw(7) << i + 1
                        << setw(22) << highScoreNames[i]
                        << setw(9) << highScores[i]
                        << highScoreLevels[i] << endl;
                }
            }
        }
        else if (menuChoice == 1) {
            cout << endl << "CHOOSE A LEVEL" << endl;
            cout << "  1  First Spark  moves 25   target  400   hints 3" << endl;
            cout << "  2  Twin Cells   moves 22   target 1000   hints 3" << endl;
            cout << "  3  Power Grid   moves 20   target 1800   hints 2" << endl;
            cout << "  0  Back" << endl;

            cout << "Choice: ";
            cin.getline(inputLine, 200);
            tokenCount = 0;
            for (i = 0; inputLine[i] != '\0';) {
                while (inputLine[i] == ' ' || inputLine[i] == '\t') i++;
                if (inputLine[i] == '\0') break;
                int k = 0;
                while (inputLine[i] != '\0' && inputLine[i] != ' ' && inputLine[i] != '\t') {
                    if (k < 29) tokens[tokenCount][k++] = inputLine[i];
                    i++;
                }
                tokens[tokenCount][k] = '\0';
                tokenCount++;
                if (tokenCount == 6) break;
            }
            level = -1;
            bool validLevel = (tokenCount == 1);
            for (i = 0; validLevel && tokens[0][i] != '\0'; i++)
                if (tokens[0][i] < '0' || tokens[0][i] > '9') validLevel = false;
            if (!validLevel) {
                cout << "Choose 0, 1, 2 or 3." << endl;
                continue;
            }
            level = atoi(tokens[0]);

            if (level < 0 || level > NUM_LEVELS) {
                cout << "Choose 0, 1, 2 or 3." << endl;
                continue;
            }

            if (level == 0)
                continue;

            level--;

            movesLeft = LEVEL_MOVES[level];
            target = LEVEL_TARGETS[level];
            hintsLeft = LEVEL_HINTS[level];
            score = 0;
            movesUsed = 0;
            bestStage = 0;
            cascadeMoves = 0;
            bonus = 0;
            result = 0;
            levelOver = false;



            int attempts = 0;
            bool validBoard = false;

            while (attempts < 500 && !validBoard) {
                attempts++;
                for (row = 0; row < ROWS; row++) {
                    for (col = 0; col < COLS; col++) {
                        int randomTile = rand() % 100;

                        if (randomTile < 30)
                            type[row][col] = STRAIGHT;
                        else if (randomTile < 65)
                            type[row][col] = CORNER;
                        else if (randomTile < 90)
                            type[row][col] = TJUNCTION;
                        else
                            type[row][col] = CROSS;

                        rotation[row][col] = rand() % 4;
                        if (type[row][col] == CROSS)
                            rotation[row][col] = 0;
                    }
                }

                if (level == 0) {
                    type[3][0] = SOURCE; rotation[3][0] = 0;
                    type[3][7] = BATTERY; rotation[3][7] = 0;
                }
                else if (level == 1) {
                    type[4][0] = SOURCE; rotation[4][0] = 0;
                    type[0][7] = BATTERY; rotation[0][7] = 0;
                    type[7][7] = BATTERY; rotation[7][7] = 0;
                }
                else {
                    type[3][3] = SOURCE; rotation[3][3] = 0;
                    type[0][0] = BATTERY; rotation[0][0] = 0;
                    type[0][7] = BATTERY; rotation[0][7] = 0;
                    type[7][3] = BATTERY; rotation[7][3] = 0;
                }
                for (row = 0; row < ROWS; row++) {
                    for (col = 0; col < COLS; col++) {
                        powered[row][col] = false;
                    }
                }

                for (row = 0; row < ROWS; row++)
                    for (col = 0; col < COLS; col++)
                        if (type[row][col] == SOURCE)
                            powered[row][col] = true;

                bool changed = true;
                while (changed) {
                    changed = false;

                    for (row = 0; row < ROWS; row++) {
                        for (col = 0; col < COLS; col++) {
                            if (powered[row][col]) {
                                for (direction = 0; direction < DIRS; direction++) {
                                    nextRow = row + DR[direction];
                                    nextCol = col + DC[direction];

                                    if (nextRow >= 0 && nextRow < ROWS && nextCol >= 0 && nextCol < COLS) {
                                        if (!powered[nextRow][nextCol]) {
                                            if (BASE_OPEN[type[row][col]]
                                                [(direction - rotation[row][col] + 4) % 4]) {
                                                if (BASE_OPEN[type[nextRow][nextCol]]
                                                    [((direction + 2) % 4 - rotation[nextRow][nextCol] + 4) % 4]) {
                                                    powered[nextRow][nextCol] = true;
                                                    changed = true;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }

                poweredBatteries = 0;
                for (row = 0; row < ROWS; row++)
                    for (col = 0; col < COLS; col++)
                        if (powered[row][col] && type[row][col] == BATTERY)
                            poweredBatteries++;

                if (poweredBatteries == 0)
                    validBoard = true;
            }

            while (!levelOver) {
                for (row = 0; row < ROWS; row++)
                    for (col = 0; col < COLS; col++)
                        powered[row][col] = false;

                for (row = 0; row < ROWS; row++)
                    for (col = 0; col < COLS; col++)
                        if (type[row][col] == SOURCE)
                            powered[row][col] = true;

                bool changed = true;
                while (changed) {
                    changed = false;

                    for (row = 0; row < ROWS; row++) {
                        for (col = 0; col < COLS; col++) {
                            if (powered[row][col]) {
                                for (direction = 0; direction < DIRS; direction++) {
                                    nextRow = row + DR[direction];
                                    nextCol = col + DC[direction];

                                    if (nextRow >= 0 && nextRow < ROWS &&
                                        nextCol >= 0 && nextCol < COLS &&
                                        !powered[nextRow][nextCol] &&
                                        BASE_OPEN[type[row][col]]
                                        [(direction - rotation[row][col] + 4) % 4] &&
                                        BASE_OPEN[type[nextRow][nextCol]]
                                        [((direction + 2) % 4 -
                                            rotation[nextRow][nextCol] + 4) % 4]) {
                                        powered[nextRow][nextCol] = true;
                                        changed = true;
                                    }
                                }
                            }
                        }
                    }
                }
                poweredTiles = 0;
                poweredBatteries = 0;

                for (row = 0; row < ROWS; row++) {
                    for (col = 0; col < COLS; col++) {
                        if (powered[row][col]) {
                            if (type[row][col] == BATTERY)
                                poweredBatteries++;
                            else if (type[row][col] != SOURCE)
                                poweredTiles++;
                        }
                    }
                }

                cout << endl << SEPARATOR << endl;
                cout << WHITE << "LEVEL " << level + 1 << ": " << left << setw(20)
                    << LEVEL_NAMES[level] << RESET << "Player: " << playerName << endl;
                cout << "Moves left: " << movesLeft << "/" << LEVEL_MOVES[level]
                    << "    Score: " << YELLOW << score << " / " << target << RESET
                    << "    Hints: " << hintsLeft << endl;
                cout << SEPARATOR << endl << endl;

                cout << "     ";
                for (col = 0; col < COLS; col++)
                    cout << CYAN << "  " << col + 1 << "  " << RESET;
                cout << endl;

                for (row = 0; row < ROWS; row++) {
                    for (int textLine = 0; textLine < 3; textLine++) {
                        if (textLine == 1)
                            cout << CYAN << setw(3) << row + 1 << "  " << RESET;
                        else
                            cout << "     ";

                        for (col = 0; col < COLS; col++) {
                            int armState[DIRS];

                            for (direction = 0; direction < DIRS; direction++) {
                                bool hasArm = BASE_OPEN[type[row][col]]
                                    [(direction - rotation[row][col] + 4) % 4];

                                if (!hasArm)
                                    armState[direction] = 0;
                                else {
                                    nextRow = row + DR[direction];
                                    nextCol = col + DC[direction];

                                    bool linked = false;
                                    if (nextRow >= 0 && nextRow < ROWS &&
                                        nextCol >= 0 && nextCol < COLS) {
                                        linked = BASE_OPEN[type[nextRow][nextCol]][((direction + 2) % 4 -
                                            rotation[nextRow][nextCol] + 4) % 4];
                                    }

                                    if (powered[row][col]) {
                                        if (linked)
                                            armState[direction] = 3;
                                        else
                                            armState[direction] = 4;
                                    }
                                    else
                                        if (linked)
                                            armState[direction] = 2;
                                        else
                                            armState[direction] = 1;
                                }
                            }

                            if (textLine == 0 || textLine == 2) {
                                int verticalDirection = (textLine == 0) ? UP : DOWN;

                                if (armState[verticalDirection] == 0)
                                    cout << "     ";
                                else {
                                    int state = armState[verticalDirection];
                                    if (state == 3)
                                        cout << YELLOW;
                                    else if (state == 1 && powered[row][col])
                                        cout << RED;
                                    else if (state == 4 && powered[row][col])
                                        cout << RED;
                                    else if (state == 2)
                                        cout << WHITE;
                                    else
                                        cout << GREY;

                                    cout << "  |  " << RESET;
                                }
                            }
                            else {
                                if (armState[LEFT] == 0)
                                    cout << "  ";
                                else {
                                    if (armState[LEFT] == 3)
                                        cout << YELLOW;
                                    else if (armState[LEFT] == 1 && powered[row][col])
                                        cout << RED;
                                    else if (armState[LEFT] == 4 && powered[row][col])
                                        cout << RED;
                                    else if (armState[LEFT] == 2)
                                        cout << WHITE;
                                    else
                                        cout << GREY;
                                    cout << "--" << RESET;
                                }

                                char centre = '+';
                                if (type[row][col] == SOURCE) {
                                    centre = 'S';
                                    cout << PURPLE;
                                }
                                else if (type[row][col] == BATTERY) {
                                    centre = 'B';
                                    if (powered[row][col])
                                        cout << GREEN;
                                    else
                                        cout << BLUE;
                                }
                                else if (powered[row][col]) {
                                    centre = '*';
                                    cout << YELLOW;
                                }
                                else {
                                    if (type[row][col] == STRAIGHT)
                                        centre = (rotation[row][col] % 2 == 0) ? '|' : '-';
                                    else if (type[row][col] == CORNER)
                                        centre = '+';
                                    else if (type[row][col] == TJUNCTION)
                                        centre = '+';
                                    else
                                        centre = '+';
                                    cout << WHITE;
                                }

                                cout << centre << RESET;

                                if (armState[RIGHT] == 0)
                                    cout << "  ";
                                else {
                                    if (armState[RIGHT] == 3)
                                        cout << YELLOW;
                                    else if (armState[RIGHT] == 1 && powered[row][col])
                                        cout << RED;
                                    else if (armState[RIGHT] == 4 && powered[row][col])
                                        cout << RED;
                                    else if (armState[RIGHT] == 2)
                                        cout << WHITE;
                                    else
                                        cout << GREY;
                                    cout << "--" << RESET;
                                }
                            }
                        }

                        if (textLine == 1)
                            cout << " " << CYAN << row + 1 << RESET;
                        cout << endl;
                    }
                }

                cout << "     ";
                for (col = 0; col < COLS; col++)
                    cout << CYAN << "  " << col + 1 << "  " << RESET;
                cout << endl << endl;

                cout << WHITE << "OK. Build a path from S to a battery B." << RESET << endl;
                cout << endl << "Commands: R row col | S row col U/D/L/R | H = hint | HELP | Q = quit" << endl;
                cout << "> ";

                cin.getline(inputLine, 200);
                tokenCount = 0;
                for (i = 0; inputLine[i] != '\0';) {
                    while (inputLine[i] == ' ' || inputLine[i] == '\t') i++;
                    if (inputLine[i] == '\0') break;
                    int k = 0;
                    while (inputLine[i] != '\0' && inputLine[i] != ' ' && inputLine[i] != '\t') {
                        if (k < 29) tokens[tokenCount][k++] = inputLine[i];
                        i++;
                    }
                    tokens[tokenCount][k] = '\0';
                    tokenCount++;
                    if (tokenCount == 6) break;
                }
                command[0] = '\0';
                if (tokenCount > 0) strcpy(command, tokens[0]);

                for (i = 0; i < (int)strlen(command); i++)
                    if (command[i] >= 'a' && command[i] <= 'z')
                        command[i] = command[i] - 'a' + 'A';

                moveDone = false;

                if (command[0] == '\0') {
                    cout << RED << "Type a command. HELP shows the list." << endl << RESET;
                    continue;
                }

                if (strcmp(command, "HELP") == 0) {
                    cout << BLUE << "R row col          Rotate clockwise." << endl;
                    cout << "S row col U/D/L/R  Swap with a neighbour." << endl;
                    cout << "H                  Hint (free, limited)." << endl;
                    cout << "Q                  Quit the level." << endl << RESET;
                }
                else if (strcmp(command, "H") == 0 || strcmp(command, "HINT") == 0) {
                    if (hintsLeft == 0) {
                        cout << RED << "No hints left in this level." << endl << RESET;
                    }
                    else {
                        hintsLeft--;
                        hintFound = false;
                        hintRow = hintCol = hintKind = -1;
                        hintGrowRow = hintGrowCol = hintGrowKind = -1;
                        hintBestTiles = poweredTiles;

                        for (int hr = 0; hr < ROWS && !hintFound; hr++) {
                            for (int hc = 0; hc < COLS && !hintFound; hc++) {
                                for (int kind = 0; kind < 3 && !hintFound; kind++) {
                                    legalMove = true;
                                    int otherRow = hr;
                                    int otherCol = hc;

                                    if (kind == 0) {
                                        if (type[hr][hc] == SOURCE ||
                                            type[hr][hc] == BATTERY ||
                                            type[hr][hc] == CROSS)
                                            legalMove = false;
                                    }
                                    else {
                                        int swapDirection = (kind == 1) ? RIGHT : DOWN;
                                        otherRow = hr + DR[swapDirection];
                                        otherCol = hc + DC[swapDirection];

                                        if (otherRow >= ROWS || otherCol >= COLS)
                                            legalMove = false;
                                        else if (type[hr][hc] == SOURCE ||
                                            type[hr][hc] == BATTERY ||
                                            type[otherRow][otherCol] == SOURCE ||
                                            type[otherRow][otherCol] == BATTERY)
                                            legalMove = false;
                                        else {
                                            bool sameSides = true;
                                            for (i = 0; i < DIRS; i++)
                                                if (BASE_OPEN[type[hr][hc]][(i - rotation[hr][hc] + 4) % 4] !=
                                                    BASE_OPEN[type[otherRow][otherCol]][(i - rotation[otherRow][otherCol] + 4) % 4])
                                                    sameSides = false;
                                            if (sameSides)
                                                legalMove = false;
                                        }
                                    }

                                    if (!legalMove)
                                        continue;

                                    for (row = 0; row < ROWS; row++)
                                        for (col = 0; col < COLS; col++) {
                                            tempType[row][col] = type[row][col];
                                            tempRotation[row][col] = rotation[row][col];
                                        }

                                    if (kind == 0)
                                        tempRotation[hr][hc] = (tempRotation[hr][hc] + 1) % 4;
                                    else {
                                        int saveType = tempType[hr][hc];
                                        int saveRotation = tempRotation[hr][hc];
                                        tempType[hr][hc] = tempType[otherRow][otherCol];
                                        tempRotation[hr][hc] = tempRotation[otherRow][otherCol];
                                        tempType[otherRow][otherCol] = saveType;
                                        tempRotation[otherRow][otherCol] = saveRotation;
                                    }
                                    for (row = 0; row < ROWS; row++)
                                        for (col = 0; col < COLS; col++)
                                            tempPowered[row][col] = false;

                                    for (row = 0; row < ROWS; row++)
                                        for (col = 0; col < COLS; col++)
                                            if (tempType[row][col] == SOURCE)
                                                tempPowered[row][col] = true;

                                    bool changed = true;
                                    while (changed) {
                                        changed = false;

                                        for (row = 0; row < ROWS; row++) {
                                            for (col = 0; col < COLS; col++) {
                                                if (tempPowered[row][col]) {
                                                    for (direction = 0; direction < DIRS; direction++) {
                                                        nextRow = row + DR[direction];
                                                        nextCol = col + DC[direction];

                                                        if (nextRow >= 0 && nextRow < ROWS &&
                                                            nextCol >= 0 && nextCol < COLS &&
                                                            !tempPowered[nextRow][nextCol] &&
                                                            BASE_OPEN[tempType[row][col]]
                                                            [(direction - tempRotation[row][col] + 4) % 4] &&
                                                            BASE_OPEN[tempType[nextRow][nextCol]]
                                                            [((direction + 2) % 4 -
                                                                tempRotation[nextRow][nextCol] + 4) % 4]) {
                                                            tempPowered[nextRow][nextCol] = true;
                                                            changed = true;
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }

                                    int tempTiles = 0;
                                    int tempBatteries = 0;

                                    for (row = 0; row < ROWS; row++)
                                        for (col = 0; col < COLS; col++)
                                            if (tempPowered[row][col]) {
                                                if (tempType[row][col] == BATTERY)
                                                    tempBatteries++;
                                                else if (tempType[row][col] != SOURCE)
                                                    tempTiles++;
                                            }

                                    if (tempBatteries > 0) {
                                        hintFound = true;
                                        hintRow = hr;
                                        hintCol = hc;
                                        hintKind = kind;
                                    }
                                    else if (tempTiles > hintBestTiles) {
                                        hintBestTiles = tempTiles;
                                        hintGrowRow = hr;
                                        hintGrowCol = hc;
                                        hintGrowKind = kind;
                                    }
                                }
                            }
                        }

                        if (hintFound) {
                            cout << "Hint: ";
                            if (hintKind == 0)
                                cout << "R " << hintRow + 1 << " " << hintCol + 1;
                            else if (hintKind == 1)
                                cout << "S " << hintRow + 1 << " " << hintCol + 1 << " R";
                            else
                                cout << "S " << hintRow + 1 << " " << hintCol + 1 << " D";
                            cout << " completes a circuit." << endl;
                        }
                        else if (hintGrowRow >= 0) {
                            cout << "Hint: ";
                            if (hintGrowKind == 0)
                                cout << "R " << hintGrowRow + 1 << " " << hintGrowCol + 1;
                            else if (hintGrowKind == 1)
                                cout << "S " << hintGrowRow + 1 << " " << hintGrowCol + 1 << " R";
                            else
                                cout << "S " << hintGrowRow + 1 << " " << hintGrowCol + 1 << " D";
                            cout << " grows the powered network to " << hintBestTiles << " tiles." << endl;
                        }
                        else {
                            cout << RED << "Hint: No single move improves the network. Try building toward a battery." << endl << RESET;
                        }
                    }
                }
                else if (strcmp(command, "Q") == 0 || strcmp(command, "QUIT") == 0) {
                    cout << YELLOW << "Quit this level? Your score will not be saved. (Y/N): " << RESET;
                    cin.getline(confirmation, 20);

                    for (i = 0; i < (int)strlen(confirmation); i++)
                        if (confirmation[i] >= 'a' && confirmation[i] <= 'z')
                            confirmation[i] = confirmation[i] - 'a' + 'A';

                    if (strcmp(confirmation, "Y") == 0 || strcmp(confirmation, "YES") == 0) {
                        result = 3;
                        levelOver = true;
                    }
                    else
                        cout << "OK. Back to the game." << endl;
                }
                else if (strcmp(command, "R") == 0 || strcmp(command, "ROTATE") == 0) {
                    row = -1;
                    col = -1;
                    bool validInput = (tokenCount == 3);
                    if (validInput) {
                        row = atoi(tokens[1]);
                        col = atoi(tokens[2]);
                    }

                    if (!validInput || row < 1 || row > ROWS || col < 1 || col > COLS) {
                        cout << RED << "Usage: R row col. Row and column must be 1 to 8." << endl << RESET;
                    }
                    else {
                        row--;
                        col--;

                        if (type[row][col] == SOURCE || type[row][col] == BATTERY)
                            cout << RED << "Fixed tiles S and B cannot be rotated." << endl << RESET;
                        else if (type[row][col] == CROSS)
                            cout << RED << "A cross tile cannot be rotated." << endl << RESET;
                        else {
                            rotation[row][col] = (rotation[row][col] + 1) % 4;
                            cout << "OK. Rotated the tile at row " << row + 1 << ", column " << col + 1 << "." << endl;
                            moveDone = true;
                        }
                    }
                }
                else if (strcmp(command, "S") == 0 || strcmp(command, "SWAP") == 0) {
                    row = -1;
                    col = -1;
                    directionText[0] = '\0';
                    bool validInput = (tokenCount == 4);
                    if (validInput) {
                        row = atoi(tokens[1]);
                        col = atoi(tokens[2]);
                        strcpy(directionText, tokens[3]);
                    }

                    if (!validInput || row < 1 || row > ROWS || col < 1 || col > COLS) {
                        cout << RED << "Usage: S row col U/D/L/R" << endl << RESET;
                    }
                    else {
                        for (i = 0; i < (int)strlen(directionText); i++)
                            if (directionText[i] >= 'a' && directionText[i] <= 'z')
                                directionText[i] = directionText[i] - 'a' + 'A';

                        direction = -1;
                        if (strcmp(directionText, "U") == 0 || strcmp(directionText, "UP") == 0) direction = UP;
                        else if (strcmp(directionText, "R") == 0 || strcmp(directionText, "RIGHT") == 0) direction = RIGHT;
                        else if (strcmp(directionText, "D") == 0 || strcmp(directionText, "DOWN") == 0) direction = DOWN;
                        else if (strcmp(directionText, "L") == 0 || strcmp(directionText, "LEFT") == 0) direction = LEFT;

                        row--;
                        col--;

                        if (direction == -1)
                            cout << RED << "Direction must be U, D, L or R." << endl << RESET;
                        else {
                            nextRow = row + DR[direction];
                            nextCol = col + DC[direction];

                            bool identical = false;
                            if (nextRow >= 0 && nextRow < ROWS && nextCol >= 0 && nextCol < COLS) {
                                identical = true;
                                for (i = 0; i < DIRS; i++)
                                    if (BASE_OPEN[type[row][col]][(i - rotation[row][col] + 4) % 4] !=
                                        BASE_OPEN[type[nextRow][nextCol]][(i - rotation[nextRow][nextCol] + 4) % 4])
                                        identical = false;
                            }

                            if (nextRow < 0 || nextRow >= ROWS ||
                                nextCol < 0 || nextCol >= COLS)
                                cout << RED << "The neighbouring position is outside the board." << endl << RESET;
                            else if (type[row][col] == SOURCE || type[row][col] == BATTERY ||
                                type[nextRow][nextCol] == SOURCE ||
                                type[nextRow][nextCol] == BATTERY)
                                cout << RED << "Fixed tiles S and B cannot be swapped." << endl << RESET;
                            else if (identical)
                                cout << RED << "The two tiles are identical." << endl << RESET;
                            else {
                                int saveType = type[row][col];
                                int saveRotation = rotation[row][col];

                                type[row][col] = type[nextRow][nextCol];
                                rotation[row][col] = rotation[nextRow][nextCol];

                                type[nextRow][nextCol] = saveType;
                                rotation[nextRow][nextCol] = saveRotation;

                                cout << "OK. Swapped the tile at row " << row + 1 << ", column " << col + 1 << " with its neighbour." << endl;
                                moveDone = true;
                            }
                        }
                    }
                }
                else {
                    cout << RED << "Unknown command. Type HELP for the command list." << endl << RESET;
                }

                if (!moveDone)
                    continue;

                movesLeft--;
                movesUsed++;
                stage = 0;

                while (stage < MAX_STAGES) {
                    for (row = 0; row < ROWS; row++)
                        for (col = 0; col < COLS; col++)
                            powered[row][col] = false;

                    for (row = 0; row < ROWS; row++)
                        for (col = 0; col < COLS; col++)
                            if (type[row][col] == SOURCE)
                                powered[row][col] = true;

                    bool changed = true;
                    while (changed) {
                        changed = false;

                        for (row = 0; row < ROWS; row++) {
                            for (col = 0; col < COLS; col++) {
                                if (powered[row][col]) {
                                    for (direction = 0; direction < DIRS; direction++) {
                                        nextRow = row + DR[direction];
                                        nextCol = col + DC[direction];

                                        if (nextRow >= 0 && nextRow < ROWS &&
                                            nextCol >= 0 && nextCol < COLS &&
                                            !powered[nextRow][nextCol] &&
                                            BASE_OPEN[type[row][col]]
                                            [(direction - rotation[row][col] + 4) % 4] &&
                                            BASE_OPEN[type[nextRow][nextCol]]
                                            [((direction + 2) % 4 -
                                                rotation[nextRow][nextCol] + 4) % 4]) {
                                            powered[nextRow][nextCol] = true;
                                            changed = true;
                                        }
                                    }
                                }
                            }
                        }
                    }

                    poweredTiles = 0;
                    poweredBatteries = 0;

                    for (row = 0; row < ROWS; row++)
                        for (col = 0; col < COLS; col++)
                            if (powered[row][col]) {
                                if (type[row][col] == BATTERY)
                                    poweredBatteries++;
                                else if (type[row][col] != SOURCE)
                                    poweredTiles++;
                            }

                    if (poweredBatteries == 0)
                        break;

                    stage++;
                    multiplier = stage;
                    if (multiplier > MAX_MULTIPLIER)
                        multiplier = MAX_MULTIPLIER;

                    points = poweredTiles * TILE_POINTS * multiplier
                        + poweredBatteries * BATTERY_POINTS;
                    score += points;

                    if (stage == 1)
                        cout << GREEN << endl << "CIRCUIT! ";
                    else
                        cout << PURPLE << endl << "CASCADE! ";

                    cout << "Stage " << stage
                        << ": " << poweredTiles << " wires x " << TILE_POINTS
                        << " x " << multiplier << " + "
                        << poweredBatteries << " batteries x " << BATTERY_POINTS
                        << " = " << points << " points." << endl << RESET;


                    for (row = 0; row < ROWS; row++) {
                        for (col = 0; col < COLS; col++) {
                            if (powered[row][col] &&
                                type[row][col] != SOURCE &&
                                type[row][col] != BATTERY) {
                                int randomTile = rand() % 100;

                                if (randomTile < 30)
                                    type[row][col] = STRAIGHT;
                                else if (randomTile < 65)
                                    type[row][col] = CORNER;
                                else if (randomTile < 90)
                                    type[row][col] = TJUNCTION;
                                else
                                    type[row][col] = CROSS;

                                rotation[row][col] = rand() % 4;
                                if (type[row][col] == CROSS)
                                    rotation[row][col] = 0;
                            }
                        }
                    }

                }

                if (stage == 0)
                    cout << WHITE << "No circuit yet." << endl << RESET;

                if (stage > bestStage)
                    bestStage = stage;

                if (stage >= 2)
                    cascadeMoves++;

                if (score >= target) {
                    bonus = movesLeft * BONUS_PER_MOVE;
                    score += bonus;
                    result = 1;
                    levelOver = true;
                }
                else if (movesLeft == 0) {
                    result = 2;
                    levelOver = true;
                }
            }

            cout << endl << SEPARATOR << endl;

            if (result == 1) {
                cout << GREEN << "  * * *LEVEL COMPLETE!* * *" << endl << RESET;
                cout << "Score before bonus : " << score - bonus << endl;
                cout << "Bonus              : " << movesLeft << " moves x "
                    << BONUS_PER_MOVE << " = " << bonus << endl;
                cout << "Final score        : " << score << endl;
                cout << "Moves used         : " << movesUsed << endl;
                cout << "Best stage         : " << bestStage << endl;
                cout << "Cascade moves      : " << cascadeMoves << endl;

                int insertAt = highScoreCount;

                for (i = 0; i < highScoreCount; i++) {
                    if (score > highScores[i]) {
                        insertAt = i;
                        break;
                    }
                }

                if (insertAt < MAX_HIGH_SCORES) {
                    int last = highScoreCount;
                    if (last >= MAX_HIGH_SCORES)
                        last = MAX_HIGH_SCORES - 1;

                    for (i = last; i > insertAt; i--) {
                        strcpy(highScoreNames[i], highScoreNames[i - 1]);
                        highScores[i] = highScores[i - 1];
                        highScoreLevels[i] = highScoreLevels[i - 1];
                    }

                    strcpy(highScoreNames[insertAt], playerName);
                    highScores[insertAt] = score;
                    highScoreLevels[insertAt] = level + 1;

                    if (highScoreCount < MAX_HIGH_SCORES)
                        highScoreCount++;

                    cout << GREEN << "New high score! Rank " << insertAt + 1 << "." << endl << RESET;
                }
                else
                    cout << RED << "Not high enough for the high-score table." << endl << RESET;
            }
            else if (result == 2) {
                cout << RED << "* * *OUT OF MOVES* * *" << endl << RESET;
                cout << "Final score : " << score << endl;
                cout << "Target      : " << target << endl;
                cout << "Better luck next time!" << endl;
            }
            else if (result == 3) {
                cout << RED << "Level quit. Your score was not saved." << endl << RESET;
            }
            cout << SEPARATOR << endl;
        }
        else {
            cout << RED << "Please choose 0, 1, 2 or 3." << endl << RESET;
        }
    }
    system("PAUSE");
    return 0;
}