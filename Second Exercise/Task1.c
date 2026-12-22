#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
//function to fill the pacman maze (both for recursive and iterative solutions)
void full_pacman(int n, int m, char ***path) {//i putted ** vs redha *** idk why but it works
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
    if (i < 0 || i >= n || j < 0 || j >= m ||
        path[i][j] == '1' || path[i][j] == '*') {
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
    full_pacman(n, m, &path);
    if (find_path(n, m, path, 0, 0)) {
        printf("\nPacman found a path!\n");
    }
    else {
        printf("\nPacman got stuck!\n");
    }
    print_path(n, m, path);
    for (int i = 0; i < n; i++) {
        free(path[i]);
    }
    free(path);
    return 0;
}