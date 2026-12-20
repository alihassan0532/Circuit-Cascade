#define _CRT_SECURE_NO_WARNINGS

// ============================================================================
//  Name        : <Ali Hassan>
//  Roll number : <26F-0532>
//  Phase       : 3  (functions and files)
//  Description : CIRCUIT CASCADE - an 8 x 8 wire puzzle. Same game as
//                Phase 2, but every job is a function and the high scores
//                are kept in the file highscores.txt.
// ============================================================================

#include <iostream>
#include <iomanip>
#include <fstream>
#include <cstring>
#include <cstdlib>
#include <ctime>
using namespace std;

// ===== STARTER DATA (constants, tables) =====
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

// ===== EXTRA CONSTANTS (Phase 3) =====
const char HIGHSCORE_FILE[] = "highscores.txt";

const int LEVEL_WON = 1;
const int LEVEL_LOST = 2;
const int LEVEL_QUIT = 3;

const int CMD_FREE = 0;
const int CMD_MOVE = 1;
const int CMD_QUIT = 2;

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


bool readLine(char line[]);
void trimSpaces(char text[]);
int splitTokens(const char line[], char tokens[][TOKEN_SIZE]);
void toUpperText(char text[]);
bool parseInt(const char text[], int &value);
bool isValidName(const char name[]);
bool readPlayerName(char name[]);
int readMenuChoice(int low, int high);
int parseDirection(const char token[]);


bool isInside(int r, int c);
bool opensToward(int type, int rot, int dir);
bool isConnected(const int type[][COLS], const int rot[][COLS], int r, int c, int dir);
void randomTile(int &type, int &rot);
void copyBoard(const int srcType[][COLS], const int srcRot[][COLS],
    int dstType[][COLS], int dstRot[][COLS]);
void fillLevelBoard(int level, int type[][COLS], int rot[][COLS]);
void loadTestBoard(int index, int type[][COLS], int rot[][COLS]);
void startLevel(int level, int type[][COLS], int rot[][COLS]);
int findNetwork(const int type[][COLS], const int rot[][COLS],
    bool powered[][COLS], int &batteries);


bool isIdentical(const int type[][COLS], const int rot[][COLS], int r1, int c1, int r2, int c2);
bool checkRotate(const int type[][COLS], int r, int c, char message[]);
bool checkSwap(const int type[][COLS], const int rot[][COLS], int r, int c, int dir, char message[]);
void doRotate(int rot[][COLS], int r, int c);
void doSwap(int type[][COLS], int rot[][COLS], int r, int c, int dir);
void replacePoweredTiles(int type[][COLS], int rot[][COLS], const bool powered[][COLS]);
int resolveCascades(int type[][COLS], int rot[][COLS], int &score, int &bestStage);
void appendNumber(char text[], int number);
void appendMove(char text[], int kind, int r, int c);
bool findHint(const int type[][COLS], const int rot[][COLS], char message[]);

void showTitle();
void showMainMenu();
void showLevelMenu();
void showHowToPlay();
void showHelp();
void showColumnNumbers();
void displayHeader(int level, const char name[], int movesLeft, int score, int target, int hintsLeft);
int getArmState(const int type[][COLS], const int rot[][COLS], const bool powered[][COLS],
    int r, int c, int dir);
void printArm(int state, const char shape[], const char blank[]);
void printCentre(const int type[][COLS], const int rot[][COLS], const bool powered[][COLS],
    int r, int c);
void printCellLine(const int type[][COLS], const int rot[][COLS], const bool powered[][COLS],
    int r, int c, int textLine);
void displayBoard(const int type[][COLS], const int rot[][COLS]);
void displayScreen(int level, const char name[], int movesLeft, int score, int target,
    int hintsLeft, const int type[][COLS], const int rot[][COLS]);
void showLevelSummary(int result, int score, int bonus, int movesLeft, int movesUsed,
    int bestStage, int cascadeMoves, int target);


bool addHighScore(char names[][NAME_SIZE], int scores[], int levels[], int &count,
    const char name[], int score, int level, int &rank);
void showHighScores(const char names[][NAME_SIZE], const int scores[], const int levels[], int count);
bool loadHighScores(char names[][NAME_SIZE], int scores[], int levels[], int &count);
void saveHighScores(const char names[][NAME_SIZE], const int scores[], const int levels[], int count);


