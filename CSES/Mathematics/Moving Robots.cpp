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

long double mat[64][101][8][8], grad[8][8];
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    ll k;
    cin >> k;
    ll r = 0;
    forn(i, 8)
        forn(j, 8)
            mat[r++][0][i][j] = 1;
    forn(i, 8)
        forn(j, 8)
            grad[i][j] = 4;
    forn(i, 8)
        grad[i][0] = grad[0][i] = grad[7][i] = grad[i][7] = 3;
    grad[0][0] = grad[0][7] = grad[7][0] = grad[7][7] = 2;
    long double des, uno = 1;

    auto calc = [&](ll x, ll y, ll z, ll w)
    {
        des = des + mat[z][w - 1][x][y] * (uno / grad[x][y]);
    };

    forn(o, 64)
    {
        forsn(t, 1, 101)
        {
            forn(i, 8)
            {
                forn(j, 8)
                {
                    des = 0;
                    if (i > 0)
                        calc(i - 1, j, o, t);
                    if (i + 1 < 8)
                        calc(i + 1, j, o, t);
                    if (j > 0)
                        calc(i, j - 1, o, t);
                    if (j + 1 < 8)
                        calc(i, j + 1, o, t);
                    mat[o][t][i][j] = des;
                }
            }
        }
    }

    long double ans = 0, act;

    forn(i, 8)
    {
        forn(j, 8)
        {
            act = 1;
            forn(o, 64)
            {
                act = act * (uno - mat[o][k][i][j]);
            }
            ans = ans + act;
        }
    }
    cout << fixed << setprecision(6) << ans << '\n';
    return 0;
}
