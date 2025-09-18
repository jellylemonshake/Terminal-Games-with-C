#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>
#include <windows.h>

#define WIDTH 15
#define HEIGHT 20
#define CAR_SYMBOL "/\\"

// Car structure to store position
typedef struct {
    int x, y; // Car position
} Car;

// Initialize road with no obstacles initially
void initRoad(char road[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            road[i][j] = ' ';
        }
    }
}

// Generate 1 or 2 obstacles at random positions in a row
void generateObstacles(char road[WIDTH]) {
    int obstacleCount = 1 + rand() % 2; // 1 or 2 obstacles
    for (int i = 0; i < obstacleCount; i++) {
        int pos;
        do {
            pos = rand() % (WIDTH - 1); // Ensure space for "[ ]"
        } while (road[pos] == '['); // Avoid overlapping

        road[pos] = '[';
        road[pos + 1] = ']';
    }
}

// Move the road down by one row
void moveRoadDown(char road[HEIGHT][WIDTH], int frameCounter) {
    for (int i = HEIGHT - 1; i > 0; i--) {
        for (int j = 0; j < WIDTH; j++) {
            road[i][j] = road[i - 1][j];
        }
    }
    // Generate obstacles every 3rd frame
    if (frameCounter % 3 == 0) {
        for (int j = 0; j < WIDTH; j++) {
            road[0][j] = ' ';
        }
        generateObstacles(road[0]);
    }
}

// Draw the game: road, car, and borders
void drawGame(char road[HEIGHT][WIDTH], Car *car, int score) {
    system("CLS");

    // Top border
    printf("+");
    for (int i = 0; i < WIDTH; i++) {
        printf("-");
    }
    printf("+\n");

    // Draw road and car
    for (int i = 0; i < HEIGHT; i++) {
        printf("|");
        for (int j = 0; j < WIDTH; j++) {
            if (i == car->y && (j == car->x || j == car->x + 1)) {
                printf("%c", CAR_SYMBOL[j - car->x]);
            } else {
                printf("%c", road[i][j]);
            }
        }
        printf("|\n");
    }

    // Bottom border
    printf("+");
    for (int i = 0; i < WIDTH; i++) {
        printf("-");
    }
    printf("+\n");

    // Display score
    printf("Score: %d\n", score);
}

// Check if the car collides with an obstacle
int checkCollision(Car *car, char road[HEIGHT][WIDTH]) {
    if (road[car->y][car->x] == '[' || road[car->y][car->x + 1] == ']') {
        return 1;
    }
    return 0;
}

// Handle car movement based on user input
void handleInput(Car *car) {
    if (_kbhit()) {
        char key = _getch();
        if (key == 'a' && car->x > 0) {
            car->x--; // Move left
        }
        if (key == 'd' && car->x < WIDTH - 2) {
            car->x++; // Move right
        }
    }
}

int main() {
    srand(time(0));
    char road[HEIGHT][WIDTH];
    Car car = {WIDTH / 2 - 1, HEIGHT - 2}; // Car starts near the bottom

    initRoad(road);

    int roadSpeed = 0; // Controls road speed
    int frameCounter = 0; // Controls obstacle generation
    int score = 0; // Initialize score

    while (1) {
        roadSpeed++;
        frameCounter++;

        if (roadSpeed % 5 == 0) {
            moveRoadDown(road, frameCounter);
            roadSpeed = 0;
            score++; // Increase score for each successful move down the road
        }
        
        handleInput(&car); // Handle player input
        if (checkCollision(&car, road)) {
            printf("Game Over! Final Score: %d\n", score);
            break;
        }
        drawGame(road, &car, score); // Pass score to draw function
        Sleep(150); // Control speed
    }

    return 0;
}

//To run enter in terminal: 
// gcc ./Tetris.c -o ./a.exe
// ./a.exe
