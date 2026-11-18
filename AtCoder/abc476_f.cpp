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

const int N = 1500 + 10; 
ll g[N][N], r[N][N], u[N][N], l[N][N], d[N][N]; 
ll ur[N][N], dr[N][N], ul[N][N], dl[N][N]; 
ll ans[N][N]; 

signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0);
    
    int n, m; cin >> n >> m; 
    vi a(n), b(n); 
    rep(i,0,n) cin >> a[i]; 
    rep(i,0,n) cin >> b[i]; 

    rep(i,0,n) { 
        rep(j,0,n) { 
            g[i][j] = 1LL * a[i] * b[j] % m; 
        }
    }

    rep(i,0,n) { 
        rep(j,0,n) { 
            ul[i][j] = g[i][j]; 
            if(i - 1 >= 0 && j - 1 >= 0) ul[i][j] += ul[i - 1][j - 1]; 
        }
        for(int j = n - 1; j >= 0; j--) { 
            ur[i][j] = g[i][j]; 
            if(i - 1 >= 0 && j + 1 < n) ur[i][j] += ur[i - 1][j + 1]; 
        }
    }

    
    for(int i = n - 1; i >= 0; i--) { 
        rep(j,0,n) { 
            dl[i][j] = g[i][j]; 
            if(i + 1 < n && j - 1 >= 0) dl[i][j] += dl[i + 1][j - 1]; 
        }
        for(int j = n - 1; j >= 0; j--) { 
            dr[i][j] = g[i][j]; 
            if(i + 1 < n && j + 1 < n) dr[i][j] += dr[i + 1][j + 1]; 
        }
    }
    
    rep(i,0,n) { 
        for(int j = n - 1; j >= 0; j--) { 
            r[i][j] = dr[i][j] + ur[i][j] - g[i][j]; 
            if(j + 1 < n) r[i][j] += r[i][j + 1]; 
        }
        rep(j,0,n) { 
            l[i][j] = dl[i][j] + ul[i][j] - g[i][j]; 
            if(j - 1 >= 0) l[i][j] += l[i][j - 1]; 
        }
    }
    
    rep(j,0,n) { 
        rep(i,0,n) { 
            u[i][j] = ur[i][j] + ul[i][j] - g[i][j]; 
            if(i) u[i][j] += u[i - 1][j]; 
        }
        for(int i = n - 1; i >= 0; i--) { 
            d[i][j] = dr[i][j] + dl[i][j] - g[i][j]; 
            if(i + 1 < n) d[i][j] += d[i + 1][j]; 
        }
    }
    
    rep(i,0,n) rep(j,0,n) { 
        ans[0][0] += g[i][j] * max(i, j); 
    }

    rep(i,1,n) { 
        ans[i][0] = ans[i - 1][0]; 
        ans[i][0] -= d[i][0]; 
        ans[i][0] += u[i - 1][0]; 
    }

    rep(i,0,n) { 
        rep(j,1,n) { 
            ans[i][j] = ans[i][j - 1]; 
            ans[i][j] -= r[i][j]; 
            ans[i][j] += l[i][j - 1]; 
        }
    }

    ll ga = 0; 
    rep(i,0,n) { 
        rep(j,0,n) { 
            ga ^= (ans[i][j] + i * n + j); 
        }
    }   
    cout << ga << "\n"; 
}   
