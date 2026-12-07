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

vi num, st;
vector<vector<ii>> ed;
vector<ll>ans;
int Time;
template<class F> int dfs(int at, int par, F& f) {
    int me = num[at] = ++Time, top=me;
    for(auto [y, e]:ed[at]) if(e!=par) {
        if(num[y]) {
            top=min(top,num[y]);
            if(num[y]<me)st.pb(e);
        } else {
            int si=sz(st);
            int up = dfs(y,e,f);
            top=min(top,up);
            if(up==me) {
                st.pb(e); f(vi(begin(st)+si,end(st))); st.resize(si);
            }
            else if(up<me) st.pb(e);
            else {ans.pb(e);}
        }
    }
    return top;
}

template<class F> void bicomps(F f) {
    num.assign(sz(ed),0);
    forn(i,sz(ed)) if(!num[i]) dfs(i,-1,f);
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll n, m;
    cin >> n >> m;
    vector<pair<ll,ll>>v(m);
    ed.resize(n+1);
    forn(i,m)
    {
        ll a, b;
        cin >> a >> b;
        ed[a].eb(b,i);
        ed[b].eb(a,i);
        v[i]={a,b};
    }

    bicomps([&](const vi&edgelist){});

    cout << sz(ans) << '\n';
    for(auto k:ans)
        cout << v[k].fr << ' ' << v[k].se << '\n';
    return 0;
}
