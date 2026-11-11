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

const int N = 100'000 + 10; 
int a[N], pos[N]; 
bool done[5 * N]; 
vii qL[N], qR[N]; 
ll ans[5 * N]; 
int n, qq; 

int lso(int n) {return (n & (-n));}

template<typename T> 
struct FenwickTree {
    vector<T> ft; 
    FenwickTree(int m) {ft.assign(m + 1, 0);};
    T rsq(int j) {
        T sum = 0;
        for(; j; j -= lso(j)) sum += ft[j];
        return sum;
    }
    void upd(int i, T v) {
        for(; i < ft.size(); i += lso(i)) ft[i] += v;
    }
};

const int inf = 100'000 + 2; 
struct SegmentTreeMin{
    vi tree; 
    int n;
    SegmentTreeMin(int n) : n(n) , tree(2 * n + 5, inf) {}  
    void upd(int p, int v){ 
        p += n; 
        for(tree[p] = v; p > 1; p>>=1) tree[p>>1] = min(tree[p],tree[p^1]) ;  
    }
    int query(int l, int r){ // [l, r)
        int res = inf; 
        for(l += n, r += n; l < r; l >>= 1, r >>= 1){
            if(l & 1) res = min(res, tree[l++]);  
            if(r & 1) res = min(res, tree[--r]);
        }
        return res;
    }
};
struct SegmentTreeMax{
    vi tree; 
    int n;
    SegmentTreeMax(int n) : n(n) , tree(2 * n + 5, -inf) {}  
    void upd(int p, int v){ 
        p += n; 
        for(tree[p] = v; p > 1; p>>=1) tree[p>>1] = max(tree[p],tree[p^1]) ;  
    }
    int query(int l, int r){ // [l, r)
        int res = -inf; 
        for(l += n, r += n; l < r; l >>= 1, r >>= 1){
            if(l & 1) res = max(res, tree[l++]);  
            if(r & 1) res = max(res, tree[--r]);
        }
        return res;
    }
};

