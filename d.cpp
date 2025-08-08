#include <bits/stdc++.h>
using namespace std;

const int nax = 2e5 + 10;
const int mod = 1e9 + 7;

vector<int>g[nax];
int n, m;
bool vis[nax];
int deg[nax], root;
int fact[nax];

void dfs(int v) {
    vis[v] = 1;
    for(int u : g[v]) if(!vis[u]) {
        dfs(u);
    }
}
long long solve(int v, int p) {
    long long ret = ((v == root) && deg[v] != n-1) ? 2 : 1;
    int leaf = 0;
    for(int u : g[v]) if(u - p) {
        if(deg[u] == 1) ++leaf;
        else {
            ret *= solve(u, v);
            ret %= mod;
        }
    }
    ret *= fact[leaf];
    ret %= mod;
    return ret;
}
void PlayGround() {
    cin>>n>>m;
    for(int i=1; i<=n; ++i) {
        g[i].clear();
        vis[i] = 0;
    }
    for(int i=0; i<m; ++i) {
        int u, v; cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    if(n == 2) {
        cout<<2<<'\n';
        return;
    }

    dfs(1);
    if(m != n-1 || accumulate(vis, vis+n+1, 0) != n) {
        cout<<0<<'\n';
        return;
    }

    for(int i=1; i<=n; ++i) {
        deg[i] = g[i].size();
        if(deg[i] > 1) root = i;
    }

    for(int i=1; i<=n; ++i) {
        int cnt = 0;
        for(int u : g[i]) {
            cnt += deg[u] > 1;
        }
        if(cnt > 2) {
            cout<<0<<"\n";
            return;
        }
    }

    long long ans = solve(root, -1) * 2;
    ans %= mod;
    cout<<ans<<'\n';
}
int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);

    fact[0] = 1;
    for(int i=1; i<nax; ++i) {
        fact[i] = (fact[i-1] * 1LL * i) % mod;
    }
    int t; cin>>t;
    while(t--) PlayGround();
}