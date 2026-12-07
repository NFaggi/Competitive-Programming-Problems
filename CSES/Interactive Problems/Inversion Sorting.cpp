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


ll cons(ll a, ll b)
{
    ll x;
    cout << a << ' ' << b << endl;
    cin >> x;

    if (x == 0)
        exit(0);
    return x;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll n, p = 0;
    cin >> n;

    ll x = cons(1, n);
    vector<ll> pos(n, 0);

    forn(i, n)
    {
        cons(1, n);
        ll a = cons(1, n - 1);

        pos[p++] = a - x;
        x = a;
    }

    vector<ll> v = pos;
    sort(all(v));
    reverse(all(v));
    map<ll, ll> m;
    forn(i, n)
        m[pos[i]] = i;

    forn(i, n)
    {
        if (m[v[i]] != i)
        {
            cons(i + 1, m[v[i]] + 1);
            reverse(pos.begin() + i, pos.begin() + m[v[i]] + 1);
            forn(j, n)
                m[pos[j]] = j;
        }
    }
    return 0;
}
