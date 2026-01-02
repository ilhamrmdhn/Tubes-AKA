#include "sum.h"

long long sumIterative(int n) {
    long long sum = 0;
    for (int i = 1; i <= n; i++) {
        sum += i;
    }
    return sum;
}

long long sumRecursive(int n) {
    if (n <= 0){
        return 0;
    }
    return n + sumRecursive(n - 1);
}
