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

const ll inf = 1LL << 62; 

signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0);

    int n, m; cin >> n >> m; 
    vi v(n); rep(i,0,n) cin >> v[i]; 

    ll total = accumulate(all(v), 0LL); 
    ll goal = total / m ;
    ll ans = 0; 
    rep(i,0,n) { 
        if(v[i] % goal == 0) { 
            ans += v[i] / goal - 1; 
        }else{ 
            ans += v[i] / goal ;
        }
        v[i] %= goal; 
    }

    vl dp(1<<n,inf); 
    dp[0] = 0; 
    rep(msk,1,1<<n) { 
        ll h = 0; 
        rep(i,0,n) if(msk >> i & 1) { 
            h += v[i]; 
        }
        rep(i,0,n) if(msk >> i & 1) { 
            ll wo = h - v[i], cur = wo % goal + v[i], extra = 0; 
            if(cur > goal) extra = 1; 
            dp[msk] = min(dp[msk], dp[msk ^ 1 << i] + extra); 
        }
    }
    cout << ans + dp.back() << "\n"; 
}
