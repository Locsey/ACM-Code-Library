#include <bits/stdc++.h>

int n; 

std :: mt19937 rnd(NULL); 
int main() {
    std :: cin >> n; 
    if(n == 1) return printf("2\n2 1"), 0; 
    std :: cout << 3 << '\n'; 
    for(int i = 1; i < n; ++i) std :: cout << i << ' ' << i - 1 << ' ' << i + 1 << '\n'; 
    std :: cout << n << ' ' << 2 * n - 2 << ' ' << 0;  
    return 0; 
}
