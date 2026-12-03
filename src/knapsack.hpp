#ifndef KNAPSACK_HPP
#define KNAPSACK_HPP
#include <vector>
#include <algorithm>
using std::vector; using std::max;

// 1) Recursion pura: Theta(2^n)
inline int mochila_recursivo(const vector<int>& w, const vector<int>& v, int i, int c) {
    if (i == 0 || c == 0) return 0;
    int sin = mochila_recursivo(w, v, i-1, c);
    if (w[i-1] > c) return sin;
    return max(sin, v[i-1] + mochila_recursivo(w, v, i-1, c - w[i-1]));
}

// 2) Memoization (top-down)
inline int mochila_memo_rec(const vector<int>& w, const vector<int>& v, int i, int c,
                            vector<vector<int>>& memo) {
    if (i == 0 || c == 0) return 0;
    int& r = memo[i][c];
    if (r != -1) return r;
    int sin = mochila_memo_rec(w, v, i-1, c, memo);
    if (w[i-1] > c) return r = sin;
    return r = max(sin, v[i-1] + mochila_memo_rec(w, v, i-1, c - w[i-1], memo));
}
inline int mochila_memoization(const vector<int>& w, const vector<int>& v, int W) {
    int n = w.size();
    vector<vector<int>> memo(n+1, vector<int>(W+1, -1));
    return mochila_memo_rec(w, v, n, W, memo);
}

// 3) Tabulation 2D: K[i][c]; permite reconstruir los items elegidos
inline vector<vector<int>> mochila_tabla(const vector<int>& w, const vector<int>& v, int W) {
    int n = w.size();
    vector<vector<int>> K(n+1, vector<int>(W+1, 0));
    for (int i = 1; i <= n; i++)
        for (int c = 0; c <= W; c++) {
            K[i][c] = K[i-1][c];
            if (w[i-1] <= c) K[i][c] = max(K[i][c], v[i-1] + K[i-1][c - w[i-1]]);
        }
    return K;
}
inline int mochila_tabulacion(const vector<int>& w, const vector<int>& v, int W) {
    return mochila_tabla(w, v, W)[w.size()][W];
}
inline vector<int> mochila_reconstruir(const vector<int>& w, const vector<int>& v, int W) {
    vector<vector<int>> K = mochila_tabla(w, v, W);
    vector<int> elegidos; int c = W;
    for (int i = w.size(); i >= 1; i--)
        if (K[i][c] != K[i-1][c]) { elegidos.push_back(i-1); c -= w[i-1]; }
    std::reverse(elegidos.begin(), elegidos.end());
    return elegidos;
}

// 4) Optimizacion espacial: arreglo 1D, capacidad recorrida de mayor a menor
inline int mochila_1d(const vector<int>& w, const vector<int>& v, int W) {
    vector<int> dp(W+1, 0);
    for (size_t i = 0; i < w.size(); i++)
        for (int c = W; c >= w[i]; c--)
            dp[c] = max(dp[c], v[i] + dp[c - w[i]]);
    return dp[W];
}
#endif
