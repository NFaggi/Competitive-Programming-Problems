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

const int MOD = 1e9 + 7;

vector<vector<ll>> mul(vector<vector<ll>> a, vector<vector<ll>> b)
{
    vector<vector<ll>> ans(sz(a), vector<ll>(sz(a[0]), 0));
    forn(k, sz(b))
    {
        forn(i, sz(a))
        {
            forn(j, sz(a[0]))
            {
                ans[i][k] = (ans[i][k] + (a[i][j] * b[j][k]) % MOD) % MOD;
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

    ll n;
    cin >> n;
    vector<vector<ll>> in(6, vector<ll>(6, 0));
    forn(i, 6)
    {
        in[i][0] = 1;
        forsn(j, 1, 6)
        {
            in[i][j] = 1;
            forn(k, j)
            {
                in[i][j] = (in[i][j] + in[i][j - (k + 1)]) % MOD;
            }
        }
    }

    if (n <= 6)
        cout << in[0][n-1] << '\n';
    else
    {
        vector<vector<ll>>v={
            {0,0,0,0,0,1},
            {1,0,0,0,0,1},
            {0,1,0,0,0,1},
            {0,0,1,0,0,1},
            {0,0,0,1,0,1},
            {0,0,0,0,1,1}
        };
        in = mul(in,binpow(v, n - 6));

        cout << in[0][5] << '\n';
    }

    return 0;
}
