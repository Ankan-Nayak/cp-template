#include <bits/stdc++.h>
using namespace std;

#define int long long
int n;
vector<int> A, B;

int dp[200005];
int rec(int i) {
  if (i >= n) return 0;
  if (dp[i] !=  -1) return dp[i];
  int ans = -1e18;
 
 // dp[i] = max ans who is present in i and can chose
 // why - rec(i+1) ?? if we skip = other gets the decision making power will maximise his ans
 // so if he makes +ve the same -ve I will get
  ans = max({ans, A[i] - B[i] + rec(i + 1), -rec(i + 1)});
  return dp[i] = ans;
}

void reset(int N) {
  for (int i = 0; i <= N; ++i) {
    dp[i] = -1;
  }
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int tc;
    cin >> tc;
    while (tc--) {
      cin >> n;
      vector<int> a(n), b(n);
      for (int i = 0; i < n; ++i) {
        cin >> a[i];
      }
      for (int i = 0; i < n; ++i) {
        cin >> b[i];
      }

      A = a, B = b;

      reset(n);

      int ans = rec(0);

      // cout << ans << endl;

      if (ans > 0) {
        cout << "Sunny\n";
      } else if (ans == 0) {
        cout << "Draw\n";
      } else {
        cout << "Aubrey\n";
      }
    }

    return 0;
}
/*
 * WRITE STUFFS DOWN
 * DON'T GET STUCK ON ONE APPROACH
 */