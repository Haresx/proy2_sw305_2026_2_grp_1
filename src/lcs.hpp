#ifndef LCS_HPP
#define LCS_HPP
#include <string>
#include <vector>
#include <algorithm>
using std::string; using std::vector; using std::max;

// 1) Recursion pura: T(n,m) = Theta(2^(n+m)) en el peor caso
inline int lcs_recursivo(const string& X, const string& Y, int i, int j) {
    if (i == 0 || j == 0) return 0;
    if (X[i-1] == Y[j-1]) return 1 + lcs_recursivo(X, Y, i-1, j-1);
    return max(lcs_recursivo(X, Y, i-1, j), lcs_recursivo(X, Y, i, j-1));
}

// 2) Memoization (top-down): cada subproblema (i,j) se resuelve una sola vez
inline int lcs_memo_rec(const string& X, const string& Y, int i, int j,
                        vector<vector<int>>& memo) {
    if (i == 0 || j == 0) return 0;
    int& r = memo[i][j];
    if (r != -1) return r;
    if (X[i-1] == Y[j-1]) return r = 1 + lcs_memo_rec(X, Y, i-1, j-1, memo);
    return r = max(lcs_memo_rec(X, Y, i-1, j, memo), lcs_memo_rec(X, Y, i, j-1, memo));
}
inline int lcs_memoization(const string& X, const string& Y) {
    vector<vector<int>> memo(X.size()+1, vector<int>(Y.size()+1, -1));
    return lcs_memo_rec(X, Y, (int)X.size(), (int)Y.size(), memo);
}

// 3) Tabulation (bottom-up) con tabla completa: permite reconstruir la subsecuencia
inline vector<vector<int>> lcs_tabla(const string& X, const string& Y) {
    int n = X.size(), m = Y.size();
    vector<vector<int>> L(n+1, vector<int>(m+1, 0));
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            L[i][j] = (X[i-1] == Y[j-1]) ? L[i-1][j-1] + 1 : max(L[i-1][j], L[i][j-1]);
    return L;
}
inline int lcs_tabulacion(const string& X, const string& Y) {
    return lcs_tabla(X, Y)[X.size()][Y.size()];
}
inline string lcs_reconstruir(const string& X, const string& Y) {
    vector<vector<int>> L = lcs_tabla(X, Y);
    string s; int i = X.size(), j = Y.size();
    while (i > 0 && j > 0) {
        if (X[i-1] == Y[j-1]) { s.push_back(X[i-1]); i--; j--; }
        else if (L[i-1][j] >= L[i][j-1]) i--;
        else j--;
    }
    std::reverse(s.begin(), s.end());
    return s;
}

// 4) Optimizacion espacial: solo 2 filas, O(min(n,m)) memoria; devuelve solo la longitud
inline int lcs_dos_filas(const string& A, const string& B) {
    const string& X = (A.size() >= B.size()) ? A : B;   // filas: la cadena mayor
    const string& Y = (A.size() >= B.size()) ? B : A;   // columnas: la menor
    int n = X.size(), m = Y.size();
    vector<int> prev(m+1, 0), curr(m+1, 0);
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++)
            curr[j] = (X[i-1] == Y[j-1]) ? prev[j-1] + 1 : max(prev[j], curr[j-1]);
        std::swap(prev, curr);
    }
    return prev[m];
}
#endif
