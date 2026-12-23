#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// task 1 recersive function to solve the maze
void fullMaze(int n, int m, char ***path) {
    *path = malloc(n * sizeof(char *));
    for (int i = 0; i < n; i++) {
        (*path)[i] = malloc(m * sizeof(char));
        printf("Enter the values for row %d:\n", i);
        for (int j = 0; j < m; j++) {
            scanf(" %c", &(*path)[i][j]);
        }
    }
}
//task 1 recursive solution
bool find_path(int n, int m, char **path, int i, int j) {
    if (i < 0 || i >= n || j < 0 || j >= m ||path[i][j] == '1' || path[i][j] == '*') {
        return false;
    }
    if (path[i][j] == 'E') {
        return true;
    }
    char old = path[i][j];// Store the original value before marking it
    path[i][j] = '*';
    if (find_path(n, m, path, i + 1, j)) {
        path[i][j] = 'v';
        return true;
    }
    if (find_path(n, m, path, i - 1, j)) {
        path[i][j] = '^';
        return true;
    }
    if (find_path(n, m, path, i, j + 1)) {
        path[i][j] = '>';
        return true;
    }
    if (find_path(n, m, path, i, j - 1)) {
        path[i][j] = '<';
        return true;
    }
    path[i][j] = old;
    return false;
}
//task 3 function to print the path
void print_path(int n, int m, char **path) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            printf("%c ", path[i][j]);
        }
        printf("\n");
    }
}
int main() {
    int n, m;
    printf("Enter the number of rows: ");
    scanf("%d", &n);
    printf("Enter the number of columns: ");
    scanf("%d", &m);
    char **path;
    fullMaze(n, m, &path);
    if (find_path(n, m, path, 0, 0)) {
        printf("\n>> ESCAPE SUCCESSFUL! A WAY OUT HAS BEEN FOUND! <<\n");
    }
    else {
        printf("\n>> GAME OVER! NO ESCAPE ROUTE DISCOVERED! <<\n");
    }
    print_path(n, m, path);
    for (int i = 0; i < n; i++) {
        free(path[i]);
    }
    free(path);
    return 0;
}