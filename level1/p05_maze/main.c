#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>

#define WIDTH 10
#define HEIGHT 10

int direct[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

int random(int min, int max){
    return rand() % ( max - min + 1 ) + min;
}

void explore(int record[WIDTH][HEIGHT], char game[WIDTH * 2 + 1][HEIGHT * 2 + 1], int x, int y) {

    if (x == 0 && y == 0) {
        record[x][y] = 1;
        game[x * 2 + 1][y * 2 + 1] = ' ';  // 标记为空地
    }

    int dir_explore[4] = {0};  // 记录四个方向是否被探索过.

    for (int i = 0; i < 4; i++) {
        int * dir;
        int opt = random(1, 4 - i);
        int count = 0;
        for (int j = 0; j < 4; j++) {
            if (!dir_explore[j]) count++;
            if (count == opt) {
                dir = direct[j];
                dir_explore[j] = 1;
                break;
            }
        }

        int new_x = x + dir[0];
        int new_y = y + dir[1];
        if (new_x >= 0 && new_x < WIDTH && new_y >= 0 && new_y < HEIGHT) {
            if (record[new_x][new_y] == 0) {
                int mid_x = x + new_x + 1;
                int mid_y = y + new_y + 1;
                record[new_x][new_y] = 1;
                game[new_x * 2 + 1][new_y * 2 + 1] = ' ';
                game[mid_x][mid_y] = ' ';
                explore(record, game, new_x, new_y);
            }
        }
    }
}

void print_maze(char game[WIDTH * 2 + 1][HEIGHT * 2 + 1]) {
    for (int i = 0; i < WIDTH * 2 + 1; i++) {
        for (int j = 0; j < HEIGHT * 2 + 1; j++) {
            printf("%c", game[i][j]);
        }
        printf("\n");
    }
}

// 如果游戏结束返回 1, 否则返回 0.
int move(char game[WIDTH * 2 + 1][HEIGHT * 2 + 1], int * dir, int * x, int * y) {
    int new_x = * x + dir[0];
    int new_y = * y + dir[1];
    if (game[new_x][new_y] == ' ') {
        game[*x][*y] = ' ';
        game[new_x][new_y] = '@';
        * x = new_x;
        * y = new_y;
        return 0;
    }
    if (game[new_x][new_y] == 'E') {
        game[*x][*y] = ' ';
        game[new_x][new_y] = '@';
        * x = new_x;
        * y = new_y;
        return 1;
    }
    if (game[new_x][new_y] == '#') {
        return 0;
    }
}

int main() {

    // 初始化
    srand((unsigned)time(NULL));

    int record[WIDTH][HEIGHT];  // 已探索过的记为 1, 未被探索的记为 0.
    char game[WIDTH * 2 + 1][HEIGHT * 2 + 1];  // 墙壁 #, 玩家 @, 出口 E.

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            record[i][j] = 0;
        }
    }

    for (int i = 0; i < WIDTH * 2 + 1; i++) {
        for (int j = 0; j < HEIGHT * 2 + 1; j++) {
            game[i][j] = '#';
        }
    }

    // 生成迷宫
    explore(record, game, 0, 0);

    game[1][1] = '@';  // 设置玩家位置
    game[WIDTH * 2 - 1][HEIGHT * 2 - 1] = 'E';  // 设置出口位置

    // 游戏进行
    int x = 1, y = 1;
    while (1) {
        system("cls");
        print_maze(game);
        int * dir;
        int ch = _getch();
        if (ch == 0 || ch == 0xE0) {
            ch = _getch();
            switch (ch) {
                case 72: /* 上 */
                    dir = direct[0];
                    break;
                case 80: /* 下 */
                    dir = direct[1];
                    break;
                case 75: /* 左 */
                    dir = direct[2];
                    break;
                case 77: /* 右 */
                    dir = direct[3];
                    break;
                default:
                    break;
            }
        }
        if (move(game, dir, &x, &y)) break;
    }

    printf("You win!\n");
    system("pause");
}
