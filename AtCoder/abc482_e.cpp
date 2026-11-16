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

const int N = 200'000 + 10;  
int n; 
vi adj[N];
vi get_dist(int src) { 
    vi d(n, -1); 
    queue<int> q; 
    q.push(src); 
    d[src] = 0; 
    while(sz(q)) { 
        int u = q.front(); q.pop(); 
        for(int v : adj[u]) { 
            if(d[v] == -1) { 
                d[v] = d[u] + 1; 
                q.push(v); 
            }
        }
    }
    return d; 
}
pii get_farthest(int src) { 
    auto d = get_dist(src); 
    int mx = *max_element(all(d)); 
    rep(i,0,n) { 
        if(d[i] == mx) { 
            return {i, mx}; 
        }
    }
}   

int color[N]; 

signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0);

    cin >> n; 
    rep(i,1,n) { 
        int u, v; cin >> u >> v; 
        u--, v--; 
        adj[u].push_back(v); 
        adj[v].push_back(u); 
    }
    rep(i,0,n) cin >> color[i]; 

    auto [u1, d1] = get_farthest(0); 
    auto [u2, d2] = get_farthest(u1); 
    vi path;  { 
        queue<int> q; 
        q.push(u1); 
        vi par(n, -1);
        par[u1] = -100;  
        while(sz(q)) { 
            int u = q.front(); q.pop(); 
            for(int v : adj[u]) { 
                if(par[v] == -1) { 
                    par[v] = u; 
                    q.push(v); 
                }
            }
        }
        for(int i = u2; i != -100; i = par[i]) path.push_back(i); 
    }

    auto go = [&](int src, int ban) { 
        queue<int> q; 
        vi dis(n, -1) ; 
        q.push(src);
        dis[src] = 0; 
        while(sz(q)) { 
            int u = q.front(); q.pop(); 
            for(int v : adj[u]) {
                if(v == ban) continue;  
                if(dis[v] == -1) { 
                    dis[v] = dis[u] + 1; 
                    q.push(v); 
                }
            }
        } 
        vi res; 
        int mx = *max_element(all(dis)) ; 
        rep(i,0,n) { 
            if(dis[i] == mx) res.push_back(i); 
        }
        return res; 
    };  

    if(sz(path) % 2 == 0) { 
        int u1 = path[sz(path) / 2 - 1], u2 = path[sz(path) / 2]; 
        auto v1 = go(u1, u2), v2 = go(u2, u1); 
        map<int, int> cnt; 
        for(auto i : v1) cnt[color[i]]++; 
        ll ans = 0; 
        for(int i : v2) ans += cnt[color[i]]; 
        cout << ans << "\n"; 
    }else{ 
        int u = path[sz(path) / 2]; 
        auto dis = get_dist(u); 
        int mx = *max_element(all(dis));  
        ll ans = 0; 
        map<int,int> cnt, todo; 
        auto dfs = [&](auto &&self, int u, int p) -> void { 
            if(dis[u] == mx) cnt[color[u]] ++; 
            for(int v : adj[u]) { 
                if(v == p) continue; 
                self(self, v, u); 
            }
        };
        for(int v : adj[u]) { 
            cnt.clear(); 
            dfs(dfs, v, u); 
            for(auto [f, s] : cnt) { 
                ans += 1LL * s * todo[f]; 
            }
            for(auto [f, s] : cnt) { 
                todo[f] += s; 
            }
        }
        cout << ans << "\n"; 
    }

}
