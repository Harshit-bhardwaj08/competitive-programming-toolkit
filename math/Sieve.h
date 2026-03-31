/**
 * Algorithm: Sieve of Eratosthenes + Linear Sieve
 *
 * Description:
 *   The Sieve of Eratosthenes efficiently finds all prime numbers up to a
 *   given limit by iteratively marking multiples of each prime as composite.
 *
 *   Also includes a Linear Sieve that runs in O(N) time by ensuring each
 *   composite number is crossed off exactly once (using its smallest prime factor).
 *   The linear sieve also gives us the smallest prime factor (SPF) of each number,
 *   which enables fast factorization in O(log N) time.
 *
 * When to use:
 *   - Finding all primes up to N (N ≤ 10^7 for standard sieve)
 *   - Factorizing many numbers quickly using SPF array
 *   - Euler's totient function sieve
 *   - Pre-processing for number-theory problems
 *
 * Time Complexity:
 *   Standard sieve: O(N log log N)
 *   Linear sieve:   O(N) with O(N) space
 * Space Complexity: O(N)
 */

#pragma once
#include "../template.h"

// Standard Sieve of Eratosthenes.
// Returns all primes in [2, limit). Also fills 'isPrime' array.
vi standardSieve(int limit, vector<bool>& isPrime) {
    isPrime.assign(limit, true);
    isPrime[0] = isPrime[1] = false;

    for (int i = 2; (ll)i * i < limit; i++) {
        if (isPrime[i]) {
            for (int j = i * i; j < limit; j += i)
                isPrime[j] = false;
        }
    }

    vi primes;
    for (int i = 2; i < limit; i++)
        if (isPrime[i]) primes.push_back(i);
    return primes;
}

// Linear Sieve: O(N) time. Fills:
//   primes: all primes < limit
//   spf[i]: smallest prime factor of i
// Factorize n in O(log n): while n > 1 { factor = spf[n]; n /= factor; }
vi linearSieve(int limit, vi& spf) {
    spf.assign(limit, 0);
    vi primes;

    for (int i = 2; i < limit; i++) {
        if (spf[i] == 0) {          // i is prime
            spf[i] = i;
            primes.push_back(i);
        }
        for (int p : primes) {
            if (p > spf[i] || (ll)i * p >= limit) break;
            spf[i * p] = p;         // Smallest prime factor of i*p is p
        }
    }
    return primes;
}

// Factorize n using the SPF array built by linearSieve.
// Returns sorted list of (prime, exponent) pairs.
vector<pii> factorize(int n, const vi& spf) {
    vector<pii> factors;
    while (n > 1) {
        int p = spf[n], exp = 0;
        while (n % p == 0) { n /= p; exp++; }
        factors.push_back({p, exp});
    }
    return factors;
}

/* ─── Example Usage ──────────────────────────────────────────────────────────
int main() {
    setupIO();

    // Standard sieve up to 30
    vector<bool> isPrime;
    vi primes = standardSieve(30, isPrime);
    for (int p : primes) cout << p << " ";  // 2 3 5 7 11 13 17 19 23 29
    cout << "\n";

    // Linear sieve with SPF
    vi spf;
    vi linPrimes = linearSieve(30, spf);
    auto factors = factorize(12, spf);
    for (auto [p, e] : factors) cout << p << "^" << e << " ";  // 2^2 3^1
    cout << "\n";
}
*/
