for (int i = 0; i < n; i++)
    for (int j = 0; j < n; j++)         // O(n²)

for (int i = 1; i <= n; i++)
    for (int j = i; j <= n; j += i)     // n/1 + n/2 + ... + n/n = n·H(n) → O(n log n)