void useHint(const int type[][COLS], const int rot[][COLS], int &hintsLeft);
bool confirmQuit();
bool tryRotate(int type[][COLS], int rot[][COLS], const char tokens[][TOKEN_SIZE], int count);
bool trySwap(int type[][COLS], int rot[][COLS], const char tokens[][TOKEN_SIZE], int count);
int processCommand(int type[][COLS], int rot[][COLS], int &hintsLeft);
int playLevel(int level, const char name[], int &finalScore);
void playAndRecord(int level, const char name[], char names[][NAME_SIZE], int scores[],
    int levels[], int &count);
void runLevelMenu(const char name[], char names[][NAME_SIZE], int scores[], int levels[], int &count);
void runMainMenu(const char name[], char names[][NAME_SIZE], int scores[], int levels[], int &count);

int main() {
    char playerName[NAME_SIZE];
    char highNames[MAX_SCORES][NAME_SIZE];
    int highScores[MAX_SCORES] = { 0 };
    int highLevels[MAX_SCORES] = { 0 };
    int highCount = 0;

    srand((unsigned int)time(0));

    showTitle();
    loadHighScores(highNames, highScores, highLevels, highCount);

    if (readPlayerName(playerName))
        runMainMenu(playerName, highNames, highScores, highLevels, highCount);

    system("PAUSE");
    return 0;
}


bool readLine(char line[]) {
    cin.getline(line, LINE_SIZE);
    if (cin.fail()) {
        if (cin.eof()) {
            line[0] = '\0';
            return false;
        }
        cin.clear();
        cin.ignore(10000, '\n');
    }
    return true;
}

void trimSpaces(char text[]) {
    int start = 0;
    while (text[start] == ' ')
        start++;

    int end = (int)strlen(text);
    while (end > start && text[end - 1] == ' ')
        end--;

    int k = 0;
    for (int i = start; i < end; i++) {
        text[k] = text[i];
        k++;
    }
    text[k] = '\0';
}


int splitTokens(const char line[], char tokens[][TOKEN_SIZE]) {
    int count = 0;
    int i = 0;

    while (line[i] != '\0' && count < MAX_TOKENS) {
        while (line[i] == ' ' || line[i] == '\t')
            i++;
        if (line[i] == '\0')
            break;

        int k = 0;
        while (line[i] != '\0' && line[i] != ' ' && line[i] != '\t') {
            if (k < TOKEN_SIZE - 1) {
                tokens[count][k] = line[i];
                k++;
            }
            i++;
        }
        tokens[count][k] = '\0';
        count++;
    }
    return count;
}


void toUpperText(char text[]) {
    for (int i = 0; text[i] != '\0'; i++)
        if (text[i] >= 'a' && text[i] <= 'z')
            text[i] = (char)(text[i] - 'a' + 'A');
}

bool parseInt(const char text[], int &value) {
    if (text[0] == '\0')
        return false;

    value = 0;
    for (int i = 0; text[i] != '\0'; i++) {
        if (text[i] < '0' || text[i] > '9')
            return false;
        if (value <= 100000)
            value = value * 10 + (text[i] - '0');
    }
    return true;
}


bool isValidName(const char name[]) {
    int length = (int)strlen(name);
    if (length < 1 || length > NAME_SIZE - 1)
        return false;

    bool hasLetter = false;
    for (int i = 0; name[i] != '\0'; i++) {
        char ch = name[i];
        bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = (ch >= '0' && ch <= '9');

        if (letter)
            hasLetter = true;
        else if (!digit && ch != ' ')
            return false;
    }
    return hasLetter;
}


bool readPlayerName(char name[]) {
    char line[LINE_SIZE];

    while (true) {
        cout << "Enter your name: ";
        if (!readLine(line))
            return false;

        trimSpaces(line);
        if (isValidName(line)) {
            strcpy(name, line);
            cout << "Welcome, " << name << "!" << endl;
            return true;
        }
        cout << "Invalid name. Use 1 to 20 letters, digits or spaces, with at least one letter." << endl;
    }
}

int readMenuChoice(int low, int high) {
    char line[LINE_SIZE];
    char tokens[MAX_TOKENS][TOKEN_SIZE];
    int choice = 0;

    while (true) {
        cout << "Choice: ";
        if (!readLine(line))
            return -1;

        int count = splitTokens(line, tokens);
        if (count != 1 || !parseInt(tokens[0], choice))
            cout << "Please type a number." << endl;
        else if (choice < low || choice > high)
            cout << "Please choose a number from " << low << " to " << high << "." << endl;
        else
            return choice;
    }
}

