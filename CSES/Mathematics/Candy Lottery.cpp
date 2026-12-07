#include <bits/stdc++.h>
using namespace std;
#define forn(i, n) for (int i = 0; i < (n); i++)
#define forsn(i, s, n) for (int i = (s); i < (n); i++)
#define dforn(i, n) for (int i = (n) - 1; i >= 0; i--)
#define dforsn(i, s, n) for (int i = (n) - 1; i >= (s); i--)
#define sz(x) int(x.size())
#define pb push_back
#define eb emplace_back
#define dbg(x) cerr << #x << ": " << x << endl
#define all(x) begin(x), end(x)
#define se second
#define fr first
using ll = long long;
using vll = vector<ll>;
using ii = pair<int, int>;
using vi = vector<int>;

int main() {
	cin.tie(0)->sync_with_stdio(0);
    ll n, k;
    cin >> n >> k;
    fesetround(FE_TONEAREST);
	vector<long double>prob(k), exact(k);
    long double ans=0;
    long double K=k;
    forn(i,k)
    {
        
        long double x=double(i+1);
        long double act=x/K;
        prob[i]=act;
        
        
        forn(j,n-1)
            prob[i]=prob[i]*act;
        exact[i]=prob[i];    
        if(i>0)
            exact[i]=exact[i]-prob[i-1];
        ans=ans+exact[i]*x;    
    }
    
    ans = nearbyintl(ans * 1e6L) / 1e6L;
    cout << fixed << setprecision(6) << ans << '\n';
	return 0;
}
    
