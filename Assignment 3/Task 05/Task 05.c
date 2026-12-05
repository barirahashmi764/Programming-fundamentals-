
#include <stdio.h>

int main() {
    int N;

    printf("Enter an odd value of N: ");
    scanf("%d", &N);

    if (N < 3 || N % 2 == 0) {
        printf("Invalid input!");
        return 1;
    }

    int rows = 3 * N - 2;
    int cols = 4 * N - 3;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {

            int star = 0;
            int center = 2 * N - 2;

            // Top point and upper diagonals
            if (i <= N - 2) {
                if (j == center - i || j == center + i) {
                    star = 1;
                }
            }

            // Horizontal arms
            else if (i == N - 1) {
                if (j < N || j >= 3 * N - 3) {
                    star = 1;
                }
            }

            // Middle diagonals
            else if (i < 2 * N - 1) {
                int d = i - N + 1;

                if (j == d || j == cols - 1 - d) {
                    star = 1;
                }
            }

            // Bottom diagonals
            else {
                int t = i - (2 * N - 1);
                int outer = N - 2 - t;

                if (j == outer || j == cols - 1 - outer) {
                    star = 1;
                }

                if (t <= N - 3) {
                    int inner = 2 * N - 3 - 2 * t;

                    if (j == inner || j == cols - 1 - inner) {
                        star = 1;
                    }
                }
            }

            if (star == 1) {
                printf("* ");
            }
            else {
                printf("  ");
            }
        }

        printf("\n");
    }

    return 0;
}