const int lim = 3; 
SegmentTreeMin st_min(N);
SegmentTreeMax st_max(N);  
void solve(int lo, int hi) { 
    if(hi - lo <= lim) return; 
    int mi = lo + hi >> 1;
    // [lo, mi][mi + 1, hi] 
    { // calcular lo de la izq
        rep(i,mi+1,hi+1) st_min.upd(a[i], pos[a[i]]); 
        FenwickTree<ll> ft(hi - (mi + 1) + 1); 
        set<int> nums {0, inf};
        map<pii,pair<ll,ll>> histo; 
        ll cur = 0;
        auto dis_mid = [&](int x) -> ll { 
            if(x == 0 || x == inf) return 0; 
            return (mi + 1) - pos[x] ; 
        }; 
        auto dis = [&](int n1, int n2) { 
            if(n1 == 0 || n1 == inf || n2 == 0 || n2 == inf) return 0; 
            return abs(pos[n1] - pos[n2]); 
        };
        for(int i = mi; i >= lo; i--) { 
            auto [ptr, foo] = nums.insert(a[i]); 
            int prv = *prev(ptr); 
            int nxt = *next(ptr); 
            cur -= dis(prv, nxt); 
            cur += dis(a[i], nxt); 
            cur += dis(a[i], prv); 
            if(histo.count({prv, nxt})) { 
                auto [wh, val] = histo[{prv, nxt}]; 
                histo.erase({prv, nxt}); 
                ft.upd(wh, -val); 
            }
            { 
                int was = st_min.query(prv, a[i] + 1); 
                if(was != inf && was <= hi) { 
                    ll profit = -dis(prv, a[i]) + dis_mid(a[i]) + dis_mid(prv); 
                    int ft_pos = was - (mi + 1) + 1; 
                    ft.upd(ft_pos, profit); 
                    histo[{prv, a[i]}] = { ft_pos, profit };
                }
            }
            { 
                int was = st_min.query(a[i], nxt + 1); 
                if(was != inf && was <= hi) { 
                    ll profit = -dis(a[i], nxt) + dis_mid(a[i]) + dis_mid(nxt); 
                    int ft_pos = was - (mi + 1) + 1; 
                    ft.upd(ft_pos, profit); 
                    histo[{a[i], nxt}] = {ft_pos, profit}; 
                }
            }
            for(auto [ri, idx] : qL[i]) { 
                if(done[idx] || ri <= mi) continue; 
                ans[idx] += cur + ft.rsq(ri - (mi + 1) + 1); 
            }
        }
        rep(i,mi+1,hi+1) st_min.upd(a[i], inf); 
    }
    { // calcular lo de la derecha
        rep(i,lo,mi+1) st_max.upd(a[i], pos[a[i]]);     
        FenwickTree<ll> ft(mi - lo + 1); 
        set<int> nums {0, inf}; 
        map<pii, pair<ll,ll>> histo; 
        ll cur = 0; 
        auto dis_mid = [&](int x) -> ll { 
            if(x == 0 || x == inf) return 0; 
            return pos[x] - (mi + 1); 
        }; 
        auto dis = [&](int n1, int n2) { 
            if(n1 == 0 || n1 == inf || n2 == 0 || n2 == inf) return 0; 
            return abs(pos[n1] - pos[n2]); 
        };
        rep(i,mi+1,hi+1) { 
            auto [ptr, foo] = nums.insert(a[i]); 
            int prv = *prev(ptr); 
            int nxt = *next(ptr); 
            cur -= dis(prv, nxt); 
            cur += dis(prv, a[i]); 
            cur += dis(a[i], nxt); 
            if(histo.count({prv, nxt})) { 
                auto [wh, val] = histo[{prv, nxt}]; 
                histo.erase({prv, nxt}); 
                ft.upd(wh, -val); 
            }
            { 
                int was = st_max.query(prv, a[i] + 1); 
                if(was != -inf && was >= lo) { 
                    ll profit = -dis(prv, a[i]) + dis_mid(prv) + dis_mid(a[i]); 
                    int ft_pos = mi - was + 1; 
                    ft.upd(ft_pos, profit); 
                    histo[{prv, a[i]}] = {ft_pos, profit}; 
                }
            }
            { 
                int was = st_max.query(a[i], nxt + 1); 
                if(was != -inf && was >= lo) { 
                    ll profit = -dis(a[i], nxt) + dis_mid(nxt) + dis_mid(a[i]); 
                    int ft_pos = mi - was + 1; 
                    ft.upd(ft_pos, profit); 
                    histo[{a[i], nxt}] = {ft_pos, profit}; 
                }
            }
            for(auto [li, idx] : qR[i]) { 
                if(done[idx] || li >= mi + 1) continue; 
                ans[idx] += cur + ft.rsq(mi - li + 1); 
                done[idx] = true; 
            }
        }
        rep(i,lo,mi+1) st_max.upd(a[i], -inf); 
    }
    solve(lo, mi); 
    solve(mi + 1, hi); 
}

signed main() {
	ios_base::sync_with_stdio(false);
    cin.tie(0);

    cin >> n >> qq; 
    rep(i,1,n+1) { 
        cin >> a[i]; 
        pos[a[i]] = i; 
    }

    rep(i,0,qq) { 
        int l, r; cin >> l >> r; 
        if(r - l <= lim) { 
            if(l == r) { 
                ans[i] = 0; 
                continue; 
            }
            set<int> s(a + l, a + r + 1); 
            ll total = 0; 
            auto ptr = s.begin(); 
            while(next(ptr) != s.end()) { 
                int u = *ptr, v = *(next(ptr)); 
                total += abs(pos[u] - pos[v]); 
                ptr++;
            }
            ans[i] = total; 
            continue; 
        }
        qL[l].emplace_back(r, i); 
        qR[r].emplace_back(l, i); 
    }
    solve(1, n); 
    rep(i,0,qq) cout << ans[i] << "\n"; 
}
