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



signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0);

    int n, m, k; cin >> n >> m >> k; 
    vi v(n); 
    rep(i,0,n) cin >> v[i]; 

    if(k == m) { 
        ll cur = accumulate(v.begin(), v.begin() + k, 0LL);
        cout << cur << " " ; 
        rep(i,0,n-m) { 
            cur -= v[i]; 
            cur += v[i + m]; 
            cout << cur << " " ; 
        }
        cout << "\n"; 
        return 0; 
    }
    
    set<pii> small, big; 
    ll total = 0; 
    rep(i,0,m) { 
        if(sz(small) < k) { 
            small.emplace(v[i], i); 
            total += v[i]; 
        }else{ 
            auto [big_val, big_i] = *small.rbegin(); 
            small.erase({big_val, big_i}); 
            total -= big_val; 
            big.emplace(v[i], i); 
            big.emplace(big_val, big_i); 
            auto [sm_val, sm_i] = *big.begin(); 
            big.erase(big.begin()); 
            small.emplace(sm_val, sm_i); 
            total += sm_val ; 
        }
    }
    cout << total << " "; 
    rep(i,0,n-m) { 
        if(small.count({v[i], i})) { 
            small.erase({v[i], i}); 
            total -= v[i]; 
        }else{ 
            big.erase({v[i], i}); 
        }
        if(sz(small) < k) { 
            auto [sm, sm_i] = *big.begin(); 
            big.erase(big.begin()); 
            if(sm < v[i + m]) { 
                small.emplace(sm, sm_i); 
                total += sm; 
                big.emplace(v[i + m], i + m); 
            }else{ 
                small.emplace(v[i + m], i + m); 
                total += v[i + m]; 
                big.emplace(sm, sm_i); 
            }
        }else{ 
            auto [big_val, big_i] = *small.rbegin(); 
            small.erase({big_val, big_i}); 
            total -= big_val; 
            big.emplace(v[i + m], i + m); 
            big.emplace(big_val, big_i); 
            auto [sm_val, sm_i] = *big.begin(); 
            big.erase(big.begin()); 
            small.emplace(sm_val, sm_i); 
            total += sm_val ; 
        }
        cout << total << " "; 
    }
    cout << "\n"; 
}
