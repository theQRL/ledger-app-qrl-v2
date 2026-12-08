#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "keccakf.h"
#include "keccak512.h"

// Replace with Ledger OS secure memset, e.g. os_memset
#define MEMSET memset

void keccak512_init(keccak512_ctx *ctx) {
    MEMSET(ctx, 0, sizeof(*ctx));
}

void keccak512_absorb(keccak512_ctx *ctx, const uint8_t *in, size_t inlen) {
    while (inlen--) {
        size_t i = ctx->pos++;
        ctx->s[i / 8] ^= (uint64_t) (*in++) << (8 * (i % 8));
        if (ctx->pos == KECCAK512_RATE) {
            keccakf(ctx->s);
            ctx->pos = 0;
        }
    }
}

void keccak512_finalize(keccak512_ctx *ctx) {
    ctx->s[ctx->pos / 8] ^= (uint64_t) 0x01 << (8 * (ctx->pos % 8));
    ctx->s[(KECCAK512_RATE - 1) / 8] ^= (uint64_t) 0x80 << (8 * ((KECCAK512_RATE - 1) % 8));
    keccakf(ctx->s);
    ctx->pos = 0;
    ctx->squeezing = 1;
}

void keccak512_squeeze(keccak512_ctx *ctx, uint8_t *out) {
    if (!ctx->squeezing) keccak512_finalize(ctx);
    // The digest is shorter than the rate, so one block always suffices.
    uint8_t outlen = KECCAK512_DIGEST_BYTES;
    while (outlen--) {
        *out++ = (ctx->s[ctx->pos / 8] >> (8 * (ctx->pos % 8))) & 0xFF;
        if (++ctx->pos == KECCAK512_RATE) {
            keccakf(ctx->s);
            ctx->pos = 0;
        }
    }
}

void keccak512_clear(keccak512_ctx *ctx) {
    MEMSET(ctx, 0, sizeof(*ctx));
}
