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
struct PersistentLiChao { 
    struct node { 
        node *l, *r; 
        line f; 
        node(ll a = 0, ll b = 0) : f(a, b), l(0), r(0) { }
        node(line v) { f = v; l = r = 0; }
    };
    int siz;
    PersistentLiChao(int siz_) { siz = siz_; } 
    node *clone(node *t) { 
        return new node(*t); 
    }
    node* insert(node* nd, line v, int l, int r) { 
        if(!nd) { 
            return new node(v);  
        }
        ll tl = nd -> f.eval(l), tr = nd -> f.eval(r); 
        ll vl = v.eval(l), vr = v.eval(r);
        if(tl >= vl && tr >= vr) return nd; 

        // modify the node
        node *cur = clone(nd); 
        if(tl < vl && tr < vr) { 
            cur -> f = v; 
            return cur; 
        }
        ll mi = l + (r - l) / 2; 
        if(tl < vl) swap(cur -> f, v); 
        if(cur -> f.eval(mi) > v.eval(mi)) { 
            cur -> r = insert(cur -> r, v, mi + 1, r); 
        } else { 
            swap(cur -> f, v);
            cur -> l = insert(cur -> l, v, l, mi); 
        }
        return cur; 
    }

    node* add_line(node* root, ll a, ll b) { 
        line v(a, b); 
        return insert(root, v, -siz, siz); 
    } 

    ll query(node *nd, ll x, int l, int r) { 
        if(!nd) return -inf; 
        if(l == r) return nd -> f.eval(x); 

        int mid = l + (r - l) / 2 ; 
        if(mid >= x) return max(nd -> f.eval(x), query(nd -> l, x, l, mid)); 
        return max(nd -> f.eval(x), query(nd -> r, x, mid + 1, r)); 
    }   
    ll query(node *nd, ll x) { 
        return query(nd, x, -siz, siz); 
    }
};

using Ln = PersistentLiChao::node ; 
const int NAX = 1'000'000'000 + 2; 
signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0);

    int n; cin >> n; 
    vii toks(n); 
    rep(i,0,n) cin >> toks[i].first >> toks[i].second; 


    PersistentLiChao lc(NAX); 
    int qq; cin >> qq;
    vector<Ln*> roots(qq + 1, nullptr); 
    rep(i,1,qq+1) { 
        int a, b; cin >> a >> b; 
        roots[i] = lc.add_line(roots[i - 1], a, b); 
    }

    vvi ans(qq + 1); 
    int idx = 1; 
    for(auto [x, y] : toks) { 
        int lo = 0, hi = sz(roots); 
        while(hi - lo > 1) { 
            int mi = lo + hi >> 1; 
            if(lc.query(roots[mi], x) > y) { 
                hi = mi; 
            }else { 
                lo = mi; 
            }
        }
        if(hi <= qq) ans[hi].push_back(idx); 
        idx++; 
    }
    rep(i,1,qq+1) { 
        cout << sz(ans[i]) << " "; 
        for(int x : ans[i]) cout << x << " "; 
        cout << "\n"; 
    }
}
