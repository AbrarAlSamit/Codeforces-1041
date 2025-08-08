#include <bits/stdc++.h>
using namespace std;

void PlayGround() {
    int n; cin>>n;
    int a[n]; 
    for(int i=0; i<n; ++i) cin>>a[i];

    bool f = 1;
    for(int i=0; i<n; ++i) if(a[i] != -1) f = 0;
    if(f) {
        cout<<"YES\n";
        return;
    }
    int x = *max_element(a, a+n);
    bool no = (x == 0);
    for(int i=0; i<n; ++i) if(a[i] != x && a[i] != -1) {
        no = 1;
    }
    if(no) cout<<"NO\n";
    else cout<<"YES\n";
}
int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int t; cin>>t;
    while(t--) PlayGround();
}