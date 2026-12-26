/* SSE2's intrinsics that pixman uses, on WebAssembly's 128-bit vectors: so that pixman-sse2.c compiles here as it is.  Each is one instruction or two; both machines are little-endian with the same lanes. */
#pragma once
#include <wasm_simd128.h>
typedef v128_t __m128i; typedef v128_t __m128i_u __attribute__ ((aligned (1)));
#define SSE static inline __attribute__ ((always_inline, unused))
#define _MM_SHUFFLE(d, c, b, a) ((d) << 6 | (c) << 4 | (b) << 2 | (a))
#define _mm_prefetch(p, hint) ((void) (p))
#define TWO(name, op) SSE __m128i name (__m128i a, __m128i b) { return op (a, b); }
TWO (_mm_and_si128, wasm_v128_and) TWO (_mm_or_si128, wasm_v128_or) TWO (_mm_xor_si128, wasm_v128_xor)
TWO (_mm_add_epi16, wasm_i16x8_add) TWO (_mm_sub_epi16, wasm_i16x8_sub) TWO (_mm_mullo_epi16, wasm_i16x8_mul) TWO (_mm_add_epi32, wasm_i32x4_add) TWO (_mm_sub_epi32, wasm_i32x4_sub)
TWO (_mm_adds_epu8, wasm_u8x16_add_sat) TWO (_mm_adds_epu16, wasm_u16x8_add_sat) TWO (_mm_madd_epi16, wasm_i32x4_dot_i16x8)
TWO (_mm_packus_epi16, wasm_u8x16_narrow_i16x8) TWO (_mm_packs_epi32, wasm_i16x8_narrow_i32x4) TWO (_mm_packs_epi16, wasm_i8x16_narrow_i16x8)
TWO (_mm_cmpeq_epi8, wasm_i8x16_eq) TWO (_mm_cmpeq_epi32, wasm_i32x4_eq) TWO (_mm_cmplt_epi16, wasm_i16x8_lt) TWO (_mm_cmpgt_epi32, wasm_i32x4_gt) TWO (_mm_cmpgt_epi16, wasm_i16x8_gt)
SSE __m128i _mm_mulhi_epu16 (__m128i a, __m128i b) { return wasm_i16x8_shuffle (wasm_u32x4_extmul_low_u16x8 (a, b), wasm_u32x4_extmul_high_u16x8 (a, b), 1, 3, 5, 7, 9, 11, 13, 15); }
SSE __m128i _mm_unpacklo_epi8 (__m128i a, __m128i b) { return wasm_i8x16_shuffle (a, b, 0, 16, 1, 17, 2, 18, 3, 19, 4, 20, 5, 21, 6, 22, 7, 23); }
SSE __m128i _mm_unpackhi_epi8 (__m128i a, __m128i b) { return wasm_i8x16_shuffle (a, b, 8, 24, 9, 25, 10, 26, 11, 27, 12, 28, 13, 29, 14, 30, 15, 31); }
SSE __m128i _mm_unpacklo_epi16 (__m128i a, __m128i b) { return wasm_i16x8_shuffle (a, b, 0, 8, 1, 9, 2, 10, 3, 11); }
SSE __m128i _mm_unpackhi_epi16 (__m128i a, __m128i b) { return wasm_i16x8_shuffle (a, b, 4, 12, 5, 13, 6, 14, 7, 15); }
SSE __m128i _mm_unpacklo_epi32 (__m128i a, __m128i b) { return wasm_i32x4_shuffle (a, b, 0, 4, 1, 5); }
SSE __m128i _mm_unpackhi_epi32 (__m128i a, __m128i b) { return wasm_i32x4_shuffle (a, b, 2, 6, 3, 7); }
SSE __m128i _mm_unpacklo_epi64 (__m128i a, __m128i b) { return wasm_i64x2_shuffle (a, b, 0, 2); }
SSE __m128i _mm_unpackhi_epi64 (__m128i a, __m128i b) { return wasm_i64x2_shuffle (a, b, 1, 3); }
#define _mm_shuffle_epi32(a, n) wasm_i32x4_shuffle (a, a, (n) & 3, (n) >> 2 & 3, (n) >> 4 & 3, (n) >> 6 & 3)
#define _mm_shufflelo_epi16(a, n) wasm_i16x8_shuffle (a, a, (n) & 3, (n) >> 2 & 3, (n) >> 4 & 3, (n) >> 6 & 3, 4, 5, 6, 7)
#define _mm_shufflehi_epi16(a, n) wasm_i16x8_shuffle (a, a, 0, 1, 2, 3, 4 + ((n) & 3), 4 + ((n) >> 2 & 3), 4 + ((n) >> 4 & 3), 4 + ((n) >> 6 & 3))
#define _mm_srli_epi16(a, n) wasm_u16x8_shr (a, n)
#define _mm_slli_epi16(a, n) wasm_i16x8_shl (a, n)
#define _mm_srli_epi32(a, n) wasm_u32x4_shr (a, n)
#define _mm_slli_epi32(a, n) wasm_i32x4_shl (a, n)
#define _mm_srai_epi32(a, n) wasm_i32x4_shr (a, n)
SSE __m128i _mm_setzero_si128 (void) { return wasm_i64x2_const_splat (0); }
SSE __m128i _mm_set1_epi16 (short a) { return wasm_i16x8_splat (a); }
SSE __m128i _mm_set_epi16 (short h, short g, short f, short e, short d, short c, short b, short a) { return wasm_i16x8_make (a, b, c, d, e, f, g, h); }
SSE __m128i _mm_set_epi32 (int d, int c, int b, int a) { return wasm_i32x4_make (a, b, c, d); }
SSE __m128i _mm_cvtsi32_si128 (int a) { return wasm_i32x4_make (a, 0, 0, 0); }
SSE int _mm_cvtsi128_si32 (__m128i a) { return wasm_i32x4_extract_lane (a, 0); }
SSE int _mm_movemask_epi8 (__m128i a) { return wasm_i8x16_bitmask (a); }
SSE __m128i _mm_load_si128 (const __m128i *p) { return wasm_v128_load (p); }
SSE __m128i _mm_loadu_si128 (const __m128i_u *p) { return wasm_v128_load (p); }
SSE __m128i _mm_loadl_epi64 (const __m128i_u *p) { return wasm_v128_load64_zero (p); }
SSE void _mm_store_si128 (__m128i *p, __m128i a) { wasm_v128_store (p, a); }
SSE void _mm_storeu_si128 (__m128i_u *p, __m128i a) { wasm_v128_store (p, a); }
SSE void _mm_storel_epi64 (__m128i_u *p, __m128i a) { wasm_v128_store64_lane (p, a, 0); }
