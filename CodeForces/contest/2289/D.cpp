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

int lso(int n) {return (n & (-n));}

// las consultas están indexadas en 1
template<typename T> 
struct FenwickTree {
    vector<T> ft; 
    FenwickTree(int m) {ft.assign(m + 1, 0);};
    T rsq(int j) {
        T sum = 0;
        for(; j; j -= lso(j)) sum += ft[j];
        return sum;
    }
    void upd(int i, T v) {
        for(; i < ft.size(); i += lso(i)) ft[i] += v;
    }
};


void solve() {
    int n; cin >> n; 
    vl v(n); rep(i,0,n) cin >> v[i]; 
    rep(i,1,n) v[i] += v[i - 1]; 

    if(*min_element(all(v)) < 0) { 
        cout << "-1\n"; return; 
    }

    vl c = v; 
    sort(all(c)); 
    c.erase(unique(all(c)), c.end()); 

    rep(i,0,n) v[i] = lower_bound(all(c), v[i]) - c.begin() + 1; 
    ll ans = 0; 
    FenwickTree<ll> ft(sz(c)); 
    for(int i = n - 1; i >= 0; i--) { 
        ans += ft.rsq(v[i] - 1); 
        ft.upd(v[i], 1); 
    }    

    cout << ans << "\n"; 
}


signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0);

	int tt; cin >> tt; 
	while(tt--) solve();
}
