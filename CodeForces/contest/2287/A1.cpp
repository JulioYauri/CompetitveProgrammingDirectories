#include <bits/stdc++.h>
using namespace std;

#define rep(i, a, b) for(int i = a; i < (b); ++i)
#define all(x) begin(x), end(x)
#define sz(x) (int)(x).size()
typedef long long ll; 
typedef vector<ll> vl; 
typedef pair<int, int> pii;
typedef vector<int> vi;
typedef vector<vector<int> > vvi;
typedef vector<pii> vii;


void solve() {
    int x, y, m; 
    cin >> x >> y >> m; 
    string s; cin >> s;

    int siz = x + y + m; 
    vector<vector<bool>> dp(siz + 1, vector<bool>(siz + 1, false)); 
    dp[x][y] = true; 
    int ans = x + y; 
    for(char c : s) { 
        vector ndp(siz + 1, vector<bool>(siz + 1, false)); 
        if(c == '+') { 
            rep(i,0,siz+1) { 
                rep(j,0,siz+1) { 
                    if(!dp[i][j]) continue;
                    if(i > 0) { 
                        ndp[i - 1][j + 1] = true; 
                    } 
                    if(j > 0) { 
                        ndp[i][j + 1] = true; 
                    }
                }
            }
        }else{ 
            rep(i,0,siz+1) { 
                rep(j,0,siz+1) { 
                    if(!dp[i][j]) continue; 
                    if(j > 0) { 
                        ndp[i + 1][j - 1] = true; 
                    }
                    if(i > 0) { 
                        ndp[i - 1][j] = true; 
                    }
                }
            }
        }
        swap(dp, ndp); 
        rep(i,0,siz+1) rep(j,0,siz+1) { 
            if(dp[i][j]) ans = max(ans, i + j); 
        }
    }
    cout << ans << "\n"; 
}


signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0);

	int tt; cin >> tt; 
	while(tt--) solve();
}
