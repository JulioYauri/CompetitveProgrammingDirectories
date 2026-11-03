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

struct line { 
    ll a, b; 
    line(ll a = 0, ll b = 0) : a(a), b(b) { }
    ll eval(ll x) { return  1LL * a * x + b ; }
};
const ll inf = 1LL << 62; 
struct LiChao { 
    struct node { 
        node *l, *r; 
        line f; 
        node(ll a = 0, ll b = 0) : f(a, b), l(0), r(0) { }
        node(line v) { f = v; l = r = 0; }
    };
    node *root; 
    int siz;
    int cnt;  
    void init(int siz_) { siz = siz_; root = 0; cnt = 0; }
    
    void insert(line& v, int l, int r, node* &nd) { 
        if(!nd) { 
            nd = new node(v); 
            cnt++; 
            return; 
        }
        ll tl = nd -> f.eval(l), tr = nd -> f.eval(r); 
        ll vl = v.eval(l), vr = v.eval(r);
        if(tl >= vl && tr >= vr) return; 
        if(tl < vl && tr < vr) { 
            nd -> f = v; 
            return; 
        }
        ll mi = l + (r - l) / 2; 
        if(tl < vl) swap(nd -> f, v); 
        if(nd -> f.eval(mi) > v.eval(mi)) insert(v, mi + 1, r, nd -> r); 
        else { 
            swap(nd -> f, v); 
            insert(v, l, mi, nd -> l); 
        }
    }
    void add_line(ll a, ll b) { 
        line v(a, b); 
        insert(v, -siz, siz, root); 
    } 

    ll query(ll x, int l, int r, node* &nd) { 
        if(!nd) return -inf; 
        if(l == r) return nd -> f.eval(x); 

        int mid = l + (r - l) / 2 ; 
        if(mid >= x) return max(nd -> f.eval(x), query(x, l, mid, nd -> l)); 
        return max(nd -> f.eval(x), query(x, mid + 1, r, nd -> r)); 
    }   
    void add(ll a, ll b) { 
        add_line(-a, -b); 
    }
    ll q(int x) { return -query(x, -siz, siz, root); }
};

const int N = 100'000 + 10; 
LiChao t[N];
vector<line> ls[N]; 
vi adj[N]; 
int a[N], b[N]; 
ll ans[N]; 

void dfs(int u, int p = -1) { 
    t[u].init(N); 
    for(int v : adj[u]) { 
        if(v == p) continue; 
        dfs(v, u); 
        if(sz(ls[u]) < sz(ls[v])) { 
            swap(t[u], t[v]); 
            swap(ls[u], ls[v]); 
        } 
        while(sz(ls[v])) { 
            auto l = ls[v].back(); ls[v].pop_back(); 
            t[u].add(l.a, l.b); 
            ls[u].emplace_back(l.a, l.b); 
        }
        ls[v].shrink_to_fit(); 
    }
    if(sz(adj[u]) == 1 && u != 1) { 
        ans[u] = 0; 
    }else{ 
        ans[u] = t[u].q(a[u]); 
    }
    t[u].add(b[u], ans[u]); 
    ls[u].emplace_back(b[u], ans[u]);
}

signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0);
    
    int n; cin >> n; 
    rep(i,1,n+1) cin >> a[i]; 
    rep(i,1,n+1) cin >> b[i]; 

    rep(i,1,n) { 
        int u, v; cin >> u >> v; 
        adj[u].push_back(v); 
        adj[v].push_back(u); 
    }

    dfs(1); 
    rep(i,1,n+1) cout << ans[i] << " "; 
    cout << "\n"; 

}