int parseDirection(const char token[]) {
    if (strcmp(token, "U") == 0 || strcmp(token, "UP") == 0)
        return UP;
    if (strcmp(token, "R") == 0 || strcmp(token, "RIGHT") == 0)
        return RIGHT;
    if (strcmp(token, "D") == 0 || strcmp(token, "DOWN") == 0)
        return DOWN;
    if (strcmp(token, "L") == 0 || strcmp(token, "LEFT") == 0)
        return LEFT;
    return -1;
}


bool isInside(int r, int c) {
    return r >= 0 && r < ROWS && c >= 0 && c < COLS;
}

bool opensToward(int type, int rot, int dir) {
    return BASE_OPEN[type][(dir - rot + 4) % 4];
}


bool isConnected(const int type[][COLS], const int rot[][COLS], int r, int c, int dir) {
    int nextRow = r + ROW_STEP[dir];
    int nextCol = c + COL_STEP[dir];

    if (!isInside(nextRow, nextCol))
        return false;
    if (!opensToward(type[r][c], rot[r][c], dir))
        return false;
    return opensToward(type[nextRow][nextCol], rot[nextRow][nextCol], (dir + 2) % 4);
}


void randomTile(int &type, int &rot) {
    int pick = rand() % 100;

    if (pick < GEN_WEIGHT[0])
        type = STRAIGHT;
    else if (pick < GEN_WEIGHT[0] + GEN_WEIGHT[1])
        type = CORNER;
    else if (pick < GEN_WEIGHT[0] + GEN_WEIGHT[1] + GEN_WEIGHT[2])
        type = TEE;
    else
        type = CROSS;

    rot = rand() % 4;
    if (type == CROSS)
        rot = 0;
}

void copyBoard(const int srcType[][COLS], const int srcRot[][COLS],
    int dstType[][COLS], int dstRot[][COLS]) {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            dstType[r][c] = srcType[r][c];
            dstRot[r][c] = srcRot[r][c];
        }
    }
}


void fillLevelBoard(int level, int type[][COLS], int rot[][COLS]) {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            char symbol = LEVEL_LAYOUT[level][r][c];

            if (symbol == 'S') {
                type[r][c] = SOURCE;
                rot[r][c] = 0;
            }
            else if (symbol == 'B') {
                type[r][c] = BATTERY;
                rot[r][c] = 0;
            }
            else
                randomTile(type[r][c], rot[r][c]);
        }
    }
}

void loadTestBoard(int index, int type[][COLS], int rot[][COLS]) {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            char letter = TEST_BOARD[index][r][2 * c];
            char digit = TEST_BOARD[index][r][2 * c + 1];

            type[r][c] = STRAIGHT;
            for (int t = 0; t < TILE_TYPES; t++)
                if (TILE_CODE[t] == letter)
                    type[r][c] = t;
            rot[r][c] = digit - '0';
        }
    }
}


void startLevel(int level, int type[][COLS], int rot[][COLS]) {
    bool powered[ROWS][COLS];
    int batteries = 0;
    int tries = 0;
    bool hasCircuit = true;

    if (DEV_TEST >= 1 && DEV_TEST <= 4) {
        loadTestBoard(DEV_TEST - 1, type, rot);
        return;
    }

    while (hasCircuit && tries < START_TRIES) {
        tries++;
        fillLevelBoard(level, type, rot);
        findNetwork(type, rot, powered, batteries);
        hasCircuit = (batteries > 0);
    }
}


int findNetwork(const int type[][COLS], const int rot[][COLS],
    bool powered[][COLS], int &batteries) {
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            powered[r][c] = (type[r][c] == SOURCE);

    bool changed = true;
    while (changed) {
        changed = false;

        for (int r = 0; r < ROWS; r++) {
            for (int c = 0; c < COLS; c++) {
                if (!powered[r][c])
                    continue;

                for (int d = 0; d < DIRS; d++) {
                    if (isConnected(type, rot, r, c, d)) {
                        int nextRow = r + ROW_STEP[d];
                        int nextCol = c + COL_STEP[d];

                        if (!powered[nextRow][nextCol]) {
                            powered[nextRow][nextCol] = true;
                            changed = true;
                        }
                    }
                }
            }
        }
    }

    int tiles = 0;
    batteries = 0;
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            if (powered[r][c]) {
                if (type[r][c] == BATTERY)
                    batteries++;
                else if (type[r][c] != SOURCE)
                    tiles++;
            }
        }
    }
    return tiles;
}


