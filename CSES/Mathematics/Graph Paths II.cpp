#include <bits/stdc++.h>

using namespace std;

#define forn(i, n) for (int i = 0; i < (n); i++)
#define forsn(i, s, n) for (int i = (s); i < (n); i++)
#define dforn(i, n) for (int i = (n) - 1; i >= 0; i--)
#define dforsn(i, s, n) for (int i = (n) - 1; i >= (s); i--)

using vi = vector<int>;
using ll = long long;
using vll = vector<ll>;
using ii = pair<int, int>;
using vii = vector<ii>;
using ld = long double;

#define all(x) begin(x), end(x)
#define sz(x) int(x.size())

#define pb push_back
#define eb emplace_back

#define fst first
#define snd second

const ll INF = 2e18;

vector<vector<ll>> mul(vector<vector<ll>> a, vector<vector<ll>> b)
{
    vector<vector<ll>> ans(sz(a), vector<ll>(sz(a[0]), INF));
    forn(k, sz(b))
    {
        forn(i, sz(a))
        {
            forn(j, sz(a[0]))
            {
                ans[i][k] = min(ans[i][k],a[i][j]+b[j][k]);
            }
        }
    }
    return ans;
}

vector<vector<ll>> binpow(vector<vector<ll>> v, ll b)
{
    if (b == 1)
        return v;
    vector<vector<ll>> ans = binpow(v, b / 2);
    ans = mul(ans, ans);
    if (b % 2)
        ans = mul(ans, v);
    return ans;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll n, m, k;
    cin >> n >> m >> k;
    vector<vector<ll>> v(n, vector<ll>(n, INF));

    forn(i, m)
    {
        ll a, b, c;
        cin >> a >> b >> c;
        v[a - 1][b - 1]=min(v[a - 1][b - 1],c);
    }

    v = binpow(v, k);
    if(v[0][n - 1]!=INF)
        cout << v[0][n - 1] << '\n';
    else
        cout << -1 << '\n';

    return 0;
}
