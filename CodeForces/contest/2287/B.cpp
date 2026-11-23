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
    vl v(n); rep(i,0,n) cin >> v[i]; 
    vl p = v; 
    rep(i,1,n) p[i] += p[i - 1]; 

    auto sum = [&](int l, int r) { 
        if(l == 0) return p[r]; 
        return p[r] - p[l - 1]; 
    };

    ll lo = *max_element(all(v)) - 1, hi = 100'000'000'000'000LL + 10; 
    // ll lo = *max_element(all(v)) - 1, hi = 30; 
    vector<bool> s(n, false); 
    while(hi - lo > 1) { 
        ll mi = lo + (hi - lo) / 2; 
        fill(all(s), false); 
        // cerr << "mi: " << mi << "\n";
        int suf = n; 
        rep(i,0,n) { 
            int le = i, ri = n; 
            while(ri - le > 1) { 
                int mi2 = le + ri >> 1; 
                if(sum(i, mi2) > mi) { 
                    ri = mi2; 
                }else{ 
                    le = mi2; 
                }
            }
            // cerr << "i: " << i << "  ri: " << ri << "\n"; 
            if(ri != n) { 
                s[i] = true; 
                suf = min(suf, ri); 
            }
        }
        rep(i,suf,n) s[i] = true; 
        ll total = 0; 
        rep(i,0,n) if(s[i]) total += v[i]; 
        // cerr << "total: " << total << "\n"; 
        if(total > mi) lo = mi; 
        else hi = mi; 
    }
    cout << hi << "\n"; 
}


signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0);

	int tt; cin >> tt; 
	while(tt--) solve();
}
