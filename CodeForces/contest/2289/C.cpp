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
    vi v(n + 1); 
    rep(i,1,n+1) cin >> v[i]; 

    vi pos(n + 1); 
    rep(i,1,n+1) pos[v[i]] = i ; 

    set<int> s {0, n + 1}; 
    ll ans = 0; 
    rep(x,1,n+1) { 
        auto ptr = s.insert(pos[x]).first; 
        if(*next(ptr) == pos[x] + 1) { 
            ans += *next(ptr) - *prev(ptr) - 1; 
        }else if(*prev(ptr) == pos[x] - 1) { 
            ans += *next(ptr) - *prev(ptr) - 1;
        }else{ 
            ans += 2; 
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
