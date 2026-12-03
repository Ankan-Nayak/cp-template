#include <bits/stdc++.h>
using namespace std;

#define int long long

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int tc;
    cin >> tc;
    while (tc--) {
      int n, k, ans = 0;
      cin >> n >> k;
      vector<int> a(n);
      for (int i = 0; i < n; ++i) {
        cin >> a[i];
      }
        
      sort(a.begin(), a.end());

      for (int duel = 2; duel <= n; duel *= 2) {

        int maxWinCount = 0;

        int total = 0;
        int chosen = duel;
        int half = chosen / 2;

        vector<int> match;
        for (int i = 0, j = n - 1; i < half; ++i, --j) {
          match.push_back(a[i]);
          match.push_back(a[j]);
        }

        sort(match.rbegin(), match.rend());

        vector<int> pref(n + 2);
        for (int i = 0; i < match.size(); ++i) {
          pref[i + 1] = pref[i] + match[i];
        }

        
        int i = match.size();
        while (i > 1) {
          int r = i, l = i - half + 1;
          int sum = pref[r] - pref[l - 1];
          //cout << l << ' ' << r << ' ' << sum << ' ' << maxWinCount << endl;
          total += sum * maxWinCount++; // win
          total -= sum; // lose

          i -= half;
          half /= 2;
        }
        total += pref[1] * maxWinCount;

        total -= k * (chosen - 1);
        ans = max(ans, total);
      }

      cout << ans << endl;

    }

    return 0;
}
/*
 * WRITE STUFFS DOWN
 * DON'T GET STUCK ON ONE APPROACH
 */