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

const int LIM = 1<<7;
const int inf = 1<<20;  
void solve() {
    int n; cin >> n; 
    vi v(n); rep(i,0,n) cin >> v[i]; 

    int ans = 0 ; 
    rep(msk,0,LIM) { 
        vi dp(LIM, inf);
        dp[0] = 0;  
        int le = 0, cnt = 0; 
        for(int x : v) { 
            if((x & msk) == x) { 
                vi ndp(LIM, inf); 
                rep(i,0,LIM) { 
                    if(dp[i] == inf) continue; 
                    ndp[i | x] = min(ndp[i | x], dp[i] + 1); 
                }
                rep(i,0,LIM) dp[i] = min(dp[i], ndp[i]); 
            }else{ 
                le |= x; 
                cnt++; 
            }
        }
        rep(i,0,LIM) { 
            if((i | le) > msk && dp[i] < inf) { 
                ans = max(ans, n - (dp[i] + cnt)); 
            }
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
