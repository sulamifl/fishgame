#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define NUM_SMALL 5

typedef struct {
    int x;
    int y;
} Fish;

void draw(Fish player, Fish small[], int num_small, int score) {
    system("cls"); // Очистка экрана
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int printed = 0;

            if (x == player.x && y == player.y) {
                printf("X"); // Большая рыбка
                printed = 1;
            }

            for (int i = 0; i < num_small; i++) {
                if (x == small[i].x && y == small[i].y) {
                    printf("o"); // Маленькая рыбка
                    printed = 1;
                }
            }

            if (!printed) printf(" ");
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
    printf("Use W A S D to move. Eat the little fishes!\n");
}

void movePlayer(Fish *player) {
    if (_kbhit()) {
        char ch = _getch();
        if (ch == 'w' && player->y > 0) player->y--;
        if (ch == 's' && player->y < HEIGHT-1) player->y++;
        if (ch == 'a' && player->x > 0) player->x--;
        if (ch == 'd' && player->x < WIDTH-1) player->x++;
    }
}

void moveSmall(Fish small[], int num_small) {
    for (int i = 0; i < num_small; i++) {
        int dir = rand() % 4;
        if (dir == 0 && small[i].y > 0) small[i].y--;
        if (dir == 1 && small[i].y < HEIGHT-1) small[i].y++;
        if (dir == 2 && small[i].x > 0) small[i].x--;
        if (dir == 3 && small[i].x < WIDTH-1) small[i].x++;
    }
}

int checkCollision(Fish player, Fish small[], int num_small) {
    int score = 0;
    for (int i = 0; i < num_small; i++) {
        if (player.x == small[i].x && player.y == small[i].y) {
            score++;
            small[i].x = rand() % WIDTH;
            small[i].y = rand() % HEIGHT;
        }
    }
    return score;
}

int main() {
    srand(time(NULL));
    Fish player = {WIDTH/2, HEIGHT/2};
    Fish small[NUM_SMALL];
    for (int i = 0; i < NUM_SMALL; i++) {
        small[i].x = rand() % WIDTH;
        small[i].y = rand() % HEIGHT;
    }

    int score = 0;

    while (1) {
        draw(player, small, NUM_SMALL, score);
        movePlayer(&player);
        moveSmall(small, NUM_SMALL);
        score += checkCollision(player, small, NUM_SMALL);
        Sleep(200); // задержка для анимации
    }

    return 0;
}