bool isIdentical(const int type[][COLS], const int rot[][COLS], int r1, int c1, int r2, int c2) {
    for (int d = 0; d < DIRS; d++)
        if (opensToward(type[r1][c1], rot[r1][c1], d) != opensToward(type[r2][c2], rot[r2][c2], d))
            return false;
    return true;
}

bool checkRotate(const int type[][COLS], int r, int c, char message[]) {
    message[0] = '\0';

    if (!isInside(r, c)) {
        strcpy(message, "Row and column must be 1 to 8.");
        return false;
    }
    if (type[r][c] == SOURCE || type[r][c] == BATTERY) {
        strcpy(message, "Fixed tiles S and B cannot be rotated.");
        return false;
    }
    if (type[r][c] == CROSS) {
        strcpy(message, "A cross tile cannot be rotated.");
        return false;
    }
    return true;
}


bool checkSwap(const int type[][COLS], const int rot[][COLS], int r, int c, int dir, char message[]) {
    int nextRow = r + ROW_STEP[dir];
    int nextCol = c + COL_STEP[dir];
    message[0] = '\0';

    if (!isInside(r, c) || !isInside(nextRow, nextCol)) {
        strcpy(message, "Both tiles must be on the board.");
        return false;
    }
    if (type[r][c] == SOURCE || type[r][c] == BATTERY ||
        type[nextRow][nextCol] == SOURCE || type[nextRow][nextCol] == BATTERY) {
        strcpy(message, "Fixed tiles S and B cannot be swapped.");
        return false;
    }
    if (isIdentical(type, rot, r, c, nextRow, nextCol)) {
        strcpy(message, "The two tiles are identical.");
        return false;
    }
    return true;
}


void doRotate(int rot[][COLS], int r, int c) {
    rot[r][c] = (rot[r][c] + 1) % 4;
}


void doSwap(int type[][COLS], int rot[][COLS], int r, int c, int dir) {
    int nextRow = r + ROW_STEP[dir];
    int nextCol = c + COL_STEP[dir];

    int saveType = type[r][c];
    int saveRotation = rot[r][c];

    type[r][c] = type[nextRow][nextCol];
    rot[r][c] = rot[nextRow][nextCol];

    type[nextRow][nextCol] = saveType;
    rot[nextRow][nextCol] = saveRotation;
}

void replacePoweredTiles(int type[][COLS], int rot[][COLS], const bool powered[][COLS]) {
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            if (powered[r][c] && type[r][c] != SOURCE && type[r][c] != BATTERY)
                randomTile(type[r][c], rot[r][c]);
}


int resolveCascades(int type[][COLS], int rot[][COLS], int &score, int &bestStage) {
    bool powered[ROWS][COLS];
    int stage = 0;
    int tiles = 0, batteries = 0;
    int multiplier = 0, points = 0;

    while (stage < MAX_STAGES) {
        tiles = findNetwork(type, rot, powered, batteries);
        if (batteries == 0)
            break;

        stage++;
        multiplier = stage;
        if (multiplier > MAX_MULTIPLIER)
            multiplier = MAX_MULTIPLIER;

        points = tiles * POINTS_PER_TILE * multiplier + batteries * POINTS_BATTERY;
        score += points;

        if (stage == 1)
            cout << GREEN << endl << "CIRCUIT! ";
        else
            cout << PURPLE << endl << "CASCADE! ";

        cout << "Stage " << stage
            << ": " << tiles << " wires x " << POINTS_PER_TILE
            << " x " << multiplier << " + "
            << batteries << " batteries x " << POINTS_BATTERY
            << " = " << points << " points." << endl << RESET;

        replacePoweredTiles(type, rot, powered);
    }

    if (stage > bestStage)
        bestStage = stage;
    return stage;
}

void appendNumber(char text[], int number) {
    char digits[12];
    int count = 0;

    if (number == 0) {
        digits[count] = '0';
        count++;
    }
    while (number > 0) {
        digits[count] = (char)('0' + number % 10);
        count++;
        number = number / 10;
    }

    int length = (int)strlen(text);
    while (count > 0) {
        count--;
        text[length] = digits[count];
        length++;
    }
    text[length] = '\0';
}


void appendMove(char text[], int kind, int r, int c) {
    if (kind == 0)
        strcat(text, "R ");
    else
        strcat(text, "S ");

    appendNumber(text, r + 1);
    strcat(text, " ");
    appendNumber(text, c + 1);

    if (kind == 1)
        strcat(text, " R");
    else if (kind == 2)
        strcat(text, " D");
}


