#pragma once

#include <stddef.h>  // size_t
#include <stdint.h>

/** Sponge rate of Keccak-512 in bytes (1600 - 2 * 512 bits). */
#define KECCAK512_RATE 72
/** Digest length of Keccak-512 in bytes. */
#define KECCAK512_DIGEST_BYTES 64

// Legacy Keccak-512 (0x01 padding, not SHA3-512) context
typedef struct {
    uint64_t s[25];
    size_t pos;
    int squeezing;
} keccak512_ctx;

void keccak512_init(keccak512_ctx *ctx);
void keccak512_absorb(keccak512_ctx *ctx, const uint8_t *in, size_t inlen);
void keccak512_finalize(keccak512_ctx *ctx);
/** Write the KECCAK512_DIGEST_BYTES digest to `out`. */
void keccak512_squeeze(keccak512_ctx *ctx, uint8_t *out);
void keccak512_clear(keccak512_ctx *ctx);
