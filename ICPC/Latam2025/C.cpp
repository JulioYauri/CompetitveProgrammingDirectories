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


struct Z { 
    ll n, d; 
    Z(ll n_ = 0, ll d_ = 1) : n(n_), d(d_) { 
        ll g = gcd(n, d); 
        this -> n /= g; 
        this -> d /= g; 
    }
    bool operator<(const Z& rhs) const { 
        return n * rhs.d < d * rhs.n; 
    }
    bool operator==(const Z& rhs) const { 
        return n == rhs.n && d == rhs.d; 
    }
    Z operator+(const Z& rhs) const { 
        Z res; 
        res.n = n * rhs.d + rhs.n * d; 
        res.d = rhs.d * d; 
        ll g = gcd(res.n, res.d); 
        res.n /= g; 
        res.d /= g; 
        return res; 
    }
};

const int N = 100'000 + 10; 
using pit = pair<ll,ll> ; 
pit t[N * 4]; 
pit operator+(const pit& lhs, const pit& rhs) { 
    return {lhs.first + rhs.first, lhs.second + rhs.second }; 
}
void upd(int v, int tl, int tr, int pos, pit x) { 
    if(tl == tr) { 
        t[v] = x; 
        return; 
    }
    int tm = tl + tr >> 1; 
    if(pos <= tm) upd(v * 2, tl, tm, pos, x); 
    else upd(v * 2 + 1, tm + 1, tr, pos, x); 
    t[v] = t[v * 2] + t[v * 2 + 1]; 
} 

pit query(int v, int tl, int tr, int l, int r) { 
    if(l > r) return {0, 0}; 
    if(tl == l && r == tr) return t[v]; 
    int tm = tl + tr >> 1; 
    return query(v * 2, tl, tm, l, min(r, tm)) + query(v * 2 + 1, tm + 1, tr, max(l, tm + 1), r); 
}

int F(int v, int tl, int tr, ll goal) { 
    if(t[v].first < goal) return -1; 
    if(tl == tr) return tl; 
    int tm = tl + tr >> 1; 
    int le = F(v * 2, tl, tm, goal); 
    if(le != -1) return le; 
    return F(v * 2 + 1, tm + 1, tr, goal - t[v * 2].first); 
}

signed main() {
	ios_base::sync_with_stdio(false);
    cin.tie(0);

    int n, s, k; cin >> n >> s >> k;
    vector<tuple<int,int,int>> v(n);
    rep(i,0,n) { 
        auto &[h, l, u] = v[i]; 
        cin >> h >> l >> u; 
    }
    sort(all(v)); 
    
    vi mx(n); 
    map<Z, vii> evs;  
    rep(i,0,n) { 
        auto &[h, l, u] = v[i]; 
        Z lo(l, h), hi(u, h); 
        evs[lo].emplace_back(i, 1); 
        evs[hi].emplace_back(i, -1); 
        mx[i] = k / h; 
    }

    bool ok = false; 
    Z ans; 
    for(auto [z, p_ev] : evs) { 
        for(auto [who, s] : p_ev) { 
            if(s == 1) { 
                upd(1, 0, n - 1, who, { mx[who], 1LL * mx[who] * get<0>(v[who])}); 
            }
        }

        int pos = F(1,0,n-1,s); 
        if(pos != -1) { 
            // construyo ans 
            auto le = query(1, 0, n - 1, 0, pos - 1);
            ll have = le.second, rem = s - le.first; 
            ll total = have + rem * get<0>(v[pos]);
            ll g = gcd(total, z.d); 
            Z here(total / g * z.n, z.d / g); 
            if(!ok) { 
                ans = here; 
            }else{ 
                if(here < ans) ans = here; 
            }
            ok = true; 
        }
        for(auto [who, s] : p_ev) { 
            if(s == -1) { 
                upd(1, 0, n - 1, who, { 0, 0 }); 
            }
        }
    }   
    if(ok) { 
        cout << ans.n << " " << ans.d << "\n"; 
    }else{ 
        cout << "*\n"; 
    }
}