bool findHint(const int type[][COLS], const int rot[][COLS], char message[]) {
    int tType[ROWS][COLS], tRot[ROWS][COLS];
    bool tPowered[ROWS][COLS];
    char note[LINE_SIZE];
    int batteries = 0;

    int bestTiles = findNetwork(type, rot, tPowered, batteries);
    int bestRow = -1, bestCol = -1, bestKind = -1;

    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            for (int kind = 0; kind < 3; kind++) {
                bool legal = false;
                int swapDir = (kind == 1) ? RIGHT : DOWN;

                if (kind == 0)
                    legal = checkRotate(type, r, c, note);
                else
                    legal = checkSwap(type, rot, r, c, swapDir, note);
                if (!legal)
                    continue;

                copyBoard(type, rot, tType, tRot);
                if (kind == 0)
                    doRotate(tRot, r, c);
                else
                    doSwap(tType, tRot, r, c, swapDir);

                int tiles = findNetwork(tType, tRot, tPowered, batteries);

                if (batteries > 0) {
                    strcpy(message, "Hint: ");
                    appendMove(message, kind, r, c);
                    strcat(message, " completes a circuit.");
                    return true;
                }
                if (tiles > bestTiles) {
                    bestTiles = tiles;
                    bestRow = r;
                    bestCol = c;
                    bestKind = kind;
                }
            }
        }
    }

    if (bestRow >= 0) {
        strcpy(message, "Hint: ");
        appendMove(message, bestKind, bestRow, bestCol);
        strcat(message, " grows the powered network to ");
        appendNumber(message, bestTiles);
        strcat(message, " tiles.");
        return true;
    }

    strcpy(message, "Hint: No single move improves the network. Try building toward a battery.");
    return false;
}


void showTitle() {
    cout << SEPARATOR << endl;
    cout << YELLOW << "    C I R C U I T   C A S C A D E" << endl << RESET;
    cout << "    Connect the source to batteries. Trigger cascades!" << endl;
    cout << SEPARATOR << endl;
}


void showMainMenu() {
    cout << endl << "MAIN MENU" << endl;
    cout << "  1  Play a level" << endl;
    cout << "  2  How to play" << endl;
    cout << "  3  High scores" << endl;
    cout << "  0  Exit" << endl;
}

void showLevelMenu() {
    cout << endl << "CHOOSE A LEVEL" << endl;
    for (int i = 0; i < LEVELS; i++) {
        cout << "  " << i + 1 << "  " << left << setw(13) << LEVEL_NAME[i] << right
            << "moves " << setw(2) << LEVEL_MOVES[i]
            << "   target " << setw(4) << LEVEL_TARGET[i]
            << "   hints " << LEVEL_HINTS[i] << endl;
    }
    cout << "  0  Back" << endl;
}


