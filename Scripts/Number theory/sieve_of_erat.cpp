vc prime(n + 1, true);
prime[0] = prime[1] = false;
for (li i = 2; sqr(i) <= n; ++i)
    if (prime[i])
        for (li j = sqr(i); j <= n; j += i) prime[j] = false;
