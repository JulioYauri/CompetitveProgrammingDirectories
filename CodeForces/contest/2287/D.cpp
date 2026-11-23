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

const ll mod = (119 << 23) + 1, root = 62; // = 998244353
ll modpow(ll a, ll exp) { 
    ll ans = 1; 
    while(exp > 0) { 
        if(exp & 1) ans = ans * a % mod; 
        a = a * a % mod; 
        exp >>= 1; 
    }
    return ans; 
}

// For p < 2^30 there is also e.g. 5 << 25, 7 << 26, 479 << 21
// and 483 << 21 (same root). The last two are > 10^9.
typedef vector<ll> vl;
void ntt(vl &a) {
	int n = sz(a), L = 31 - __builtin_clz(n);
	static vl rt(2, 1);
	for (static int k = 2, s = 2; k < n; k *= 2, s++) {
		rt.resize(n);
		ll z[] = {1, modpow(root, mod >> s)};
		rep(i,k,2*k) rt[i] = rt[i / 2] * z[i & 1] % mod;
	}
	vi rev(n);
	rep(i,0,n) rev[i] = (rev[i / 2] | (i & 1) << L) / 2;
	rep(i,0,n) if (i < rev[i]) swap(a[i], a[rev[i]]);
	for (int k = 1; k < n; k *= 2)
		for (int i = 0; i < n; i += 2 * k) rep(j,0,k) {
			ll z = rt[j + k] * a[i + j + k] % mod, &ai = a[i + j];
			a[i + j + k] = ai - z + (z > ai ? mod : 0);
			ai += (ai + z >= mod ? z - mod : z);
		}
}
vl conv(const vl &a, const vl &b) {
	if (a.empty() || b.empty()) return {};
	int s = sz(a) + sz(b) - 1, B = 32 - __builtin_clz(s),
	    n = 1 << B;
	int inv = modpow(n, mod - 2);
	vl L(a), R(b), out(n);
	L.resize(n), R.resize(n);
	ntt(L), ntt(R);
	rep(i,0,n)
		out[-i & (n - 1)] = (ll)L[i] * R[i] % mod * inv % mod;
	ntt(out);
	return {out.begin(), out.begin() + s};
}

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

void solve() {
    int n; cin >> n; 
    string s; cin >> s; 
    vi p(n); 
    rep(i,0,n) cin >> p[i], p[i]--; 
    vl v(n * 2); 
    rep(i,0,sz(v)) { 
        v[i] = s[i % n] - 'a' + 1; 
    }
    reverse(all(v)); 

    int lo = -1, hi = n + 1;  
    vl w1(n), w2(n), res1, res2; 
    vector<pair<ll,ll>> res(n); 
    while(hi - lo > 1) { 
        int mi = lo + hi >> 1;
        fill(all(w1), 0); 
        fill(all(w2), 0);  
        rep(i,0,mi) { 
            w1[p[i]] = rng() % mod; 
            w2[p[i]] = rng() % mod; 
        }
        res1 = conv(v, w1); 
        res2 = conv(v, w2); 
        res1 = vl(res1.begin() + n, res1.begin() + 2 * n); 
        res2 = vl(res2.begin() + n, res2.begin() + 2 * n); 
        rep(i,0,n) res[i] = {res1[i], res2[i]}; 
        sort(all(res));
        bool ok = false;  
        rep(i,1,n) { 
            if(res[i] == res[i - 1]) { 
                ok = true; 
                break; 
            }
        }
        if(ok) lo = mi; 
        else hi = mi; 
    }
    cout << lo << "\n"; 
}


signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0);

	int tt; cin >> tt; 
	while(tt--) solve();
}
