#include<bits/stdc++.h>
using namespace std;

vector<int> get_divisors(int n) { // O(sqrt(n))
    vector<int> divs;
    for (int i = 1; 1LL * i * i <= n; i++) {
        if (n % i == 0) {
            divs.push_back(i);
            if (i != n / i) {
                divs.push_back(n / i);  
            }
        }
    }
    sort(divs.begin(), divs.end());
    return divs;
}

int divisors_count(int n) {
    int total = 1;
    for (int i = 2; (int)i * i <= n; i++) {
        if (n % i == 0) {
            int e = 0;
            do {
                e++;
                n /= i;
            } while (n % i == 0);
            total *= e + 1;
        }
    }
    if (n > 1) {
        total *= 2;
    }
    return total;
}

int divisors_sum(int n) {
    int total = 1;
    for (int i = 2;i * i <= n; i++) {
        if (n % i == 0) {
            int e = 0;
            do {
                e++;
                n /= i;
            } while (n % i == 0);

            int sum = 0, pow = 1;
            do {
                sum += pow;
                pow *= i;
            } while (e-- > 0);
            total *= sum;
        }
    }
    if (n > 1) {
        total *= (1 + n);
    }
    return total;
}