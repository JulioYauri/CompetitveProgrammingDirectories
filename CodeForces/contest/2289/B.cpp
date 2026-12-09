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
    int n, k; cin >> n >> k; 
    vi v(n); 
    rep(i,0,n) cin >> v[i], v[i]--; 

    vi eq(n); 
    rep(i,1,n) eq[i] = (v[i] != v[i - 1]); 
    rep(i,1,n) eq[i] += eq[i - 1]; 

    auto check = [&](int l, int r) { 
        if(l == r) return true; 
        return eq[r] - eq[l] == 0; 
    }; 

    int ans = 0; 
    rep(pos,1,k+1) { 
        int l = pos - 1, r = n - (k - l - 1) - 1;
        // cerr << "pos: " << pos << " " << l << " " << r << "\n"; 
        ans += check(l, r); 
    }  

    cout << ans << "\n"; 
}


signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0);

	int tt; cin >> tt; 
	while(tt--) solve();
}
