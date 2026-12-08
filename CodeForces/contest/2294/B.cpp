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


void solve() {
    int x, k; cin >> x >> k ; 
    int lb = (k + 1) / 2 + (k / 2) * 2; 
    int ub = (k + 1) / 2 * 3 + (k / 2) * 2; 
    cout << (lb <= x && x <= ub ? "YES\n" : "NO\n") ; 
}


signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0);

	int tt; cin >> tt; 
	while(tt--) solve();
}
