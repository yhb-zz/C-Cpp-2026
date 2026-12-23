#ifndef ZOBRIST_H
#define ZOBRIST_H

#include <stdint.h>

// 固定种子, 方便调试
#define INITIAL_SEED 11376585873831986980

// Entry.state 的值
#define STATE_EVALUATE 1
#define STATE_ALL_SEARCH 2
#define STATE_LOWER_REALM 3
#define STATE_UPPER_REALM 4

uint64_t xorshift64star(uint64_t *state);

typedef struct {
    uint64_t key;
    int16_t score;
    int8_t step;
    int8_t depth;  // 该分数由多少的搜索深度得来
    int8_t state;  // 取值在上面(注释: "Entry.state 的值")
} Entry;

extern uint64_t zobrist_black[15][15];

extern uint64_t zobrist_white[15][15];

extern Entry zobrist_table[4194304];  // 2^22 = 4194304 条
// 由 zobrist 的值得到 zobrist_table 索引: uint64_t index = zobrist & 0x3FFFFFu;
// 索引取 zobrist 的 22 个低位.

#endif //ZOBRIST_H
