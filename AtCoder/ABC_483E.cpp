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

const int P = 257; 
const int mod = 1'000'000'000 + 9; 
int add(int a, int b) { return a + b >= mod ? a + b - mod : a + b; }
int sub(int a, int b) { return a < b ? a - b + mod : a - b; }
int mul(ll a, ll b) { return a * b % mod; }



signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0);

    int n, m; cin >> n >> m; 
    ll ans = 0; 
    vector<unordered_map<string,int>> wo(m); 
    unordered_map<string,int> todo; 
    vector<vector<unordered_map<string,int>>> wo2(m, vector<unordered_map<string,int>>(m)); 
    vi pots(m);
    pots[0] = 1; 
    rep(i,1,m) pots[i] = mul(pots[i - 1], P); 
    rep(_,0,n) { 
        string s; cin >> s;
        rep(i,0,m) { 
            rep(j,i+1,m) { 
                int A = wo[i][s.substr(0, i) + s.substr(i + 1)]; 
                int B = wo[j][s.substr(0, j) + s.substr(j + 1)]; 
                int AB = todo[s]; 
                int tot = A + B - AB;
                ans += wo2[i][j][s.substr(0, i) + s.substr(i + 1, j - i - 1) + s.substr(j + 1)] - tot; 
            }
        }
        rep(i,0,m) { 
            int A = wo[i][s.substr(0, i) + s.substr(i + 1)]; 
            ans += sub(A, todo[s]); 
        }
        ans += todo[s]; 
        rep(i,0,m) { 
            wo[i][s.substr(0, i) + s.substr(i + 1)]++; 
        }
        rep(i,0,m) { 
            rep(j,i+1,m) { 
                wo2[i][j][s.substr(0, i) + s.substr(i + 1, j - i - 1) + s.substr(j + 1)]++; 
            }
        }
        todo[s]++;
    }
    cout << ans << "\n"; 
}
