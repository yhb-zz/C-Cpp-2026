#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "search.h"
#include "generation.h"
#include "linked_list.h"
#include "evaluate.h"
#include "zobrist.h"
#include "../game_administrator.h"

int16_t search(int board[15][15], int depth, int color, int8_t step, int x, int y, \
    int alpha_or_beta, _Bool is_first_node, const PointsRecord * points_record, uint64_t * zobrist);

int * machine(int board[15][15], int color, int8_t step, uint64_t zobrist) {
    if (step == 0) {
        int * pos = malloc(sizeof(int) * 2);
        pos[0] = 7;
        pos[1] = 7;
        return pos;
    }

    PointsRecord points_record;
    Node * head = gen_init(board, &points_record, color);
    Node * node_ptr = head;
    if (node_ptr == NULL) {
        perror("node_ptr == NULL1");
    }

    uint64_t zobrist_copy = zobrist;
    int max = 0, min = 0;
    _Bool is_first_loop = 1;
    while (node_ptr != NULL) {
        board[node_ptr->x][node_ptr->y] = color;
        zobrist_copy ^= color == 1 ? zobrist_black[node_ptr->x][node_ptr->y] : zobrist_white[node_ptr->x][node_ptr->y];
        node_ptr->score = search(board, 1, color == 1 ? 2 : 1, step + 1, node_ptr->x, node_ptr->y, \
            color == 1 ? max : min, is_first_loop, &points_record, &zobrist_copy);
        board[node_ptr->x][node_ptr->y] = 0;
        zobrist_copy ^= color == 1 ? zobrist_black[node_ptr->x][node_ptr->y] : zobrist_white[node_ptr->x][node_ptr->y];

        if (is_first_loop) {
            max = node_ptr->score;
            min = node_ptr->score;
            is_first_loop = 0;
        } else {
            if (color == 1) {
                max = node_ptr->score > max ? node_ptr->score : max;
            } else {
                min = node_ptr->score < min ? node_ptr->score : min;
            }
        }
        node_ptr = node_ptr->next;
    }
    return pos_find(head, color == 1);
}

int16_t search(int board[15][15], int depth, int color, int8_t step, int x, int y, \
    int alpha_or_beta, _Bool is_first_node, const PointsRecord * points_record, uint64_t * zobrist) {
    int game_over = drop_check(board, step, x, y);

    if (game_over) {
        int16_t final_score = game_over == 1 ? 10000 : game_over == 2 ? -10000 : 0;
        Entry entry;
        entry.key = * zobrist;
        entry.step = step;
        entry.state = STATE_EVALUATE;
        entry.score = final_score;
        entry.depth = 0;
        zobrist_table[* zobrist & 0x3FFFFFu] = entry;
        return final_score;
    }
    if (depth == DEPTH) {
        int16_t final_score = evaluate(board);
        Entry entry1;
        entry1.key = * zobrist;
        entry1.step = step;
        entry1.state = STATE_EVALUATE;
        entry1.score = final_score;
        entry1.depth = 0;
        zobrist_table[* zobrist & 0x3FFFFFu] = entry1;
        return final_score;
    }

    PointsRecord new_points_record = * points_record;
    Node * head = gen_fresh(board, &new_points_record, color, x, y);
    Node * node_ptr = head;
    if (node_ptr == NULL) {
        perror("node_ptr == NULL2");
    }

    int max = 0, min = 0;
    _Bool is_first_loop = 1;
    while (node_ptr != NULL) {
        board[node_ptr->x][node_ptr->y] = color;
        * zobrist ^= color == 1 ? zobrist_black[node_ptr->x][node_ptr->y] : zobrist_white[node_ptr->x][node_ptr->y];

        _Bool get_score = 0;
        Entry * entry = & zobrist_table[* zobrist & 0x3FFFFFu];
        if (entry->key == * zobrist && entry->step == step + 1 && entry->depth == DEPTH - (depth + 1)) {
            if (entry->state == STATE_EVALUATE || entry->state == STATE_ALL_SEARCH) {
                node_ptr->score = entry->score;
                get_score = 1;
            }
            else if (entry->state == STATE_UPPER_REALM) {
                if (!is_first_loop) {
                    if (max >= entry->score) {
                        node_ptr->score = entry->score;
                        get_score = 1;
                    }
                }
            }
            else if (entry->state == STATE_LOWER_REALM) {
                if (!is_first_loop) {
                    if (min <= entry->score) {
                        node_ptr->score = entry->score;
                        get_score = 1;
                    }
                }
            }
        }

        if (!get_score) {
            node_ptr->score = search(board, depth + 1, color == 1 ? 2 : 1, step + 1, node_ptr->x, node_ptr->y, \
                color == 1 ? max : min, is_first_loop, &new_points_record, zobrist);
        }

        board[node_ptr->x][node_ptr->y] = 0;
        * zobrist ^= color == 1 ? zobrist_black[node_ptr->x][node_ptr->y] : zobrist_white[node_ptr->x][node_ptr->y];

        if (!is_first_node) {
            if (color == 1 && node_ptr->score >= alpha_or_beta) {
                int16_t final_score = node_ptr->score;
                free_linked_list(head);

                Entry entry2;
                entry2.key = * zobrist;
                entry2.step = step;
                entry2.state = STATE_LOWER_REALM;
                entry2.score = final_score;
                entry2.depth = DEPTH - depth;  // entry.depth: 剩余搜索深度, DEPTH: 总共要求的深度, depth: 已经搜索的深度.
                zobrist_table[* zobrist & 0x3FFFFFu] = entry2;
                return final_score;
            }
            if (color == 2 && node_ptr->score <= alpha_or_beta) {
                int16_t final_score = node_ptr->score;
                free_linked_list(head);

                Entry entry3;
                entry3.key = * zobrist;
                entry3.step = step;
                entry3.state = STATE_UPPER_REALM;
                entry3.score = final_score;
                entry3.depth = DEPTH - depth;  // entry.depth: 剩余搜索深度, DEPTH: 总共要求的深度, depth: 已经搜索的深度.
                zobrist_table[* zobrist & 0x3FFFFFu] = entry3;
                return final_score;
            }
        }

        if (is_first_loop) {
            max = node_ptr->score;
            min = node_ptr->score;
            is_first_loop = 0;
        } else {
            if (color == 1) {
                max = node_ptr->score > max ? node_ptr->score : max;
            } else {
                min = node_ptr->score < min ? node_ptr->score : min;
            }
        }
        node_ptr = node_ptr->next;
    }
    free_linked_list(head);

    Entry entry4;
    entry4.key = * zobrist;
    entry4.step = step;
    entry4.state = STATE_ALL_SEARCH;
    entry4.score = color == 1 ? max : min;
    entry4.depth = DEPTH - depth;  // entry.depth: 剩余搜索深度, DEPTH: 总共要求的深度, depth: 已经搜索的深度.
    zobrist_table[* zobrist & 0x3FFFFFu] = entry4;

    return color == 1 ? max : min;
}
