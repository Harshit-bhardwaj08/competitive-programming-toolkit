/**
 * Algorithm: Miller-Rabin Primality Test (Deterministic)
 *
 * Description:
 *   Deterministically tests whether a number n is prime, for n up to 3.3 × 10^24
 *   (using a fixed set of witnesses). For n ≤ 3.2 × 10^18 (all 64-bit numbers),
 *   the 7-witness set {2, 325, 9375, 28178, 450775, 9780504, 1795265022} is sufficient.
 *
 *   How Miller-Rabin works:
 *     Write n-1 = 2^s * d (factor out all 2s).
 *     For each witness a:
 *       Compute p = a^d mod n.
 *       If p ≠ 1 and p ≠ n-1: square p up to s times.
 *       If we never see n-1, then n is composite.
 *
 *   Uses 128-bit multiplication to avoid overflow when computing a*b mod n
 *   for large n.
 *
 * When to use:
 *   - Testing primality of large numbers (up to 10^18)
 *   - As part of Pollard's Rho factorization
 *   - When the sieve is too slow (for a single large number)
 *
 * Time Complexity:  O(k log² N) where k = number of witnesses (here k = 7)
 * Space Complexity: O(1)
 */

#pragma once
#include "../template.h"

// Computes (base^exp) mod modulus using fast exponentiation.
// Uses __int128 to avoid overflow in intermediate multiplications.
ull modPow(ull base, ull exp, ull modulus) {
    ull result = 1;
    base %= modulus;
    while (exp > 0) {
        if (exp & 1) result = (__uint128_t)result * base % modulus;
        base = (__uint128_t)base * base % modulus;
        exp >>= 1;
    }
    return result;
}

// Performs one round of Miller-Rabin with witness 'a' for number 'n'.
// n-1 = 2^s * d
bool millerRabinRound(ull n, ull a, ull d, int s) {
    ull p = modPow(a % n, d, n);
    if (p == 1 || p == n - 1) return true;  // Probably prime

    for (int i = 0; i < s - 1; i++) {
        p = (__uint128_t)p * p % n;
        if (p == n - 1) return true;  // Passed this round
    }
    return false;  // Composite
}

// Returns true if n is prime (deterministic for n ≤ 3.3 × 10^24).
// Handles small cases and even numbers first.
bool isPrime(ull n) {
    if (n < 2) return false;
    if (n == 2 || n == 3 || n == 5 || n == 7) return true;
    if (n % 2 == 0 || n % 3 == 0 || n % 5 == 0) return false;

    // Factor out 2s: n-1 = 2^s * d
    ull d = n - 1;
    int s = 0;
    while (d % 2 == 0) { d /= 2; s++; }

    // Deterministic witness set for all n ≤ 3.3 × 10^24
    for (ull a : {2ULL, 325ULL, 9375ULL, 28178ULL, 450775ULL, 9780504ULL, 1795265022ULL}) {
        if (a >= n) continue;
        if (!millerRabinRound(n, a, d, s)) return false;  // Composite
    }
    return true;  // Prime
}

/* ─── Example Usage ──────────────────────────────────────────────────────────
int main() {
    setupIO();
    vector<ull> tests = {2, 17, 561, 1000000007, 998244353, 9999999999999999937ULL};
    for (ull n : tests)
        cout << n << " is " << (isPrime(n) ? "prime" : "composite") << "\n";
    // 2: prime, 17: prime, 561: composite (Carmichael number),
    // 1e9+7: prime, 998244353: prime, large: prime
}
*/