void showHowToPlay() {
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


void showHelp() {
    cout << BLUE << "R row col          Rotate clockwise." << endl;
    cout << "S row col U/D/L/R  Swap with a neighbour." << endl;
    cout << "H                  Hint (free, limited)." << endl;
    cout << "Q                  Quit the level." << endl << RESET;
}


void showColumnNumbers() {
    cout << "     ";
    for (int c = 0; c < COLS; c++)
        cout << CYAN << "  " << c + 1 << "  " << RESET;
    cout << endl;
}


void displayHeader(int level, const char name[], int movesLeft, int score, int target, int hintsLeft) {
    cout << endl << SEPARATOR << endl;
    cout << WHITE << "LEVEL " << level + 1 << ": " << left << setw(20)
        << LEVEL_NAME[level] << right << RESET << "Player: " << name << endl;
    cout << "Moves left: " << movesLeft << "/" << LEVEL_MOVES[level]
        << "    Score: " << YELLOW << score << " / " << target << RESET
        << "    Hints: " << hintsLeft << endl;
    cout << SEPARATOR << endl << endl;
}

int getArmState(const int type[][COLS], const int rot[][COLS], const bool powered[][COLS],
    int r, int c, int dir) {
    if (!opensToward(type[r][c], rot[r][c], dir))
        return 0;

    bool linked = isConnected(type, rot, r, c, dir);

    if (powered[r][c]) {
        if (linked)
            return 3;
        return 4;
    }
    if (linked)
        return 2;
    return 1;
}


void printArm(int state, const char shape[], const char blank[]) {
    if (state == 0) {
        cout << blank;
        return;
    }

    if (state == 3)
        cout << YELLOW;
    else if (state == 4)
        cout << RED;
    else if (state == 2)
        cout << WHITE;
    else
        cout << GREY;

    cout << shape << RESET;
}

void printCentre(const int type[][COLS], const int rot[][COLS], const bool powered[][COLS],
    int r, int c) {
    char centre = '+';

    if (type[r][c] == SOURCE) {
        centre = 'S';
        cout << PURPLE;
    }
    else if (type[r][c] == BATTERY) {
        centre = 'B';
        if (powered[r][c])
            cout << GREEN;
        else
            cout << BLUE;
    }
    else if (powered[r][c]) {
        centre = '*';
        cout << YELLOW;
    }
    else {
        if (type[r][c] == STRAIGHT)
            centre = (rot[r][c] % 2 == 0) ? '|' : '-';
        cout << WHITE;
    }
    cout << centre << RESET;
}

void printCellLine(const int type[][COLS], const int rot[][COLS], const bool powered[][COLS],
    int r, int c, int textLine) {
    if (textLine == 1) {
        printArm(getArmState(type, rot, powered, r, c, LEFT), "--", "  ");
        printCentre(type, rot, powered, r, c);
        printArm(getArmState(type, rot, powered, r, c, RIGHT), "--", "  ");
    }
    else {
        int dir = (textLine == 0) ? UP : DOWN;
        printArm(getArmState(type, rot, powered, r, c, dir), "  |  ", "     ");
    }
}

void displayBoard(const int type[][COLS], const int rot[][COLS]) {
    bool powered[ROWS][COLS];
    int batteries = 0;

    findNetwork(type, rot, powered, batteries);

    showColumnNumbers();
    for (int r = 0; r < ROWS; r++) {
        for (int textLine = 0; textLine < 3; textLine++) {
            if (textLine == 1)
                cout << CYAN << right << setw(3) << r + 1 << "  " << RESET;
            else
                cout << "     ";

            for (int c = 0; c < COLS; c++)
                printCellLine(type, rot, powered, r, c, textLine);

            if (textLine == 1)
                cout << " " << CYAN << r + 1 << RESET;
            cout << endl;
        }
    }
    showColumnNumbers();
    cout << endl;
}

void displayScreen(int level, const char name[], int movesLeft, int score, int target,
    int hintsLeft, const int type[][COLS], const int rot[][COLS]) {
    displayHeader(level, name, movesLeft, score, target, hintsLeft);
    displayBoard(type, rot);

    cout << WHITE << "OK. Build a path from S to a battery B." << RESET << endl;
    cout << endl << "Commands: R row col | S row col U/D/L/R | H = hint | HELP | Q = quit" << endl;
    cout << "> ";
}

void showLevelSummary(int result, int score, int bonus, int movesLeft, int movesUsed,
    int bestStage, int cascadeMoves, int target) {
    cout << endl << SEPARATOR << endl;

    if (result == LEVEL_WON) {
        cout << GREEN << "  * * *LEVEL COMPLETE!* * *" << endl << RESET;
        cout << "Score before bonus : " << score - bonus << endl;
        cout << "Bonus              : " << movesLeft << " moves x "
            << BONUS_PER_MOVE << " = " << bonus << endl;
        cout << "Final score        : " << score << endl;
        cout << "Moves used         : " << movesUsed << endl;
        cout << "Best stage         : " << bestStage << endl;
        cout << "Cascade moves      : " << cascadeMoves << endl;
    }
    else if (result == LEVEL_LOST) {
        cout << RED << "* * *OUT OF MOVES* * *" << endl << RESET;
        cout << "Final score : " << score << endl;
        cout << "Target      : " << target << endl;
        cout << "Better luck next time!" << endl;
    }
    else {
        cout << RED << "Level quit. Your score was not saved." << endl << RESET;
    }
}


bool addHighScore(char names[][NAME_SIZE], int scores[], int levels[], int &count,
    const char name[], int score, int level, int &rank) {
    int insertAt = count;
    rank = 0;

    for (int i = 0; i < count; i++) {
        if (score > scores[i]) {
            insertAt = i;
            break;
        }
    }

    if (insertAt >= MAX_SCORES)
        return false;

    int last = count;
    if (last >= MAX_SCORES)
        last = MAX_SCORES - 1;

    for (int i = last; i > insertAt; i--) {
        strcpy(names[i], names[i - 1]);
        scores[i] = scores[i - 1];
        levels[i] = levels[i - 1];
    }

    strcpy(names[insertAt], name);
    scores[insertAt] = score;
    levels[insertAt] = level;

    if (count < MAX_SCORES)
        count++;

    rank = insertAt + 1;
    return true;
}

void showHighScores(const char names[][NAME_SIZE], const int scores[], const int levels[], int count) {
    cout << endl << "HIGH SCORES" << endl;

    if (count == 0) {
        cout << "No levels completed yet." << endl;
        return;
    }

    cout << left << setw(7) << "Rank" << setw(22) << "Name"
        << setw(9) << "Score" << "Level" << endl;

    for (int i = 0; i < count; i++) {
        cout << left << setw(7) << i + 1
            << setw(22) << names[i]
            << setw(9) << scores[i]
            << levels[i] << endl;
    }
    cout << right;
}

bool loadHighScores(char names[][NAME_SIZE], int scores[], int levels[], int &count) {
    char tempNames[MAX_SCORES][NAME_SIZE];
    int tempScores[MAX_SCORES];
    int tempLevels[MAX_SCORES];
    int number = 0;
    bool fileOk = true;
    int rank = 0;

    count = 0;

    ifstream in(HIGHSCORE_FILE);
    if (!in)
        return true;

    in >> number;
    if (in.fail() || number < 0 || number > MAX_SCORES)
        fileOk = false;
    else
        in.ignore(1000, '\n');

    for (int i = 0; fileOk && i < number; i++) {
        in.getline(tempNames[i], NAME_SIZE);
        if (in.fail() || !isValidName(tempNames[i])) {
            fileOk = false;
        }
        else {
            in >> tempScores[i] >> tempLevels[i];
            if (in.fail() || tempScores[i] < 0 || tempLevels[i] < 1 || tempLevels[i] > LEVELS)
                fileOk = false;
            else
                in.ignore(1000, '\n');
        }
    }

    if (!fileOk) {
        cout << "Warning: highscores.txt is damaged. Starting with an empty high-score table." << endl;
        return false;
    }

    for (int i = 0; i < number; i++)
        addHighScore(names, scores, levels, count, tempNames[i], tempScores[i], tempLevels[i], rank);
    return true;
}


void saveHighScores(const char names[][NAME_SIZE], const int scores[], const int levels[], int count) {
    ofstream out(HIGHSCORE_FILE);
    if (!out)
        return;

    out << count << "\n";
    for (int i = 0; i < count; i++) {
        out << names[i] << "\n";
        out << scores[i] << " " << levels[i] << "\n";
    }
}


void useHint(const int type[][COLS], const int rot[][COLS], int &hintsLeft) {
    char message[LINE_SIZE];

    if (hintsLeft == 0) {
        cout << RED << "No hints left in this level." << endl << RESET;
        return;
    }

    hintsLeft--;
    if (findHint(type, rot, message))
        cout << message << endl;
    else
        cout << RED << message << endl << RESET;
}


bool confirmQuit() {
    char answer[LINE_SIZE];

    cout << YELLOW << "Quit this level? Your score will not be saved. (Y/N): " << RESET;
    if (!readLine(answer))
        return true;

    toUpperText(answer);
    if (strcmp(answer, "Y") == 0 || strcmp(answer, "YES") == 0)
        return true;

    cout << "OK. Back to the game." << endl;
    return false;
}

bool tryRotate(int type[][COLS], int rot[][COLS], const char tokens[][TOKEN_SIZE], int count) {
    int row = 0, col = 0;
    char message[LINE_SIZE];

    if (count != 3 || !parseInt(tokens[1], row) || !parseInt(tokens[2], col)) {
        cout << RED << "Usage: R row col" << endl << RESET;
        return false;
    }

    row--;
    col--;
    if (!checkRotate(type, row, col, message)) {
        cout << RED << message << endl << RESET;
        return false;
    }

    doRotate(rot, row, col);
    cout << "OK. Rotated the tile at row " << row + 1 << ", column " << col + 1 << "." << endl;
    return true;
}

bool trySwap(int type[][COLS], int rot[][COLS], const char tokens[][TOKEN_SIZE], int count) {
    int row = 0, col = 0, direction = -1;
    char message[LINE_SIZE];

    if (count == 4)
        direction = parseDirection(tokens[3]);

    if (count != 4 || !parseInt(tokens[1], row) || !parseInt(tokens[2], col) || direction == -1) {
        cout << RED << "Usage: S row col U/D/L/R" << endl << RESET;
        return false;
    }

    row--;
    col--;
    if (!checkSwap(type, rot, row, col, direction, message)) {
        cout << RED << message << endl << RESET;
        return false;
    }

    doSwap(type, rot, row, col, direction);
    cout << "OK. Swapped the tile at row " << row + 1 << ", column " << col + 1
        << " with its neighbour." << endl;
    return true;
}


int processCommand(int type[][COLS], int rot[][COLS], int &hintsLeft) {
    char line[LINE_SIZE];
    char tokens[MAX_TOKENS][TOKEN_SIZE];

    if (!readLine(line))
        return CMD_QUIT;

    int count = splitTokens(line, tokens);
    for (int i = 0; i < count; i++)
        toUpperText(tokens[i]);

    if (count == 0) {
        cout << RED << "Type a command. HELP shows the list." << endl << RESET;
        return CMD_FREE;
    }

    if (strcmp(tokens[0], "HELP") == 0) {
        showHelp();
    }
    else if (strcmp(tokens[0], "H") == 0 || strcmp(tokens[0], "HINT") == 0) {
        useHint(type, rot, hintsLeft);
    }
    else if (strcmp(tokens[0], "Q") == 0 || strcmp(tokens[0], "QUIT") == 0) {
        if (confirmQuit())
            return CMD_QUIT;
    }
    else if (strcmp(tokens[0], "R") == 0 || strcmp(tokens[0], "ROTATE") == 0) {
        if (tryRotate(type, rot, tokens, count))
            return CMD_MOVE;
    }
    else if (strcmp(tokens[0], "S") == 0 || strcmp(tokens[0], "SWAP") == 0) {
        if (trySwap(type, rot, tokens, count))
            return CMD_MOVE;
    }
    else {
        cout << RED << "Unknown command. Type HELP for the command list." << endl << RESET;
    }
    return CMD_FREE;
}


int playLevel(int level, const char name[], int &finalScore) {
    int type[ROWS][COLS], rot[ROWS][COLS];
    int movesLeft = LEVEL_MOVES[level];
    int target = LEVEL_TARGET[level];
    int hintsLeft = LEVEL_HINTS[level];
    int score = 0, movesUsed = 0, bestStage = 0, cascadeMoves = 0, bonus = 0;
    int result = 0;
    bool levelOver = false;

    startLevel(level, type, rot);

    while (!levelOver) {
        displayScreen(level, name, movesLeft, score, target, hintsLeft, type, rot);
        int command = processCommand(type, rot, hintsLeft);

        if (command == CMD_QUIT) {
            result = LEVEL_QUIT;
            levelOver = true;
        }
        else if (command == CMD_MOVE) {
            movesLeft--;
            movesUsed++;

            int stages = resolveCascades(type, rot, score, bestStage);
            if (stages == 0)
                cout << WHITE << "No circuit yet." << endl << RESET;
            if (stages >= 2)
                cascadeMoves++;

            if (score >= target) {
                bonus = movesLeft * BONUS_PER_MOVE;
                score += bonus;
                result = LEVEL_WON;
                levelOver = true;
            }
            else if (movesLeft == 0) {
                result = LEVEL_LOST;
                levelOver = true;
            }
        }
    }

    showLevelSummary(result, score, bonus, movesLeft, movesUsed, bestStage, cascadeMoves, target);
    finalScore = score;
    return result;
}


void playAndRecord(int level, const char name[], char names[][NAME_SIZE], int scores[],
    int levels[], int &count) {
    int finalScore = 0;
    int rank = 0;
    int result = playLevel(level, name, finalScore);

    if (result == LEVEL_WON) {
        if (addHighScore(names, scores, levels, count, name, finalScore, level + 1, rank)) {
            cout << GREEN << "New high score! Rank " << rank << "." << endl << RESET;
            saveHighScores(names, scores, levels, count);
        }
        else
            cout << RED << "Not high enough for the high-score table." << endl << RESET;
    }
    cout << SEPARATOR << endl;
}

void runLevelMenu(const char name[], char names[][NAME_SIZE], int scores[], int levels[], int &count) {
    showLevelMenu();
    int choice = readMenuChoice(0, LEVELS);

    if (choice >= 1)
        playAndRecord(choice - 1, name, names, scores, levels, count);
}

void runMainMenu(const char name[], char names[][NAME_SIZE], int scores[], int levels[], int &count) {
    bool exitGame = false;

    while (!exitGame) {
        showMainMenu();
        int choice = readMenuChoice(0, 3);

        if (choice == -1) {
            exitGame = true;
        }
        else if (choice == 0) {
            cout << "Goodbye, " << name << "!" << endl;
            exitGame = true;
        }
        else if (choice == 1)
            runLevelMenu(name, names, scores, levels, count);
        else if (choice == 2)
            showHowToPlay();
        else
            showHighScores(names, scores, levels, count);
    }
}
