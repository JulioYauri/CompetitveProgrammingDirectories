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



signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0);
	
    int n, X, Y; cin >> n >> X >> Y; 
    vi q(n), x1(n), y1(n), x2(n), y2(n); 
    rep(i,0,n) cin >> x1[i] >> y1[i] >> x2[i] >> y2[i] >> q[i]; 

    vector c(X + 2, vl(Y + 2, 0)) ; 
    rep(i,0,n) { 
        c[x1[i]][y1[i]] ++;
        c[x1[i]][y2[i] + 1] --; 
        c[x2[i] + 1][y1[i]] --;
        c[x2[i] + 1][y2[i] + 1] ++; 
    }


    ll total = accumulate(all(q), 0LL); 
    rep(i,1,X+1) rep(j,1,Y+1) { 
        c[i][j] = (c[i][j] + c[i][j - 1] + c[i - 1][j] - c[i - 1][j - 1]); 
        if(c[i][j] == 0) { 
            cout << total * (total - 1) / 2 << "\n"; 
            return 0; 
        }
    }

    auto inside = [&](int cx, int cy, int i) { 
        return cx >= x1[i] && cx <= x2[i] && cy >= y1[i] && cy <= y2[i]; 
    };

    ll ans = 0; 
    auto test = [&](int x, int y) { 
        ll in = 0, out = 0, both = 0; 
        rep(i,0,n) { 
            if(inside(x, y, i)) { 
                out += q[i]; 
            }else if(inside(X - x + 1, Y - y + 1, i)) { 
                in += q[i]; 
            }else{ 
                both += q[i]; 
            }
        }
        if(in > out) in += both; 
        else out += both; 
        ans = max(ans, in * (in - 1) / 2 + out * (out - 1) / 2);
    };
    test(1, 1); 
    test(1, Y); 
    test(X, 1); 
    test(X, Y); 
    cout << ans << "\n"; 
}
