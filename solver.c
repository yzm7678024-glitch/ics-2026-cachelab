/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"

void solve(void)
{
    int b = 0;
    int E = 0;
    int s = 0;
    int wa;
    int n, i, all_hit;

    /* Find b */
    cache_flush();
    cache_load(0);
    while (b < 31 && cache_load(1u << b))
        b++;

    /* Find E */
    for (n = 1; n <= 17; n++)
    {
        cache_flush();

        for (i = 0; i < n; i++)
            cache_load((uint32_t)i << 16);

        all_hit = 1;

        for (i = 0; i < n; i++)
        {
            if (!cache_load((uint32_t)i << 16))
            {
                all_hit = 0;
                break;
            }
        }

        if (!all_hit)
        {
            E = n - 1;
            break;
        }
    }

    /* Find s */
    for (s = 1; s <= 9; s++)
    {
        cache_flush();

        /* Fill set 0 */
        for (i = 0; i < E; i++)
            cache_load((uint32_t)i << 17);

        /* Load a new block */
        cache_load(1u << (b + s));

        /* Check whether eviction occurred */
        all_hit = 1;

        for (i = 0; i < E; i++)
        {
            if (!cache_load((uint32_t)i << 17))
            {
                all_hit = 0;
                break;
            }
        }

        if (!all_hit)
            break;
    }
    /* Find write-allocate policy */
    cache_flush();
    cache_store(0);
    wa = cache_load(0);
    /* Find replacement policy */
    int policy = POLICY_LRU;

    if (E > 1)
    {
        int possible_lru = 1;
        int possible_fifo = 1;
        int hit, target;
        uint32_t stride = 1u << (b + s);

        for (n = 0; n < 40; n++)
        {
            cache_flush();

            /* Fill set 0 */
            for (i = 0; i < E; i++)
                cache_load((uint32_t)i * stride);

            /* Access the first block again */
            cache_load(0);

            /* Load a new block to cause eviction */
            cache_load((uint32_t)E * stride);

            /* Alternately check block A and block B */
            target = n % 2;
            hit = cache_load((uint32_t)target * stride);

            /* Compare with LRU and FIFO predictions */
            if (hit != (target == 0))
                possible_lru = 0;

            if (hit != (target == 1))
                possible_fifo = 0;

            /* Neither deterministic policy matches */
            if (!possible_lru && !possible_fifo)
                break;
        }

        if (possible_lru)
            policy = POLICY_LRU;
        else if (possible_fifo)
            policy = POLICY_FIFO;
        else
            policy = POLICY_RANDOM;
    }

    report(b, s, E, policy, wa);
}