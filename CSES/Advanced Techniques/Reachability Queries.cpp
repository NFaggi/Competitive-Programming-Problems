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

vi val, comp, z, cont;
int Time, ncomps;
template<class G, class F> int dfs(int j, G& g, F& f) {
    int low = val[j] = ++Time, x; z.pb(j);
    for(auto e:g[j]) if(comp[e]<0)
        low=min(low,val[e]?:dfs(e,g,f));
    if(low==val[j])
    {
        do {
            x=z.back(); z.pop_back();
            comp[x]=ncomps; cont.pb(x);
        } while(x!=j);
        f(cont); cont.clear(); ncomps++;
    }
    return val[j]=low;
}
template<class G, class F> void scc(G& g, F f) {
    int n=sz(g); val.assign(n,0); comp.assign(n,-1);
    Time = ncomps = 0;
    forn(i,n) if(comp[i]<0) dfs(i,g,f);
}

vector<bool>vis;
vector<set<ll>>dag;
vector<bitset<50001>>alc;
void reach(ll nod)
{
    vis[nod]=1;
    for(auto k:dag[nod])
    {
        alc[nod]|=alc[k];
        alc[nod][k]=1;
        if(vis[k])
            continue;
        reach(k);
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll n, m, q;
    cin >> n >> m >> q;
    vector<vector<ll>>grafo(n+1);
    dag.resize(n+1);
    vis.resize(n+1,0);
    alc.resize(n+1);
    forn(i,m)
    {
        ll a, b;
        cin >> a >> b;
        grafo[a].pb(b);
    }

    scc(grafo,[&](vi& v) { });

    forsn(i,1,n+1)
    {
        for(auto k:grafo[i])
        {
            if(comp[i]!=comp[k])
                dag[comp[i]].insert(comp[k]);
        }
    }

    forsn(i,0,n+1)
    {
        if(!vis[i])
        {
            reach(i);
        }
    }

    while(q--)
    {
        ll a, b;
        cin >> a >> b;
        a=comp[a];
        b=comp[b];
        if(a==b||alc[a][b])
            cout << "YES\n";
        else
            cout << "NO\n";
    }

    return 0;
}
