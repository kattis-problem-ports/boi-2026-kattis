// Subtasks:
// 3: AC
// 4: AC
// _: WA

#include <iostream>

using namespace std;

int main() {
    srand(42);
    int n, k;
    cin>>n>>k;
    int M = 98989898;
    while (k >= 6) {
        int x = rand() % M;
        int y = rand() % M;
        cout<<x<<" "<<y<<endl;
        cout<<(x + 1)<<" "<<y<<endl;
        cout<<(x + 2)<<" "<<y<<endl;
        k -= 3;
        n -= 3;
    }
    // n >= k >= 3, k <= 5
    if (k == 5) {
        int x = rand() % M;
        int y = rand() % M;
        cout<<(x + 0)<<" "<<(y + 0)<<endl;
        cout<<(x + 1)<<" "<<(y + 0)<<endl;
        cout<<(x + 6)<<" "<<(y + 0)<<endl;
        cout<<(x + 3)<<" "<<(y + 4)<<endl;
        n -= 4;
    }
    if (k == 4) {    
        int x = rand() % M;
        int y = rand() % M;
        cout<<(x + 0)<<" "<<(y + 0)<<endl;
        cout<<(x + 1)<<" "<<(y + 0)<<endl;
        cout<<(x + 0)<<" "<<(y + 1)<<endl;
        cout<<(x + 1)<<" "<<(y + 1)<<endl;
        n -= 4;
    }
    if (k == 3) {    
        int x = rand() % M;
        int y = rand() % M;
        cout<<(x + 0)<<" "<<(y + 0)<<endl;
        cout<<(x + 1)<<" "<<(y + 0)<<endl;
        cout<<(x + 2)<<" "<<(y + 0)<<endl;
        n -= 3;
    }
    if (k == 2) {    
        int x = rand() % M;
        int y = rand() % M;
        cout<<(x + 0)<<" "<<(y + 0)<<endl;
        cout<<(x + 1)<<" "<<(y + 0)<<endl;
        cout<<(x + 1)<<" "<<(y + 1)<<endl;
        n -= 3;
    }
    if (k == 1) {    
        int x = rand() % M;
        int y = rand() % M;
        cout<<(x + 0)<<" "<<(y + 0)<<endl;
        cout<<(x + 1)<<" "<<(y + 0)<<endl;
        n -= 2;
    }
    while (n --> 0) {
        int x = rand() % M;
        int y = rand() % M;
        cout<<x<<" "<<y<<endl;
    }
}