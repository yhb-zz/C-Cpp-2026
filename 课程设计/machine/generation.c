#include <stdio.h>
#include "linked_list.h"
#include "generation.h"

// 棋型代号, 数字越大, 优先级越高
#define FIVE_LINE 6
#define FOUR_ALIVE 5
#define FOUR_SLEEPING 4
#define THREE_ALIVE 3
#define THREE_SLEEPING 2
#define TWO_ALIVE 1
#define NONSENSE 0

const int direct[4][2][2] = {{{-1, 0}, {1, 0}},\
                             {{0, -1}, {0, 1}},\
                             {{-1, -1}, {1, 1}},\
                             {{-1, 1}, {1, -1}}};

typedef struct {
    int black;
    int white;
} FiveTuple;

typedef struct {
    _Bool left_edge_empty;
    _Bool right_edge_empty;
    int black;
    int white;
} SixTuple;

typedef struct {
    int black;
    int white;
} State;

// 应用于 line_eval() 根据五元组(five_tuple)状态更新 state
void five_tuple_update_state(const FiveTuple * five_tuple, State * state) {
    if (five_tuple->black && five_tuple->white) return;
    if (five_tuple->black) {
        switch (five_tuple->black) {
            case 4:
                state->black = FIVE_LINE > state->black ? FIVE_LINE : state->black;
                return;
            case 3:
                state->black = FOUR_SLEEPING > state->black ? FOUR_SLEEPING : state->black;
                return;
            case 2:
                state->black = THREE_SLEEPING > state->black ? THREE_SLEEPING : state->black;
                return;
            default:
                return;
        }
    }
    if (five_tuple->white) {
        switch (five_tuple->white) {
            case 4:
                state->white = FIVE_LINE > state->white ? FIVE_LINE : state->white;
                return;
            case 3:
                state->white = FOUR_SLEEPING > state->white ? FOUR_SLEEPING : state->white;
                return;
            case 2:
                state->white = THREE_SLEEPING > state->white ? THREE_SLEEPING : state->white;
                return;
            default:
                return;
        }
    }
    return;
}

// 应用于 line_eval() 根据六元组(six_tuple)状态更新 state
void six_tuple_update_state(const SixTuple * six_tuple, State * state) {
    if (six_tuple->black && six_tuple->white) return;
    if ( ! (six_tuple->left_edge_empty && six_tuple->right_edge_empty) ) return;
    if (six_tuple->black) {
        switch (six_tuple->black) {
            case 3:
                state->black = FOUR_ALIVE > state->black ? FOUR_ALIVE : state->black;
                return;
            case 2:
                state->black = THREE_ALIVE > state->black ? THREE_ALIVE : state->black;
                return;
            case 1:
                state->black = TWO_ALIVE > state->black ? TWO_ALIVE : state->black;
                return;
            default:
                return;
        }
    }
    if (six_tuple->white) {
        switch (six_tuple->white) {
            case 3:
                state->white = FOUR_ALIVE > state->white ? FOUR_ALIVE : state->white;
                return;
            case 2:
                state->white = THREE_ALIVE > state->white ? THREE_ALIVE : state->white;
                return;
            case 1:
                state->white = TWO_ALIVE > state->white ? TWO_ALIVE : state->white;
                return;
            default:
                return;
        }
    }
    return;
}

