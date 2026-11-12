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

const int inf = 1 << 25;
const int L = 2;  
struct NodeMin { 
    int a[L][L];
    NodeMin() { }
    NodeMin(int x) { 
        rep(i,0,L) rep(j,0,L) a[i][j] = inf; 
        if(x == 2) { 
            a[0][0] = a[1][1] = 1; 
        }else{ 
            a[x][x] = 1; 
        }
    }
    NodeMin operator+(const NodeMin &rhs) const { 
        NodeMin res(1) ; 
        res.a[1][1] = inf;  
        rep(le,0,L) { 
            rep(le_m,0,L) { 
                if(a[le][le_m] >= inf) continue; 
                rep(ri_m,0,L) rep(ri,0,L) { 
                    if(rhs.a[ri_m][ri] >= inf) continue; 
                    res.a[le][ri] = min(res.a[le][ri], a[le][le_m] + rhs.a[ri_m][ri] - (le_m == ri_m)); 
                }
            }
        }
        return res; 
    }   
};
struct NodeMax{ 
    int a[L][L];
    NodeMax() { }
    NodeMax(int x) { 
        rep(i,0,L) rep(j,0,L) a[i][j] = -inf; 
        if(x == 2) { 
            a[0][0] = a[1][1] = 1; 
        }else{ 
            a[x][x] = 1; 
        }
    }
    NodeMax operator+(const NodeMax &rhs) const { 
        NodeMax res(1);
        res.a[1][1] = -inf;  
        rep(le,0,L) { 
            rep(le_m,0,L) { 
                if(a[le][le_m] <= -inf) continue; 
                rep(ri_m,0,L) rep(ri,0,L) { 
                    if(rhs.a[ri_m][ri] <= -inf) continue; 
                    res.a[le][ri] = max(res.a[le][ri], a[le][le_m] + rhs.a[ri_m][ri] - (le_m == ri_m)); 
                }
            }
        }
        return res; 
    }   
};

template<class T> 
struct SegTree { 
    int n; 
    vector<T> t; 
    SegTree(vi &v) { 
        n = sz(v); 
        t.resize(4 * n + 3); 
        build(1, 0, n - 1, v); 
    }
    void build(int v, int tl, int tr, vi &arr) { 
        if(tl == tr) { 
            t[v] = T(arr[tl]); 
            return; 
        }
        int tm = tl + tr >> 1; 
        build(v * 2, tl, tm, arr); 
        build(v * 2 + 1, tm + 1, tr, arr); 
        t[v] = t[v * 2] + t[v * 2 + 1]; 
    }
    void upd(int v, int tl, int tr, int pos, int x) { 
        if(tl == tr) { 
            t[v] = T(x); 
            return; 
        }
        int tm = tl + tr >> 1; 
        if(pos <= tm) upd(v * 2, tl, tm, pos, x); 
        else upd(v * 2 + 1, tm + 1, tr, pos, x); 
        t[v] = t[v * 2] + t[v * 2 + 1]; 
    }
    void upd(int pos, int x) { 
        upd(1, 0, n - 1, pos, x) ; 
    }
};  

void solve() {
	int n, k; cin >> n >> k;
    k++;  
    string s; cin >> s; 
    vi v(n); 
    rep(i,0,n) { 
        if(s[i] == '?') v[i] = 2; 
        else v[i] = (s[i] - '0'); 
    }
    string ans; 
    rep(le,0,2) { 
        if(v[0] != 2 && le != v[0]) continue; 
        rep(ri,0,2) { 
            if(v.back() != 2 && ri != v.back()) continue; 
            int parity = (le == ri ? 1 : 0); 
            if(parity != k % 2) continue;  
            string cur = s; 
            SegTree<NodeMin> mn(v); 
            SegTree<NodeMax> mx(v); 
            mn.upd(0, le); 
            mx.upd(0, le); 
            cur[0] = ('0' + le); 
            mn.upd(n - 1, ri); 
            mx.upd(n - 1, ri); 
            cur.back() = ('0' + ri); 
            int &cur_min = mn.t[1].a[le][ri]; 
            int &cur_max = mx.t[1].a[le][ri]; 
            if(cur_min > k || k > cur_max) continue;  
            rep(i,1,n-1) { 
                if(cur[i] != '?') continue; 
                mn.upd(i, 0); 
                mx.upd(i, 0); 
                if(cur_min > k || k > cur_max) { 
                    mn.upd(i, 1); 
                    mx.upd(i, 1); 
                    cur[i] = '1'; 
                }else{ 
                    cur[i] = '0'; 
                }
            }
            // cerr << " min, max after: " << cur_min << " " << cur_max << "\n"; 
            if(ans.empty() || ans > cur) { 
                ans = cur; 
            }
        }
    }
    if(ans.empty()) { 
        cout << "Impossible\n"; 
    }else{ 
        cout << ans << "\n"; 
    }
}


signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0);

	int tt; cin >> tt; 
	while(tt--) solve();
}
