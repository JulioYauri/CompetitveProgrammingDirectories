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

const int N = 80'000 * 200 + 10; 
int t[N][2], cnt[N]; 
int ct = 0; 
void add(vi &v, int val) { 
    int cur = 0;
    cnt[0] += val; 
    for(int i : v) { 
        if(!t[cur][i]) t[cur][i] = ++ct; 
        cur = t[cur][i]; 
        cnt[cur] += val; 
    }
}

signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0);

    int n, m, k; cin >> n >> m >> k; 
    string T; cin >> T; 
    vvi v(n, vi(k)); 
    rep(i,0,n) { 
        string s; cin >> s; 
        rep(j,0,k) { 
            v[i][j] = (s[j] == T[j]); 
        }
    }

    rep(i,0,n) add(v[i], 1); 
    int qq; cin >> qq; 
    while(qq--) { 
        int i, j; cin >> i >> j; 
        i--, j--; 

        if(n == m) { 
            v[i][j] ^= 1; 
            if(accumulate(all(v[i]), 0)) { 
                cout << "Yes\n"; 
            }else{ 
                cout << "No\n"; 
            }
            continue; 
        }

        add(v[i], -1); 
        v[i][j] ^= 1; 
        add(v[i], 1); 
        int cur = 0, total = 0; 
        for(int x : v[i]) { 
            if(x == 0) { 
                if(t[cur][1]) total += cnt[t[cur][1]]; 
            }
            cur = t[cur][x]; 
        }
        total += cnt[cur]; 
        if(m >= total) { 
            cout << "Yes\n"; 
        }else{ 
            cout << "No\n"; 
        }
    }

}
