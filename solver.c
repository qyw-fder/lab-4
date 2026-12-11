/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"

static int all_fit(int count, uint32_t stride)
{
    cache_flush();
    for (int i = 0; i < count; ++i)
        cache_load(i * stride);
    for (int i = 0; i < count; ++i)
        if (!cache_load(i * stride))
            return 0;
    return 1;
}

void solve(void)
{
    int b = 0;
    cache_flush();
    cache_load(0);
    while (cache_load(1u << b))
        ++b;

    uint32_t stride = 1u << (b + 9);
    int ways = 1;
    while (all_fit(ways + 1, stride))
        ++ways;

    int s = 0;
    while (all_fit(ways + 1, 1u << (b + s)))
        ++s;

    cache_flush();
    cache_store(0);
    int allocate = cache_load(0);

    int policy = POLICY_LRU;
    if (ways > 1) {
        int misses[2] = {0, 0};
        for (int probe = 0; probe < 2; ++probe) {
            for (int trial = 0; trial < 64; ++trial) {
                cache_flush();
                for (int i = 0; i < ways; ++i)
                    cache_load(i * stride);
                cache_load(0);
                cache_load(ways * stride);
                misses[probe] += !cache_load(probe * stride);
            }
        }
        if (misses[0] == 64 && misses[1] == 0)
            policy = POLICY_FIFO;
        else if (misses[0] != 0 || misses[1] != 64)
            policy = POLICY_RANDOM;
    }
    report(b, s, ways, policy, allocate);
}
