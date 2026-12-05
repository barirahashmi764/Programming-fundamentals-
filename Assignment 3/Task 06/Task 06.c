#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    int n, found = 0;
    unsigned long long t, a, b, sum, count;
    unsigned long long a1 = 0, b1 = 0;

    /* Validate command-line input: exactly one argument, N >= 1 */
    if (argc != 2) {
        printf("Usage: %s N\n", argv[0]);
        return 1;
    }
    n = atoi(argv[1]);
    if (n < 1) {
        printf("Error: N must be an integer >= 1\n");
        return 1;
    }

    /* Check candidates in increasing order until N taxicab numbers are found */
    for (t = 2; found < n; t++) {

        /* b starts at the largest value with b^3 <= t */
        b = 1;
        while ((b + 1) * (b + 1) * (b + 1) <= t)
            b++;

        a = 1;
        count = 0;

        /* a goes up, b goes down, looking for a^3 + b^3 == t */
        while (a <= b) {
            sum = a * a * a + b * b * b;

            if (sum == t) {
                count++;
                if (count == 1) {
                    a1 = a;                 /* remember the first pair */
                    b1 = b;
                } else if (count == 2) {
                    found++;
                    printf("%d. %llu = %llu^3 + %llu^3 = %llu^3 + %llu^3",
                           found, t, a1, b1, a, b);
                } else {
                    /* more than two ways: print the extra pairs too */
                    printf(" = %llu^3 + %llu^3", a, b);
                }
                a++;
                b--;
            } else if (sum < t) {
                a++;
            } else {
                b--;
            }
        }

        if (count >= 2)
            printf("\n");
    }

    return 0;
}
