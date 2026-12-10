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
    int n; cin >> n; 
	vi ans;
	rep(beg,0,3) { 
		int real = (beg + sz(ans)) % 3; 
		int cur = -1; 
		rep(i,2,2*n+1) { 
			if(i % 3 == real) cur = i; 
		}
		while(cur >= 2) { 
			ans.push_back(cur); 
			cur -= 2; 
		}
	}
	cout << sz(ans) << "\n"; 
	for(int i : ans) cout << i << " " ; 
	cout << "\n"; 
}


signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0);

	int tt; cin >> tt; 
	while(tt--) solve();
}
