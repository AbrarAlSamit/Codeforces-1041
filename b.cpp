#include <bits/stdc++.h>
using namespace std;

void PlayGround() {
    int n, x; cin>>n>>x;
    string s; cin>>s;

    string t1 = s;
    if(x > 1) t1[x-2] = '#';
    int r = x;
    while(r < n && t1[r] != '#') ++r;
    int ans1 = x - 1;
    if(r < n) ans1 = min(ans1, n - r);
    else ans1 = 0;

    string t2 = s;
    if(x < n-1) t2[x] = '#';
    int l = x-2;
    while(l >= 0 && t2[l] != '#') --l;
    int ans2 = n - x;
    if(l >= 0) ans2 = min(ans2, l+1);
    else ans2 = 0;

    cout<<max(ans1, ans2)+1<<'\n';
}
int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int t; cin>>t;
    while(t--) PlayGround();
}