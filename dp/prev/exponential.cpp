#include <iostream>
#include <time.h>
using namespace std;

int fibonacci(int n) {
    if (n == 0) return 0;     
    if (n == 1) return 1;     
    return fibonacci(n - 1) + fibonacci(n - 2); 
}

int main() {
    int t;
    cin>>t;
    while(t--){
        int n;
        cin >> n;

        clock_t start = clock();
            
            for (int i = 0; i < n; i++) {
                cout << fibonacci(i) << " ";
            }

            clock_t end = clock();
            double elapsedTime = (double)(end-start)/CLOCKS_PER_SEC;
            cout<< elapsedTime<<endl;
    }
    return 0;
}
