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

const int N = 500'000 + 10; 

ll ans[N]; 
void add(int l, int r, ll x) { 
    ans[l] += x; 
    if(r + 1 < N) ans[r + 1] -= x; 
}

vi B[N]; 

signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0);

    int n; cin >> n; 
    ll sum_a = 0 ; 
    rep(i,0,n) { 
        int a, b; cin >> a >> b; 
        B[b].push_back(a); 
        sum_a += a; 
    }

    rep(b,1,N) { 
        if(B[b].empty()) continue; 
        sort(all(B[b])); 
        for(int l = 0, r; l < sz(B[b]); l = r) { 
            r = l + 1; 
            while(r < sz(B[b]) && B[b][l] == B[b][r]) r++; 
            int a = B[b][l], tot = r - l; 
            for(int beg = b - a, val = b; beg < N; beg += b, val += b) { 
                int ri = min(N - 1, beg + b - 1); 
                add(beg, ri, 1LL * tot * val);
            }
        }
    }

    rep(i,1,N) ans[i] += ans[i - 1]; 
    int qq; cin >> qq; 
    while(qq--) { 
        int x; cin >> x; 
        ll total = 1LL * x * n + sum_a ;  
        cout << total - ans[x] << "\n"; 
    }

}
