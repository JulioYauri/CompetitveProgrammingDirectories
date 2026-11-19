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


const int mod = 998244353; 
int mul(ll a, ll b) { return a * b % mod; }

signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0);

    int n; cin >> n; 
    vi v(n + 1); rep(i,1,n+1) cin >> v[i]; 
    int ans = 1; 
    vi st(1, 1); 
    rep(i,2,n+1) { 
        while(sz(st) && v[st.back()] < v[i]) st.pop_back(); 
        if(sz(st))  ans = mul(ans, i - st.back()) ; 
        else ans = mul(ans,  i - 1); 
        st.push_back(i); 
    }
    cout << ans << "\n"; 
}