// 应用于 point_eval() 返回某一点在某一条线上的状态(State), 包括黑棋状态和白棋状态
State line_eval(int board[15][15], int x, int y, const int dir[2][2]) {
    State state;
    state.black = NONSENSE;
    state.white = NONSENSE;

    int x_pos = x, y_pos = y;
    for (int i = 0; i < 4; i++) {
        if (x_pos == 0 || x_pos == 14 || y_pos == 0 || y_pos == 14) {
            break;
        }
        x_pos += dir[0][0];
        y_pos += dir[0][1];
    }

    int x_end = x_pos, y_end = y_pos;
    FiveTuple five_tuple;
    five_tuple.black = 0;
    five_tuple.white = 0;
    for (int i = 0; i < 5; i++) {
        if (x_end > 14 || x_end < 0 || y_end > 14 || y_end < 0) return state;  // 长度不足四, 没价值
        if (board[x_end][y_end] == 1) five_tuple.black++;
        else if (board[x_end][y_end] == 2) five_tuple.white++;
        if (i == 4) break;
        x_end += dir[1][0];
        y_end += dir[1][1];

    }

    for (int i = 0; i < 5; i++) {
        five_tuple_update_state(&five_tuple, &state);
        if (x_pos == x && y_pos == y) break;
        if (x_end == 0 || x_end == 14 || y_end == 0 || y_end == 14) break;
        x_end += dir[1][0];
        y_end += dir[1][1];
        if (board[x_end][y_end] == 1) five_tuple.black++;
        else if (board[x_end][y_end] == 2) five_tuple.white++;
        if (board[x_pos][y_pos] == 1) five_tuple.black--;
        else if (board[x_pos][y_pos] == 2) five_tuple.white--;
        x_pos += dir[1][0];
        y_pos += dir[1][1];
    }

    x_pos = x;
    y_pos = y;
    for (int i = 0; i < 5; i++) {
        if (x_pos == 0 || x_pos == 14 || y_pos == 0 || y_pos == 14) {
            break;
        }
        x_pos += dir[0][0];
        y_pos += dir[0][1];
    }

    x_end = x_pos;
    y_end = y_pos;
    SixTuple six_tuple;
    six_tuple.black = 0;
    six_tuple.white = 0;
    six_tuple.left_edge_empty = board[x_pos][y_pos] == 0 && (x_pos != x || y_pos != y) ? 1 : 0;
    for (int i = 0; i < 6; i++) {
        if (x_end > 14 || x_end < 0 || y_end > 14 || y_end < 0) return state;
        if (board[x_end][y_end] == 1) {
            six_tuple.black++;
            six_tuple.right_edge_empty = 0;
        }
        else if (board[x_end][y_end] == 2) {
            six_tuple.white++;
            six_tuple.right_edge_empty = 0;
        }
        else {
            six_tuple.right_edge_empty = 1;
        }
        if (i == 5) {
            if (x_end == x && y_end == y) six_tuple.right_edge_empty = 0;
            break;
        }
        x_end += dir[1][0];
        y_end += dir[1][1];
    }

    for (int i = 0; i < 6; i++) {
        six_tuple_update_state(&six_tuple, &state);
        if (x_pos == x && y_pos == y) break;
        if (x_end == 0 || x_end == 14 || y_end == 0 || y_end == 14) break;
        x_end += dir[1][0];
        y_end += dir[1][1];
        if (board[x_end][y_end] == 1) {
            six_tuple.black++;
            six_tuple.right_edge_empty = 0;
        }
        else if (board[x_end][y_end] == 2) {
            six_tuple.white++;
            six_tuple.right_edge_empty = 0;
        }
        else {
            six_tuple.right_edge_empty = 1;
        }
        if (board[x_pos][y_pos] == 1) six_tuple.black--;
        else if (board[x_pos][y_pos] == 2) six_tuple.white--;
        x_pos += dir[1][0];
        y_pos += dir[1][1];
        six_tuple.left_edge_empty = board[x_pos][y_pos] == 0 ? 1 : 0;
        if (x_pos == x && y_pos == y) six_tuple.left_edge_empty = 0;
    }

    return state;
}

// 评估一个点
Point point_eval(int board[15][15], int x, int y) {
    Point point;
    point.alive = 1;
    point.score = 0;
    point.state_black = NONSENSE;
    point.state_white = NONSENSE;
    State states[4];
    for (int i = 0; i < 4; i++) {
        states[i] = line_eval(board, x, y, direct[i]);
    }
    int black_four_sleep_count = 0;
    int white_four_sleep_count = 0;
    int black_three_alive = 0;
    int white_three_alive = 0;
    for (int i = 0; i < 4; i++) {
        switch (states[i].black) {
            case FOUR_SLEEPING:
                black_four_sleep_count++;
                point.score += 10;
                break;
            case THREE_ALIVE:
                black_three_alive++;
                point.score += 10;
                break;
            case THREE_SLEEPING:
                point.score += 5;
                break;
            case TWO_ALIVE:
                point.score += 5;
                break;
            default:
                break;
        }

        switch (states[i].white) {
            case FOUR_SLEEPING:
                white_four_sleep_count++;
                point.score += 10;
                break;
            case THREE_ALIVE:
                white_three_alive++;
                point.score += 10;
                break;
            case THREE_SLEEPING:
                point.score += 5;
                break;
            case TWO_ALIVE:
                point.score += 5;
                break;
            default:
                break;
        }

        point.state_black = states[i].black > point.state_black ? states[i].black : point.state_black;
        point.state_white = states[i].white > point.state_white ? states[i].white : point.state_white;
    }

    if (black_four_sleep_count >= 2 && point.state_black != FIVE_LINE) point.state_black = FOUR_ALIVE;
    else if (black_four_sleep_count == 1 && black_three_alive >= 1) point.score += 1000;
    else if (black_three_alive >= 2) point.score += 100;
    if (white_four_sleep_count >= 2 && point.state_white != FIVE_LINE) point.state_white = FOUR_ALIVE;
    else if (white_four_sleep_count == 1 && white_three_alive >= 1) point.score += 1000;
    else if (white_three_alive >= 2) point.score += 100;

    return point;
}

