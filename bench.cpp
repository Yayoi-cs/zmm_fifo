#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <chrono>
#include "zmm_fifo.hpp"

static uint64_t naive_buf[8];

inline void naive_fifo_in(uint64_t val) {
    memmove(&naive_buf[1], &naive_buf[0], 7 * sizeof(uint64_t));
    naive_buf[0] = val;
}

inline uint64_t naive_fifo_out() {
    return naive_buf[7];
}

static constexpr int N = 1000000000;

int main() {
    using clk = std::chrono::high_resolution_clock;

    // zmm_fifo
    zmm = _mm512_setzero_si512();
    for (int i = 0; i < 8; i++) zmm_fifo_in(0);

    srand(1337);
    auto t0 = clk::now();
    for (int i = 0; i < N; i++) {
        uint64_t popped = zmm_fifo_out();
        uint64_t val = (uint64_t)rand() ^ popped;
        zmm_fifo_in(val);
    }
    auto t1 = clk::now();
    double zmm_ns = std::chrono::duration<double, std::nano>(t1 - t0).count();

    uint64_t zmm_check = zmm_fifo_out();

    // native
    memset(naive_buf, 0, sizeof(naive_buf));
    for (int i = 0; i < 8; i++) naive_fifo_in(0);

    srand(1337);
    auto t2 = clk::now();
    for (int i = 0; i < N; i++) {
        uint64_t popped = naive_fifo_out();
        uint64_t val = (uint64_t)rand() ^ popped;
        naive_fifo_in(val);
    }
    auto t3 = clk::now();
    double naive_ns = std::chrono::duration<double, std::nano>(t3 - t2).count();

    uint64_t naive_check = naive_fifo_out();

    puts("zmm_fifo");
    printf("  Time : %.2f ms  (%.1f ns/op)\n", zmm_ns / 1e6, zmm_ns / N);
    printf("  Check: 0x%lx\n\n", zmm_check);

    puts("native");
    printf("  Time : %.2f ms  (%.1f ns/op)\n", naive_ns / 1e6, naive_ns / N);
    printf("  Check: 0x%lx\n\n", naive_check);

    return 0;
}
