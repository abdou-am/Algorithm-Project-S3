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
void print_path(int n, int m, char **path) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            printf("%c ", path[i][j]);
        }
        printf("\n");
    }
}