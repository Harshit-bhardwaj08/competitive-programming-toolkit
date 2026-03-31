/**
 * template.h — Shared Competitive Programming Boilerplate
 *
 * Include this at the top of every solution or module.
 * Provides common typedefs, macros, and I/O setup used
 * throughout this library.
 *
 * Usage:
 *   #include "template.h"
 */

#pragma once
#include <bits/stdc++.h>
using namespace std;

// ─── Type Aliases ────────────────────────────────────────────────────────────
using ll  = long long;
using ull  = unsigned long long;
using ld   = long double;
using pii  = pair<int, int>;
using pll  = pair<ll, ll>;
using vi   = vector<int>;
using vll  = vector<ll>;
using vvi  = vector<vi>;

// ─── Constants ───────────────────────────────────────────────────────────────
const ll   INF  = 1e18;           // "Infinity" for long long distances
const int  INF32 = 1e9;          // "Infinity" for int distances
const ll   MOD  = 1e9 + 7;       // Standard modulus
const double PI = acos(-1.0);

// ─── Iteration Macros ────────────────────────────────────────────────────────
// FOR(i, start, end) → iterates i from start to end-1
#define FOR(i, start, end) for (int i = (start); i < (int)(end); i++)
// RFOR(i, end, start) → iterates i from end-1 down to start
#define RFOR(i, end, start) for (int i = (int)(end) - 1; i >= (start); i--)

// ─── Container Helpers ───────────────────────────────────────────────────────
#define all(v)   (v).begin(), (v).end()  // Full range of a container
#define rall(v)  (v).rbegin(), (v).rend() // Reverse range
#define sz(v)    (int)(v).size()         // Size as int (avoids signed/unsigned warning)
#define pb       push_back
#define mp       make_pair
#define fi       first
#define se       second

// ─── Useful Functions ────────────────────────────────────────────────────────
template<class T> inline T clamp_val(T val, T lo, T hi) {
    return max(lo, min(hi, val));
}
template<class T> inline bool chmin(T& a, const T& b) { return b < a ? a = b, true : false; }
template<class T> inline bool chmax(T& a, const T& b) { return b > a ? a = b, true : false; }

// ─── Fast I/O ────────────────────────────────────────────────────────────────
// Call setupIO() at the start of main() for faster cin/cout
inline void setupIO() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
}

/* ─── Example Usage ──────────────────────────────────────────────────────────
int main() {
    setupIO();
    int n; cin >> n;
    vi arr(n);
    FOR(i, 0, n) cin >> arr[i];
    cout << sz(arr) << "\n";
}
*/
