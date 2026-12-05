
#include <stdio.h>

/*
    Pattern Description:
    This program prints a hollow pentagon using asterisks (*).

    N must be an odd integer greater than or equal to 3.

    The pentagon consists of 2*N - 1 rows.
    The top vertex is positioned at the horizontal centre.
    The upper sides expand outwards by two columns per row.
    The lower sides gradually move inwards by one column per row.
    The bottom horizontal side contains exactly N stars,
    equally spaced across the centre.

    The pattern is horizontally symmetrical.
*/

int main()
{
    int N, i, j;
    int width, center, distance;

    printf("Enter an odd value of N: ");
    scanf("%d", &N);

    if (N < 3 || N % 2 == 0){
        printf("Enter an odd number greater than or equal to 3.\n");
        return 0;
    }
    width = 4 * N - 3;
    center = width / 2;

    for (i = 0; i < 2 * N - 1; i++){
        if (i <= N - 1){
            distance = 2 * i;
        }
        else{
            distance = 3 * N - 3 - i;
        }

        for (j = 0; j < width; j++){
            if (i == 2 * N - 2){
                if (j >= center - (N - 1) &&j<= center + (N - 1) &&(j - (center - (N - 1))) % 2 == 0){
                    printf("*");
                }
                else{
                    printf(" ");
                }
            }
            else if (j == center - distance || j == center + distance){
                printf("*");
            }
            else{
                printf(" ");
            }
        }

        printf("\n");
    }

    return 0;
}

