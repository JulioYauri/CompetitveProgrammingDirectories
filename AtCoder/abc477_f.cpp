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

struct SegTree { 
    int n; 
    struct node { 
        int q; 
        ll s; 
        node(int q = 0, ll s = 0) : q(q), s(s) { }
        node operator+(const node& rhs) const { 
            node res; 
            res.q = q + rhs.q; 
            res.s = s + rhs.s; 
            return res; 
        }
        void app(ll x) { 
            s += 1LL * q * x; 
        }
    };
    vl lz; 
    vector<node> t; 
    SegTree(int n) : n(n) { 
        t.resize(n * 4 + 3); 
        lz.resize(n * 4 + 3); 
    }
    void build(int v, int tl, int tr) { 
        if(tl == tr) { 
            t[v] = node(1, 0); 
            return; 
        }
        int tm = tl + tr >> 1; 
        build(v * 2, tl, tm); 
        build(v * 2 + 1, tm + 1, tr); 
        t[v] = t[v * 2] + t[v * 2 + 1]; 
    }
    void push(int v) { 
        if(lz[v] == 0) return ;
        lz[v * 2] += lz[v] ; 
        lz[v * 2 + 1] += lz[v]; 
        t[v * 2].app(lz[v]); 
        t[v * 2 + 1].app(lz[v]); 
        lz[v] = 0 ;    
    }
    void upd(int v, int tl, int tr, int l, int r, int x) { 
        if(l > tr || r < tl) return; 
        if(l <= tl && tr <= r) { 
            t[v].app(x); 
            lz[v] += x; 
            return; 
        }
        push(v); 
        int tm = tl + tr >> 1; 
        upd(v * 2, tl, tm, l, r, x); 
        upd(v * 2 + 1, tm + 1, tr, l, r, x); 
        t[v] = t[v * 2] + t[v * 2 + 1]; 
    }
    ll query(int v, int tl, int tr, int l, int r) { 
        if(l > tr || r < tl) return 0;
        if(l <= tl && tr <= r) return t[v].s; 
        push(v); 
        int tm = tl + tr >> 1; 
        return query(v * 2, tl, tm, l, r) + query(v * 2 + 1, tm + 1, tr, l, r); 
    }
    ll q(int l, int r) { return query(1, 0, n - 1, l, r); }
    void upd(int l, int r, int x) { upd(1, 0, n - 1, l, r, x); }
};

signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0);

    int n, m, qq; 
    cin >> n >> m >> qq; 
    vii v(n+1); 
    rep(i,1,n+1) cin >> v[i].first >> v[i].second; 
    
    vector<vector<tuple<int,int,int>>> evs(n + 1); 
    rep(i,0,qq) { 
        int a, b, c, d; cin >> a >> b >> c >> d; 
        evs[b].emplace_back(d, i, 1); 
        evs[b].emplace_back(c - 1, i, -1); 
        evs[a - 1].emplace_back(d, i, -1); 
        evs[a - 1].emplace_back(c - 1, i, 1); 
    }
    
    SegTree st(m + 1); 
    st.build(1, 0, m); 
    vl ans(qq); 
    rep(i,0,n+1) { 
        if(i) { 
            auto [l, r] = v[i]; 
            st.upd(l, r, 1); 
        }
        for(auto [pos, who, sgn] : evs[i]) { 
            ans[who] += 1LL * sgn * st.q(0, pos); 
        }
    }
    for(auto i : ans) cout << i << "\n"; 
}
