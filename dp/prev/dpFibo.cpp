#include <iostream>
#include <unordered_map>
#include <vector>
using namespace std;

// CRITICAL FIX: Change map value type to long long
// An 'int' overflows after F_46. long long handles up to F_92.
unordered_map<int, long long> memo;

// CRITICAL FIX: Change return type to long long
long long fibo(int n){
    if(n<=1) return n;

    if(memo.count(n)) return memo[n];

    // Ensure the addition uses long long
    memo[n] = fibo(n-1) + fibo(n-2);

    return memo[n];
}

int main(){
    int n = 55;
    
    // The result variable should also be long long
    long long result = fibo(n);

    // After calculating F_55, all subproblems (F_0 to F_54) are correctly cached.
    cout << "Fibonacci sequence (F_0 to F_10) cached during F_" << n << " calculation:\n";

    // Expected correct output: 0 1 1 2 3 5 8 13 21 34 55
    for(int i=0; i<=10; i++){
        cout<<memo[i]<<" ";
    }
    
    cout << "\n\nF_" << n << " (The 55th Fibonacci Number) is: " << result << "\n";

    return 0;
}