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

const int mod = 998244353; 
int add(int a, int b) { return a + b >= mod ? a + b - mod : a + b; }
int sub(int a, int b) { return a < b ? a - b + mod : a - b; }
int mul(ll a, ll b) { return a * b % mod; }

signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0);
	
    int n, m; cin >> n >> m; 
    vector adj(n, vii()); 
    rep(i,0,m) { 
        int u, v, w; 
        cin >> u >> v >> w; 
        u--, v-- ; 
        adj[u].emplace_back(v, w); 
    }

    vi d(n, -1); 
    d[0] = 0 ; 
    vii cur(1, {0, 0}); 
    while(sz(cur)) { 
        map<int, tuple<int,int,int>> mp;   
        for(auto [u, id] : cur) { 
            for(auto [v, w] : adj[u]) { 
                if(d[v] != -1) continue; 
                if(!mp.count(v)) { 
                    mp[v] = { id, w, u } ; 
                }else{ 
                    auto [last_id, last_w, last_u] = mp[v]; 
                    if(last_id > id || (last_id == id && last_w > w)) { 
                        mp[v] = { id, w, u } ; 
                    }
                }
            }
        }
        vector<tuple<int,int,int>> vs; 
        for(auto [v, foo] : mp) {
            auto [id, w, from] = foo;  
            d[v] = add(mul(d[from], 10), w); 
            vs.emplace_back(id, w, v);  
        }
        sort(all(vs)) ; 
        vii nxt; 
        for(int l = 0, r, id = 0; l < sz(vs); l = r, id++) { 
            r = l + 1; 
            while(r < sz(vs) && get<0>(vs[l]) == get<0>(vs[r]) && get<1>(vs[l]) == get<1>(vs[r])) r++; 
            rep(i,l,r) { 
                nxt.emplace_back(get<2>(vs[i]), id); 
            }
        }
        cur = nxt; 
    } 
    rep(i,1,n) cout << d[i] << "\n"; 
}
