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

#define fr first
#define se second

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll n;
    cin >> n;
    vector<ll>v(n);
    forn(i,n)
        cin >> v[i];

    vector<ll>basis(30,0);

    forn(i,n)
    {
        dforn(j,30)
        {
            if((1<<j)&v[i])
            {
                if(!basis[j])
                {
                    basis[j]=v[i];
                    break;
                }
                else
                {
                    v[i]=v[i]^basis[j];
                }
            }
        }
    }

    ll ans=1;
    dforn(i,30)
    {
        if(basis[i])
            ans=ans*2ll;
    }
    cout << ans << '\n';
    return 0;
}
