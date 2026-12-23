#ifndef GENERATION_H
#define GENERATION_H

#include "linked_list.h"

typedef struct {
    _Bool alive;
    int score;
    int state_black;
    int state_white;
} Point;

typedef struct {
    Point record[15][15];
    int black_five;
    int white_five;
    int black_four_alive;
    int white_four_alive;
    int black_four_sleeping;
    int white_four_sleeping;
} PointsRecord;

Node * gen_init(int board[15][15], PointsRecord * points_record, int color);

Node * gen_fresh(int board[15][15], PointsRecord * points_record, int color, int x, int y);

#endif // GENERATION_H
