#include "zobrist.h"

uint64_t zobrist_black[15][15];

uint64_t zobrist_white[15][15];

Entry zobrist_table[4194304];  // 2^22 = 4194304 条
// 由 zobrist 的值得到 zobrist_table 索引: uint64_t index = zobrist & 0x3FFFFFu;
// 索引取 zobrist 的 22 个低位.

// 随机数生成, 返回值为生成的随机数, 函数会同步更新 state.
uint64_t xorshift64star(uint64_t *state) {
    uint64_t x = *state;
    x ^= x >> 12;
    x ^= x << 25;
    x ^= x >> 27;
    *state = x;
    return x * 2685821657736338717ULL; // 即 0x2545F4914F6CDD1D
}
