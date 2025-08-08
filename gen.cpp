#include <bits/stdc++.h>
using namespace std;
 
 
long long rand(long long a, long long b) {
    return a + rand() % (b - a + 1);
}
int main(int argc, char *argv[]) {
    srand(atoi(argv[1]));
    
    int t = rand(1, 1);
    cout<<t<<endl;
    while(t--) {
        int n = rand(3, 10), k = rand(1, n);
        cout<<n<<' '<<k<<endl;

        for(int i=1; i<=n;++i) {
            cout<<rand(1, 10)<<' ';
        }
        cout<<endl;
        for(int i=1; i<=n; ++i) {
            cout<<rand(0, k)<<' ';
        }   
        cout<<endl;
        for(int i=2; i<=n; ++i) {
            cout<<rand(1, i-1)<<' '<<i<<endl;
        }

    }
    return 0;
}