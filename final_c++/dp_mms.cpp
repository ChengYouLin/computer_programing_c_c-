#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std; // ✅ 簡化語法，適合競賽或小型程式

// Function to compute LCS table
vector<vector<int> > compute_lcs_table(const string& s, const string& t) {
    int m = s.length(), n = t.length();
    vector<vector<int> > dp(m + 1, vector<int>(n + 1, 0));

    for (int i = 1; i <= m; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (s[i - 1] == t[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            } else {
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }

    return dp;
}

// Function to reconstruct LCS string from the DP table
string reconstruct_lcs(const string& s, const string& t, const vector<vector<int> >& dp) {
    string lcs;
    int i = s.length(), j = t.length();

    while (i > 0 && j > 0) {
        if (s[i - 1] == t[j - 1]) {
            lcs += s[i - 1];
            --i;
            --j;
        } else if (dp[i - 1][j] > dp[i][j - 1]) {
            --i;
        } else {
            --j;
        }
    }

    reverse(lcs.begin(), lcs.end());
    return lcs;
}

int main() {
    string s = "243517698";
    string t = "123456789";

    auto dp = compute_lcs_table(s, t);
    string lcs = reconstruct_lcs(s, t, dp);

    cout << "LCS('" << s << "','" << t << ") = " << lcs << endl;
    return 0;
}
