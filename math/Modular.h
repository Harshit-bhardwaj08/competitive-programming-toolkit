/**
 * Modular Arithmetic Utilities
 *
 * Description:
 *   A collection of fundamental modular arithmetic operations used in
 *   competitive programming. All results are in [0, MOD).
 *
 *   Included:
 *     - modPow(base, exp, mod)         → base^exp mod m
 *     - modInverse(a, mod)             → modular inverse of a mod m (m must be prime)
 *     - modInverseExtGCD(a, mod)       → inverse using Extended Euclidean (works for any coprime m)
 *     - gcd(a, b), lcm(a, b)          → GCD and LCM
 *     - extGCD(a, b, x, y)            → ax + by = gcd(a, b) solver
 *     - Precomputed factorials/inverses for fast nCr mod p
 *
 * When to use:
 *   - Counting problems with large numbers: "answer mod 10^9+7"
 *   - Combination/permutation formulas (nCr mod p)
 *   - Solving linear congruences
 *   - Modular division (a/b mod p = a * inverse(b) mod p)
 *
 * Time Complexity:
 *   modPow: O(log exp)
 *   modInverse: O(log mod)
 *   extGCD: O(log(min(a,b)))
 *   nCr precomputation: O(N), each query O(1)
 */

#pragma once
#include "../template.h"

// Fast modular exponentiation: computes base^exp mod modulus in O(log exp)
ll modPow(ll base, ll exp, ll modulus) {
    ll result = 1;
    base %= modulus;
    if (base < 0) base += modulus;
    while (exp > 0) {
        if (exp & 1) result = result * base % modulus;
        base = base * base % modulus;
        exp >>= 1;
    }
    return result;
}

// Modular inverse using Fermat's little theorem.
// Requires 'modulus' to be prime and gcd(a, modulus) = 1.
ll modInverse(ll a, ll modulus = MOD) {
    return modPow(a, modulus - 2, modulus);
}

// Extended Euclidean Algorithm: finds x, y such that a*x + b*y = gcd(a, b).
// Returns gcd(a, b). x and y are set via reference.
ll extGCD(ll a, ll b, ll& x, ll& y) {
    if (b == 0) { x = 1; y = 0; return a; }
    ll x1, y1;
    ll g = extGCD(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}

// Modular inverse using Extended GCD — works for any modulus (not just prime).
// Requires gcd(a, modulus) = 1, i.e., a and modulus must be coprime.
ll modInverseExtGCD(ll a, ll modulus = MOD) {
    ll x, y;
    ll g = extGCD(a, modulus, x, y);
    if (g != 1) return -1;  // No inverse if gcd != 1
    return (x % modulus + modulus) % modulus;
}

ll gcd(ll a, ll b) { return b == 0 ? a : gcd(b, a % b); }
ll lcm(ll a, ll b) { return a / gcd(a, b) * b; }  // Divide before multiply to avoid overflow

// ─── Precomputed Factorials for nCr mod p ────────────────────────────────────
// Usage: call precomputeFactorials(maxN) once, then use nCr(n, r).

const int MAXN = 1e6 + 5;
ll factTable[MAXN];
ll invFactTable[MAXN];

void precomputeFactorials(int maxN, ll modulus = MOD) {
    factTable[0] = 1;
    for (int i = 1; i <= maxN; i++)
        factTable[i] = factTable[i - 1] * i % modulus;
    invFactTable[maxN] = modPow(factTable[maxN], modulus - 2, modulus);
    for (int i = maxN - 1; i >= 0; i--)
        invFactTable[i] = invFactTable[i + 1] * (i + 1) % modulus;
}

// Returns C(n, r) mod p (binomial coefficient). Call precomputeFactorials first.
ll nCr(int n, int r, ll modulus = MOD) {
    if (r < 0 || r > n) return 0;
    return factTable[n] % modulus * invFactTable[r] % modulus * invFactTable[n - r] % modulus;
}

/* ─── Example Usage ──────────────────────────────────────────────────────────
int main() {
    setupIO();
    cout << modPow(2, 10, MOD)         << "\n";  // 1024
    cout << modInverse(3, MOD)         << "\n";  // 333333336 (3 * x ≡ 1 mod 1e9+7)
    cout << gcd(48, 18)                << "\n";  // 6
    cout << lcm(4, 6)                  << "\n";  // 12

    precomputeFactorials(1000000);
    cout << nCr(10, 3)                 << "\n";  // 120 (10 choose 3)
    cout << nCr(1000000, 500000)       << "\n";  // Very large number mod 1e9+7
}
*/
