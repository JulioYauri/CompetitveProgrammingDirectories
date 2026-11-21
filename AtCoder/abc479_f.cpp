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

signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0);
	
    int n; cin >> n; 
    vii v(n); 
    rep(i,0,n) cin >> v[i].first; 
    rep(i,0,n) cin >> v[i].second; 

    sort(all(v)); 
    
    
    vi se(n); 
    rep(i,0,n) se[i] = v[i].second; 
    vi c = se; 
    sort(all(c)); 
    for(int &i : se) i = lower_bound(all(c), i) - c.begin() + 1; 

    ll ans = 0; 
    rep(i,0,n) { 
        ll u = v[i].first - (i + 1); 
        ll d = v[i].second - (lower_bound(all(c), v[i].second) - c.begin() + 1); 
        ans += abs(u - d); 
    }

    FenwickTree<ll> ft(n);
    for(int i = n - 1; i >= 0; i--) { 
        ans += ft.rsq(se[i]); 
        ft.upd(se[i], 1); 
    }  
    cout << ans << "\n"; 
}
