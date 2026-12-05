#include <stdio.h>
#include <stdlib.h>
//function to allocate memory and free memory if ptr is null
int **allocateGrid(int n) {
    int **grid = (int **)malloc(n * sizeof(int *));
    if (grid == NULL) {
        return NULL;
    }
    for (int i = 0; i < n; i++) {
        grid[i] = (int *)malloc(n * sizeof(int));
        if (grid[i] == NULL) {
            for (int j = 0; j < i; j++) {
                free(grid[j]);
            }
            free(grid);
            return NULL;
        }
    }
    return grid;
}
void freeGrid(int **grid, int n) {
    if (grid == NULL) {
        return;
    }

    for (int i = 0; i < n; i++) {
        free(grid[i]);
    }

    free(grid);
}

int main(int argc, char *argv[]) { 

    if (argc != 2) {
        printf("Error! Please provide a filename.\n");
        return 1;
    }
    FILE *fp = fopen(argv[1], "r"); 
    // cheking file opens 
    if (fp == NULL) {
        printf("Error! Unable to open file.\n");
        return 1;
    }
    int N, G;
    //validating the N and genrations provided inside our file 
    if (fscanf(fp, "%d", &N) != 1 || fscanf(fp, "%d", &G) != 1 || N <= 0 || G < 0) {
        printf("Invalid input.\n");
        fclose(fp);
        return 1;
    }
    //using function allocateGrid to allocate memory 
    int **curr_grid = allocateGrid(N);
    int **next_grid = allocateGrid(N);
    
    if (curr_grid == NULL || next_grid == NULL){
        printf("Memory allocation failed.\n");
        freeGrid(curr_grid, N);
        freeGrid(next_grid, N);
        fclose(fp);
        return 1;
    }
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
        	//checks if the end of file has not reached and input is valid 1 or 0 
           if (fscanf(fp, "%d", &curr_grid[i][j]) != 1 ||(curr_grid[i][j] != 0 && curr_grid[i][j] != 1)) {
                  printf("Invalid grid data.\n");
                  freeGrid(curr_grid, N);
                  freeGrid(next_grid, N);
                  fclose(fp);
                  return 1;
                }
            }
        }
    fclose(fp);
    
    for(int gen = 0; gen < G; gen++) {
        for(int i = 0; i < N; i++) {
            for(int j = 0; j < N; j++) {
                int neighbors = 0;
                  for(int r = i - 1; r <= i + 1; r++){
                    for(int c = j - 1; c <= j + 1; c++){
                        if (r >= 0 && r < N && c >= 0 && c < N && !(r == i && c == j)){
                            if (curr_grid[r][c] == 1) {
                                neighbors++;
                            }
                        }
                    }
                }
                if (curr_grid[i][j] == 1) {
                    if (neighbors == 2 || neighbors == 3) {
                        next_grid[i][j] = 1;
                    }
                    else {
                        next_grid[i][j] = 0;
                    }
                }
                else {
                    if (neighbors == 3) {
                        next_grid[i][j] = 1;
                    }

                    else {
                        next_grid[i][j] = 0;
                    }
                }
            }
         }
        int **temp = curr_grid;
        curr_grid = next_grid;
        next_grid = temp;
    }
    printf("Final grid after %d generations:\n", G);

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", curr_grid[i][j]);
        }

        printf("\n");
    }
    freeGrid(curr_grid, N);
    freeGrid(next_grid, N);
    return 0;
}

