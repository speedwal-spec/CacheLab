/* Infer parameters solely from the public hit/miss interface. */
#include "solver.h"

void solve(void)
{
    int b = 0, s = 0, E = 1, write_allocate;
    int lru = 1, fifo = 1;
    uint32_t stride;

    cache_flush();
    cache_load(0);
    while (cache_load(1u << b))
        ++b;

    /* b+s <= 16: this stride maps every probe to set zero. The first
     * batch that cannot all survive has E+1 distinct blocks, under ANY
     * policy, including RANDOM. Re-read every block, not only block zero. */
    stride = 1u << 16;
    for (int n = 2; n <= 17; ++n) {
        int all_hit = 1;
        cache_flush();
        for (int i = 0; i < n; ++i)
            cache_load((uint32_t)i * stride);
        for (int i = 0; i < n; ++i)
            if (!cache_load((uint32_t)i * stride))
                all_hit = 0;
        if (!all_hit) {
            E = n - 1;
            break;
        }
    }

    /* At spacing 2^(b+t), E+1 blocks fit iff t < s: they occupy at
     * least two sets, with at most ceil((E+1)/2) <= E blocks per set. */
    for (s = 1; s <= 9; ++s) {
        int all_hit = 1;
        stride = 1u << (b + s);
        cache_flush();
        for (int i = 0; i <= E; ++i)
            cache_load((uint32_t)i * stride);
        for (int i = 0; i <= E; ++i)
            if (!cache_load((uint32_t)i * stride))
                all_hit = 0;
        if (!all_hit)
            break;
    }

    cache_flush();
    cache_store(0);
    write_allocate = cache_load(0);

    /* Fill 0..E-1, touch 0, then insert E: LRU evicts 1; FIFO evicts 0.
     * Use separate flushes for the two witnesses so probes cannot alter
     * each other's evidence. A RANDOM cache matching either deterministic
     * policy in 64 pairs has probability at most 2 * (1/4)^64. */
    if (E > 1) {
        for (int trial = 0; trial < 64 && (lru || fifo); ++trial) {
            for (int witness = 0; witness < 2; ++witness) {
                int hit;
                cache_flush();
                for (int i = 0; i < E; ++i)
                    cache_load((uint32_t)i * stride);
                cache_load(0);
                cache_load((uint32_t)E * stride);
                hit = cache_load((uint32_t)witness * stride);
                if (hit != (witness == 0))
                    lru = 0;
                if (hit != (witness == 1))
                    fifo = 0;
            }
        }
    }
    report(b, s, E, lru ? POLICY_LRU : fifo ? POLICY_FIFO : POLICY_RANDOM,
           write_allocate);
}
