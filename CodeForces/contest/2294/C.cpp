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
	int n; cin >> n; 
    vi v(n); rep(i,0,n) cin >> v[i]; 

    ll total = accumulate(all(v), 0LL), ans = 0, s = 0; 
    map<ll,int> mp; 
    rep(i,0,n-1) { 
        s += v[i]; 
        ll rhs = (total - s + 1); 
        if(s != 0) { 
            if(rhs != 0) { 
                if(s % rhs == 0 && mp.count(s / rhs)) ans += mp[s / rhs]; 
            }
        }else{ 
            if(rhs == 0) { 
                ans += i; 
            }else{
                if(mp.count(0)) ans += mp[0]; 
            } 
        }
        mp[s]++; 
    }
    cout << ans << "\n"; 
}


signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0);

	int tt; cin >> tt; 
	while(tt--) solve();
}
