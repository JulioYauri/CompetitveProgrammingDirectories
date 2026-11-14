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

const int N = 500 + 10; 
vi adj[N]; 
int n; 
bool ask(vi &v) { 
    cout << "? " << sz(v) << " "; 
    for(int u : v) cout << u << " "; 
    cout << endl; 
    string s; cin >> s; 
    return s == "YES"; 
}

void answer(int x) { 
    cout << "! " << x << endl ; 
}

signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0);

    cin >> n ; 
    rep(i,1,n) { 
        int u, v; cin >> u >> v; 
        adj[u].push_back(v); 
        adj[v].push_back(u); 
    }
    vi todo(n); iota(all(todo), 1); 
    sort(all(todo), [&](int i, int j)  { 
        return sz(adj[i]) < sz(adj[j]); 
    }); 

    cerr << "todo: "; 
    for(int i : todo) { 
        cerr << i << " "; 
    }
    cerr << "\n";
    int lo = 0, hi = n - 1; 
    while(hi - lo > 1) { 
        int mi = lo + hi >> 1; 
        vi cur; 
        rep(i,0,mi+1) { 
            cur.push_back(todo[i]); 
        }
        if(ask(cur)) { 
            hi = mi; 
        }else{ 
            lo = mi; 
        }
    }
    if(hi >= 2) { 
        answer(todo[hi]) ; 
        return 0; 
    }
    // 0 1 2  (lvs)
    auto good = [&](int x) -> bool{ 
        vector<bool> vis(n + 1, false); 
        queue<int> q; 
        vis[x] = true; 
        q.push(x); 
        while(sz(q)) { 
            int u = q.front(); q.pop(); 
            for(int v : adj[u]) { 
                if(vis[v]) continue; 
                if(sz(adj[v]) != 2) { 
                    vis[v] = true; 
                    continue; 
                }
                q.push(v); 
                vis[v] = true; 
            }
        }
        
        vi cur; 
        rep(i,1,n+1) { 
            if(!vis[i]) cur.push_back(i); 
        }
        return !ask(cur); 
    };

    int q = hi + 1; // <= 3
    if(q == 1) { 
        answer(todo[0]); 
    }else{ 
        if(good(todo[0])) { 
            answer(todo[0]); 
        }else{ 
            if(q == 2) { 
                answer(todo[1]); 
            }else{ 
                if(good(todo[1])) { 
                    answer(todo[1]); 
                }else{ 
                    answer(todo[2]); 
                }
            }
        }
    }

} 