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
    rep(i,0,n) { 
        cout << "+--"; 
    }
    cout << endl; 
    int q; cin >> q; 
    if(q == 0) { 
        cout << n << endl; 
        return;  
    }
    assert(q % 3 == 1) ; 
    int n2 = (q - 1) / 3 + 1; 
    cout << n + n2 << endl;
}


signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0);

	int tt; cin >> tt; 
	while(tt--) solve();
}