// 应用于 gen_init() 和 gen_fresh(), 根据 points_record 生成包含待落子点位的链表
Node * gen_linked_list(PointsRecord * points_record, int color) {

    _Bool special_point = 0;  // 是否有特殊棋型
    int special_color = 0;  // 特殊棋型的颜色
    int special_level = NONSENSE;  // 特殊棋型的种类
    if (color == 1) {
        if (points_record->black_five) {
            special_point = 1;
            special_color = 1;
            special_level = FIVE_LINE;
        } else if (points_record->white_five) {
            special_point = 1;
            special_color = 2;
            special_level = FIVE_LINE;
        } else if (points_record->black_four_alive) {
            special_point = 1;
            special_color = 1;
            special_level = FOUR_ALIVE;
        } else if (points_record->white_four_alive) {
            special_point = 1;
            special_color = 2;
            special_level = FOUR_ALIVE;
        }
    } else {
        if (points_record->white_five) {
            special_point = 1;
            special_color = 2;
            special_level = FIVE_LINE;
        } else if (points_record->black_five) {
            special_point = 1;
            special_color = 1;
            special_level = FIVE_LINE;
        } else if (points_record->white_four_alive) {
            special_point = 1;
            special_color = 2;
            special_level = FOUR_ALIVE;
        } else if (points_record->black_four_alive) {
            special_point = 1;
            special_color = 1;
            special_level = FOUR_ALIVE;
        }
    }

    Node * head = NULL;
    Node * end = NULL;
    if (special_point) {
        if (special_color == 1) {
            for (int i = 0; i < 15; i++) {
                for (int j = 0; j < 15; j++) {
                    if (points_record->record[i][j].alive) {
                        if (points_record->record[i][j].state_black == special_level) {
                            end = new_node(i, j, end);
                            if (head == NULL) head = end;
                        } else if (special_color != color && special_level == FOUR_ALIVE && \
                            points_record->record[i][j].state_black == FOUR_SLEEPING) {
                            end = new_node(i, j, end);
                            if (head == NULL) head = end;
                        }
                    }
                }
            }
        } else if (special_color == 2) {
            for (int i = 0; i < 15; i++) {
                for (int j = 0; j < 15; j++) {
                    if (points_record->record[i][j].alive) {
                        if (points_record->record[i][j].state_white == special_level) {
                            end = new_node(i, j, end);
                            if (head == NULL) head = end;
                        } else if (special_color != color && special_level == FOUR_ALIVE && \
                            points_record->record[i][j].state_black == FOUR_SLEEPING) {
                            end = new_node(i, j, end);
                            if (head == NULL) head = end;
                        }
                    }
                }
            }
        }
    } else {
        for (int i = 0; i < 15; i++) {
            for (int j = 0; j < 15; j++) {
                if (points_record->record[i][j].alive) {
                    head = sort_insert(head, i, j, points_record->record[i][j].score);
                }
            }
        }
    }

    return head;
}

// 初始化 points_record 同时返回落点链表
Node * gen_init(int board[15][15], PointsRecord * points_record, int color) {

    // 初始化 points_record
    points_record->black_five = 0;
    points_record->white_five = 0;
    points_record->black_four_alive = 0;
    points_record->white_four_alive = 0;
    points_record->black_four_sleeping = 0;
    points_record->white_four_sleeping = 0;
    int x_pos = 0, y_pos = 0;
    int break_loop = 0;
    for (int x = 0; x < 15; x++) {
        for (int y = 0; y < 15; y++) {
            points_record->record[x][y].alive = 0;
            if (board[x][y] == 0) {
                break_loop = 0;
                for (int i = 0; i < 4; i++) {
                    for (int j = 0; j < 2; j++) {
                        x_pos = x + direct[i][j][0];
                        y_pos = y + direct[i][j][1];
                        if (x_pos >= 0 && x_pos <= 14 && y_pos >= 0 && y_pos <= 14) {
                            if (board[x_pos][y_pos]) {
                                points_record->record[x][y] = point_eval(board, x, y);
                                points_record->record[x][y].alive = 1;
                                switch (points_record->record[x][y].state_black) {
                                    case FIVE_LINE:
                                        points_record->black_five++;
                                        break;
                                    case FOUR_ALIVE:
                                        points_record->black_four_alive++;
                                        break;
                                    case FOUR_SLEEPING:
                                        points_record->black_four_sleeping++;
                                        break;
                                    default:
                                        break;
                                }
                                switch (points_record->record[x][y].state_white) {
                                    case FIVE_LINE:
                                        points_record->white_five++;
                                        break;
                                    case FOUR_ALIVE:
                                        points_record->white_four_alive++;
                                        break;
                                    case FOUR_SLEEPING:
                                        points_record->white_four_sleeping++;
                                        break;
                                    default:
                                        break;
                                }
                                break_loop = 1;
                                break;
                            }
                        }
                    }
                    if (break_loop) break;
                }
            }
        }
    }

    return gen_linked_list(points_record, color);
}

// 更新 record 同时返回落点链表
Node * gen_fresh(int board[15][15], PointsRecord * points_record, int color, int x, int y) {
    points_record->record[x][y].alive = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 2 ; j++) {
            for (int k = 1; k <= 5; k++) {
                int x_pos = x + direct[i][j][0] * k;
                int y_pos = y + direct[i][j][1] * k;
                if (x_pos >= 0 && x_pos <= 14 && y_pos >= 0 && y_pos <= 14) {
                    if (board[x_pos][y_pos] == 0) {
                        if (k == 1) points_record->record[x_pos][y_pos].alive = 1;
                        if (points_record->record[x_pos][y_pos].alive) {
                            points_record->record[x_pos][y_pos] = point_eval(board, x_pos, y_pos);
                        }
                    }
                } else break;
            }
        }
    }

    return gen_linked_list(points_record, color);
}
