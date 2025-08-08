#include <bits/stdc++.h>
using namespace std;


const int nax = 2e5 + 5;
const int lg = 20;

int n, k; 
int w[nax], c[nax];
vector<int>g[nax];
int par[nax];
int up[nax][lg];
int st[nax], en[nax], tt;
int lvl[nax];
int v1[nax], v2[nax];

void dfs1(int v, int p) {
    par[v] = p;
    st[v] = tt++;
    for(int u : g[v]) if(u - p) {
        lvl[u] = 1+lvl[v];
        dfs1(u, v);
    }
    en[v] = tt-1;
}
int getlca(int u, int v) {
    if(lvl[u] > lvl[v]) swap(u, v);
    for(int j=lg-1; j>=0; --j) {
        int x = up[v][j];
        if(st[x] > st[u] || en[x] < en[u]) v = x;
    }
    if(st[v] > st[u] || en[v] < en[u]) v = up[v][0];
    return v;
}

vector<int>lst[nax];
int sub[nax];
void reset() {
    for(int i=1; i<=n; ++i) {
        g[i].clear(), lst[i].clear();
        v1[i] = v2[i] = -1;
    }
    tt = 0;
}
int finaldfs1(int v) {
    int mxc = 0;
    for(int u : g[v]) if(u - par[v]) mxc = max(mxc, finaldfs1(u));
    if(c[v] == 0) c[v] = mxc;
    return c[v];
}
void finaldfs2(int v, int lc = 0) {
    if(c[v]) lc = c[v];
    else c[v] = lc;
    for(int u : g[v]) if(u - par[v]) finaldfs2(u, lc);
}
void PlayGround() {
    cin>>n>>k;
    for(int i=1; i<=n; ++i) cin>>w[i];
    for(int i=1; i<=n; ++i) cin>>c[i];

    reset();

    for(int i=1; i<n; ++i) {
        int u, v; cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    bool allzero = 1;
    for(int i=1; i<=n; ++i) allzero &= c[i] == 0;
    if(allzero) {
        cout<<0<<'\n';
        for(int i=1; i<=n; ++i) {
            cout<<1<<' ';
        }
        cout<<"\n";
        return;
    }

    dfs1(1, 1);

    for(int i=1; i<=n; ++i) up[i][0] = par[i];
    for(int j=1; j<lg; ++j) for(int i=1; i<=n; ++i) up[i][j] = up[up[i][j-1]][j-1];

    for(int i=1; i<=n; ++i) if(c[i]) lst[c[i]].push_back(i);

    for(int i=1; i<=k; ++i) {
        sort(lst[i].begin(), lst[i].end(), [&] (int x, int y) {
            return st[x] < st[y];
        });
    }
    for(int i=1; i<=k; ++i) if(!lst[i].empty()) {
        for(int j=0; j+1<lst[i].size(); ++j) {
            int u = lst[i][j], v = lst[i][j+1];
            int lca = getlca(u, v);
            if(lca == u || lca == v) continue;
            if(v2[lca] == -1 && v1[lca] != i) v2[lca] = i, swap(v1[lca], v2[lca]);

        }
    }

    for(int i=1; i<=n; ++i) if(c[i] == 0) {
        if(v1[i] != -1) c[i] = v1[i];
    }

    finaldfs1(1);
    finaldfs2(1);

    long long sum = 0;
    for(int i=1; i<=n; ++i) {
        if(v1[i] == -1) v1[i] = c[i];
        if(v2[i] == -1) v2[i] = v1[i];

        if(c[i] != v1[i] || c[i] != v2[i]) sum += w[i];
    }
    cout<<sum<<'\n';
    for(int i=1; i<=n; ++i) {
        cout<<c[i]<<' ';
    }
    cout<<'\n';
}
int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int t; cin>>t;
    while(t--) PlayGround();
}