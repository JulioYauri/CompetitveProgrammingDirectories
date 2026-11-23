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

const int N = 50000 + 15; 
bitset<N> dp[N], f[N]; 
int mu[N], ans[N]; 
bitset<N> total; 
vii qs[N]; 
vi divs[N]; 

signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0);
	
    mu[1] = 1; 
    rep(i,1,N) { 
        if(mu[i]) { 
            for(int j = i * 2; j < N; j += i) { 
                mu[j] -= mu[i]; 
            }
        }
        for(int j = i; j < N; j += i) divs[j].push_back(i); 
    }
    
    int qq; cin >> qq; 
    rep(i,0,qq) { 
        int n, m; cin >> n >> m; 
        qs[m].emplace_back(n, i); 
    }

    rep(i,1,N) { 
        // termino en i 
        for(int d : divs[i]) { 
            if(mu[d] && d < i) { 
                dp[i] ^= f[d]; 
            }
        }
        dp[i][1] = 1;   
        total ^= dp[i]; 

        for(auto [n, idx] : qs[i]) { 
            ans[idx] = total[n]; 
        }

        for(int d : divs[i]) { 
            f[d] ^= (dp[i] << 1); 
        }
    }   

    rep(i,0,qq) { 
        cout << ans[i] << "\n"; 
    }
}
