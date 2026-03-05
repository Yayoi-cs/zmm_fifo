#pragma once
#include <immintrin.h>
#include <cstdint>

static __m512i zmm = _mm512_setzero_si512();

inline void zmm_fifo_in(uint64_t v) {
    __m512i _v = _mm512_set1_epi64(v);
    zmm = _mm512_alignr_epi64(zmm, _v, 7);
}

inline uint64_t zmm_fifo_out() {
    __m512i rot = _mm512_alignr_epi64(zmm, zmm, 7);
    return _mm_cvtsi128_si64(_mm512_castsi512_si128(rot));
}
