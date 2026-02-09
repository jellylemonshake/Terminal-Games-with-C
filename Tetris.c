#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>
#include <windows.h>

#define WIDTH 10
#define HEIGHT 20

// Colors for console output - Windows console color codes
#define COLOR_BLACK      0
#define COLOR_BLUE       1
#define COLOR_GREEN      2
#define COLOR_CYAN       3
#define COLOR_RED        4
#define COLOR_MAGENTA    5
#define COLOR_YELLOW     6
#define COLOR_WHITE      7
#define NUM_COLORS       7  // Excluding black (0) which we'll use for empty cells

// Shapes for Tetrimino (simplified for example)
int shapes[7][4][4] = {
    {{1, 1, 1, 1}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}, // I
    {{1, 1, 0, 0}, {1, 1, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}, // O
    {{1, 1, 1, 0}, {0, 1, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}, // T
    {{1, 1, 0, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}, // S
    {{0, 1, 1, 0}, {1, 1, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}, // Z
    {{1, 1, 1, 0}, {1, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}, // L
    {{1, 1, 1, 0}, {0, 0, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}  // J
};

// Array to store random colors for each piece type
int pieceColors[7];

typedef struct {
    int x, y;
} Point;

typedef struct {
    int grid[HEIGHT][WIDTH];  // Now stores color index instead of just 0/1
    int currentShape[4][4];
    Point position;
    int currentShapeIndex;
    int currentColor;         // Added color for current piece
    int score;
} Tetris;

void setConsoleColor(int colorCode) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, colorCode);
}

void initializeColors() {
    // Create an array with all available colors
    int availableColors[NUM_COLORS];
    for (int i = 0; i < NUM_COLORS; i++) {
        availableColors[i] = i + 1;  // Colors 1-7 (avoid 0 which is empty)
    }
    
    // Shuffle the colors using Fisher-Yates algorithm
    for (int i = NUM_COLORS - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        // Swap availableColors[i] and availableColors[j]
        int temp = availableColors[i];
        availableColors[i] = availableColors[j];
        availableColors[j] = temp;
    }
    
    // Assign the shuffled colors to pieces
    for (int i = 0; i < 7; i++) {
        pieceColors[i] = availableColors[i % NUM_COLORS];
    }
}


void copyShape(int dest[4][4], int src[4][4]) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            dest[i][j] = src[i][j];
        }
    }
}

void copyShapeFromArray(int dest[4][4], int shapeIndex) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            dest[i][j] = shapes[shapeIndex][i][j];
        }
    }
}

void spawnNewPiece(Tetris *game) {
    game->currentShapeIndex = rand() % 7;
    game->position.x = WIDTH / 2 - 2;
    game->position.y = 0;
    game->currentColor = pieceColors[game->currentShapeIndex];  // Assign color based on piece type
    copyShapeFromArray(game->currentShape, game->currentShapeIndex);
}

int isColliding(Tetris *game) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (game->currentShape[i][j] == 1) {
                int x = game->position.x + j;
                int y = game->position.y + i;
                if (x < 0 || x >= WIDTH || y >= HEIGHT || game->grid[y][x] != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

void rotatePiece(Tetris *game) {
    int rotatedShape[4][4];
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            rotatedShape[j][3 - i] = game->currentShape[i][j];
        }
    }

    int previousShape[4][4];
    copyShape(previousShape, game->currentShape);

    copyShape(game->currentShape, rotatedShape);
    if (isColliding(game)) {
        copyShape(game->currentShape, previousShape); // Revert if the rotation collides
    }
}

void moveLeft(Tetris *game) {
    game->position.x--;
    if (isColliding(game)) game->position.x++; // Revert if collision
}

void moveRight(Tetris *game) {
    game->position.x++;
    if (isColliding(game)) game->position.x--; // Revert if collision
}

void moveDown(Tetris *game) {
    game->position.y++;
    if (isColliding(game)) {
        game->position.y--;
        // Place the piece in the grid with its color
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                if (game->currentShape[i][j] == 1) {
                    game->grid[game->position.y + i][game->position.x + j] = game->currentColor;
                }
            }
        }
        spawnNewPiece(game); // Spawn new piece after placing the current one
    }
}

