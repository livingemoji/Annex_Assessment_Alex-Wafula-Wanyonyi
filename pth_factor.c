#include <stdio.h>
#include <stdlib.h>
#include <math.h>

long pthFactor(long n, long p) {
       long sqrtN = (long)sqrt((double)n);
    long *small = (long *)malloc(sizeof(long) * (sqrtN + 2));
    if (!small) return 0;

    long count = 0;
    for (long i = 1; i <= sqrtN; i++) {
        if (n % i == 0) {
            small[count++] = i;
        }
    }

    long total = 0;
    for (long i = 0; i < count; i++) {
        total++;                         
        if (small[i] != n / small[i])
            total++;                      
    }

    if (p > total) {
        free(small);
        return 0;
    }

    long result = 0;

    if (p <= count) {
        result = small[p - 1];
    } else {

        long largeIndex = p - count - 1;
        long largeStart = count - 1;
        if (small[count - 1] == n / small[count - 1]) {

            largeStart = count - 2;

        }

        long idx = largeStart - largeIndex;
        result = n / small[idx];
    }

    free(small);
    return result;
}

int main() {
    long n, p;
    printf("Enter n and p: ");
    scanf("%ld %ld", &n, &p);
    printf("%ld\n", pthFactor(n, p));
    return 0;
}
