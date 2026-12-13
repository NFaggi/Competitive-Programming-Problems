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

struct SuffixArray
{
    vi sa, lcp;
    SuffixArray(string s, int lim = 256)
    {
        s.pb(0);
        int n = sz(s), k = 0, a, b;
        vi x(all(s)), y(n), ws(max(n, lim));
        sa = lcp = y, iota(all(sa), 0);
        for (int j = 0, p = 0; p < n; j = max(1, j * 2), lim = p)
        {
            p = j, iota(all(y), n - j);
            forn(i, n) if (sa[i] >= j) y[p++] = sa[i] - j;
            fill(all(ws), 0);
            forn(i, n) ws[x[i]]++;
            forsn(i, 1, lim) ws[i] += ws[i - 1];
            dforn(i, n) sa[--ws[x[y[i]]]] = y[i];
            swap(x, y), p = 1, x[sa[0]] = 0;
            forsn(i, 1, n) a = sa[i - 1], b = sa[i], x[b] = (y[a] == y[b] && y[a + j] == y[b + j]) ? p - 1 : p++;
        }
        for (int i = 0, j; i < n - 1; lcp[x[i++]] = k)
            for (k &&k--, j = sa[x[i] - 1]; s[i + k] == s[j + k]; k++)
                ;
    }
};

struct Nodo
{
    ll val = 0, prop = 0, reset = 0;
};

vector<Nodo> seg;
vector<ll> I, D;

void res(ll nod)
{
    seg[nod].reset = 1;
    seg[nod].val = 0;
    seg[nod].prop = 0;
}

void ag(ll nod, ll x)
{
    seg[nod].val+=(D[nod] - I[nod] + 1)*x;
    seg[nod].prop+=x;
}

void prop(ll nod)
{
    if (seg[nod].reset)
    {
        res(nod*2);
        res(nod*2+1);
        seg[nod].reset=0;
    }

    if(seg[nod].prop)
    {
        ag(nod*2,seg[nod].prop);
        ag(nod*2+1,seg[nod].prop);
        seg[nod].prop=0;
    }
}

void actu(ll nod)
{
    seg[nod].val=seg[nod*2].val+seg[nod*2+1].val;
}

ll k, act, pot=1;

void update(ll a, ll b, ll nod, ll x)
{
    if (b < I[nod] || a > D[nod])
        return;
    if (a <= I[nod] && b >= D[nod])
    {
        if(nod<pot)
            prop(nod);
        if (x)
            ag(nod,1);
        else
            res(nod);

        return;
    }
    prop(nod);
    update(a, b, nod*2, x);
    update(a, b, nod*2+1, x);
    actu(nod);
}

ll calc(ll a, ll b, ll nod)
{
    if (b < I[nod] || a > D[nod])
        return 0;
    if (a <= I[nod] && b >= D[nod])
        return seg[nod].val;
    prop(nod);
    return calc(a,b,nod*2)+calc(a,b,nod*2+1);
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);
    string s;
    cin >> s >> k;
    SuffixArray v(s);

    ll n=sz(s);
    while (pot < n)
        pot = pot * 2;
    seg.resize(pot * 2);
    I.resize(pot * 2);
    D.resize(pot * 2);
    for (ll i = pot; i < pot * 2; i++)
        I[i] = D[i] = i;
    for (ll i = pot - 1; i > 0; i--)
    {
        I[i] = I[i * 2];
        D[i] = D[i * 2 + 1];
    }

    act=(n*(n+1))/2;
    ll res, pos;
    dforsn(i, 1, n+1)
    {
        update(pot, pot + (n - v.sa[i] - 1), 1, 1);
        res=calc(v.lcp[i]+pot,n-1+pot,1);
        if(act-res>=k)
        {
            act-=res;
            update(v.lcp[i]+pot,n-1+pot,1,0);
        }
        else
        {
            ll l=0, r=n-1, piv;
            pos=n-1;
            while(l<=r)
            {
                piv=(l+r)/2;
                if(act-calc(piv+pot,n-1+pot,1)>=k)
                {
                    pos=piv;
                    r=piv-1;
                }
                else
                    l=piv+1;
            }
            if(act-calc(pos+pot,n-1+pot,1)>=k)
                pos--;
            forn(j,pos+1)
            {
                cout << s[v.sa[i]+j];
            }
            cout << '\n';
            return 0;
        }
    }

    return 0;
}