void clearLine(Tetris *game, int line) {
    for (int i = line; i > 0; i--) {
        for (int j = 0; j < WIDTH; j++) {
            game->grid[i][j] = game->grid[i - 1][j];
        }
    }
    for (int j = 0; j < WIDTH; j++) {
        game->grid[0][j] = 0;
    }
}

void checkLines(Tetris *game) {
    int linesCleared = 0;
    int linesToClear[HEIGHT] = {0}; // Mark lines that need to be cleared
    
    // Identify full lines
    for (int i = 0; i < HEIGHT; i++) {
        int isFull = 1;
        for (int j = 0; j < WIDTH; j++) {
            if (game->grid[i][j] == 0) {
                isFull = 0;
                break;
            }
        }
        if (isFull) {
            linesToClear[i] = 1;
            linesCleared++;
        }
    }
    
    // Clear lines from bottom to top
    for (int i = HEIGHT - 1; i >= 0; i--) {
        if (linesToClear[i]) {
            clearLine(game, i);
        }
    }
    
    // Update score based on number of lines cleared at once
    if (linesCleared > 0) {
        game->score += linesCleared * 5;
    }
}

void draw(Tetris *game) {
    system("CLS");
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    
    // Top border
    setConsoleColor(COLOR_WHITE);
    printf("+");
    for (int i = 0; i < WIDTH; i++) {
        printf("--");
    }
    printf("+\n");

    // Draw grid and falling piece
    for (int i = 0; i < HEIGHT; i++) {
        setConsoleColor(COLOR_WHITE);
        printf("|"); // Left border
        
        for (int j = 0; j < WIDTH; j++) {
            int colorToDraw = 0;
            int isPartOfPiece = 0;
            
            // Check if the current position is part of the falling piece
            for (int pI = 0; pI < 4; pI++) {
                for (int pJ = 0; pJ < 4; pJ++) {
                    int x = game->position.x + pJ;
                    int y = game->position.y + pI;
                    if (y == i && x == j && game->currentShape[pI][pJ] == 1) {
                        isPartOfPiece = 1;
                        colorToDraw = game->currentColor;
                        break;
                    }
                }
            }
            
            // If not part of the falling piece, check if it's a placed piece
            if (!isPartOfPiece) {
                colorToDraw = game->grid[i][j];
            }
            
            // Set the appropriate color and draw the cell
            setConsoleColor(colorToDraw);
            if (colorToDraw != 0) {
                printf("[]"); // Filled cell
            } else {
                printf("  "); // Empty cell
            }
        }
        
        setConsoleColor(COLOR_WHITE);
        printf("|\n"); // Right border
    }

    // Bottom border
    setConsoleColor(COLOR_WHITE);
    printf("+");
    for (int i = 0; i < WIDTH; i++) {
        printf("--");
    }
    printf("+\n");

    // Display score
    printf("Score: %d\n", game->score);
    printf("Controls:\nLEFT=a\nRIGHT=d\nROTATE=w\nFAST DROP=s\n");

    // Reset color to default
    setConsoleColor(COLOR_WHITE);
    
    printf("\033[%d;%dH", HEIGHT + 3, 0); // Move cursor below game and score
}

void handleInput(Tetris *game) {
    if (_kbhit()) {
        char key = _getch();
        if (key == 'a') moveLeft(game);
        if (key == 'd') moveRight(game);
        if (key == 's') moveDown(game);
        if (key == 'w') rotatePiece(game);
    }
}

int main() {
    srand(time(0));
    Tetris game = {0}; // This initializes everything to 0, including score

    // Initialize random colors for each piece type
    initializeColors();
    
    spawnNewPiece(&game);

    while (1) {
        handleInput(&game);
        moveDown(&game);
        checkLines(&game);
        draw(&game);
        Sleep(250); // Control game speed
    }

    return 0;
}

