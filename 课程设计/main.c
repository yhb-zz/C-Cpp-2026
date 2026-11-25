/*
 *棋局信息: 棋盘(由15 * 15数组表示) 步数
 *棋局管理: 判断胜负
 *基础机器算法: MAXMIN算法 评估函数 节点生成
 *进阶机器算法: alpha-beta剪枝 节点排序算法
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "game_administrator.h"
#include "interface.h"
#include "machine/search.h"

extern int table[31][31];
extern double eval_time;
extern double gen_time;
int table[31][31];
double eval_time = 0;
double gen_time = 0;

int main(void) {

    // 获取先后手信息
    int player;
    printf("Welcome to Gobang!\nChoose your color(1: black 2: white):");
    scanf("%d", &player);

    // 初始化对局
    int step = 0;
    int board[15][15];  // 棋盘信息: 0 空位置, 1 黑子, 2 白子
    for (int i = 0; i < 15; i++) {
        for (int j = 0; j < 15; j++) {
            board[i][j] = 0;
        }
    }
    FILE *fp = fopen("machine/table.dat", "rb");
    int (*table)[31] = malloc(sizeof(int) * 31 * 31);
    fread(table, sizeof(int) * 31, 31, fp);
    fclose(fp);

    // 游戏运行
    int x = 0;
    int y = 0;
    int user_x, user_y;
    int *machine_place;
    int game_result = 0;
    time_t start, end;
    while ( ! check_game_over(board, step)) {

        system("cls");
        if (step != 0) {
            user_x = x + 1;
            user_y = y + 1;
            printf("The position for placing the piece is %d %d.\n", user_x, user_y);
            if ((player == 1 && step % 2 == 0) || (player == 2 && step % 2 != 0)) {
                printf("Machine thinking time %.3f\n", (double)(end - start) / CLOCKS_PER_SEC);
                printf("Evaluate time is %.3f.\n", eval_time);
                printf("Generation time is %.3f.\n", gen_time);
            }
        }
        print_board(board);

        // 获取落子位置
        if ((player == 1 && step % 2 == 0) || (player == 2 && step % 2 != 0)) {

            printf("Please enter the position for placing the piece(x y):");
            scanf("%d %d", &user_x, &user_y);
            x = user_x - 1;
            y = user_y - 1;
        } else {
            printf("Machine thinking...\n");
            start = clock();
            machine_place = machine(board, player == 1 ? 2 : 1, step);
            end = clock();
            x = machine_place[0];
            y = machine_place[1];
            free(machine_place);
        }

        // 更新棋盘信息
        board[x][y] = (step % 2) ? 2 : 1;
        step++;
    }

    // 打印游戏结局信息
    system("cls");
    user_x = x + 1;
    user_y = y + 1;
    printf("The position for placing the piece is %d %d.\n", user_x, user_y);
    print_board(board);

    game_result = check_game_over(board, step);
    if (game_result == 1) {
        printf("The black win!\n");
    } else if (game_result == 2) {
        printf("The white win!\n");
    } else {
        printf("Draw!\n");
    }

    system("pause");

    return 0;
}
