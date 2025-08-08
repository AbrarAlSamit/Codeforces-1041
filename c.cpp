#include <bits/stdc++.h>
using namespace std;

void PlayGround() {
    int n, k; cin>>n>>k;
    vector<pair<int,int>>a(n);
    for(int i=0; i<n; ++i) cin>>a[i].first;
    for(int i=0; i<n; ++i) cin>>a[i].second;

    long long base = 0;
    for(int i=0; i<n; ++i) {
        if(a[i].first > a[i].second) swap(a[i].first, a[i].second);
        base += a[i].second - a[i].first;
    }
    sort(a.begin(), a.end());
    for(int i=0; i<n-1; ++i) {
        auto p1 = a[i], p2 = a[i+1];
        if(p1 > p2) swap(p1, p2);
        if(p2.first >= p1.first && p2.first <= p1.second) {
            cout<<base<<'\n';
            return;
        }
    }
    long long best = 1e10;
    for(int i=1; i<n; ++i) {
        auto p1 = a[i-1], p2 = a[i];
        if(p1 > p2) swap(p1, p2);
        long long cur = -(p1.second-p1.first + p2.second-p2.first) +(p2.second-p1.first + p2.first-p1.second);
        best = min(best, cur);
    }
    long long ans = base + best;
    cout<<ans<<"\n";
}
int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int t; cin>>t;
    while(t--) PlayGround();
}