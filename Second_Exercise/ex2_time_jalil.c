#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 50
#define REP 20000

char m[MAX][MAX];
int vis[MAX][MAX], pa[MAX][MAX];
int r, c, sr, sc, er, ec;
int di[4] = {0, 1, 0, -1};
int dj[4] = {1, 0, -1, 0};
int sti[MAX * MAX], stj[MAX * MAX], std[MAX * MAX];
clock_t t0;

void chk() {
    if ((double)(clock() - t0) / CLOCKS_PER_SEC > 600) {
        printf("Execution time exceeded 10 minutes.\n");
        exit(0);
    }
}

void reset() {
    memset(vis, 0, sizeof(vis));
    memset(pa, 0, sizeof(pa));
}

int ok(int i, int j) {
    return i >= 0 && i < r && j >= 0 && j < c && m[i][j] != '1' && !vis[i][j];
}

int solveR(int i, int j) {
    int d;
    chk();
    vis[i][j] = 1;
    pa[i][j] = 1;
    if (i == er && j == ec)
        return 1;
    for (d = 0; d < 4; d++) {
        if (ok(i + di[d], j + dj[d]) && solveR(i + di[d], j + dj[d]))
            return 1;
    }
    pa[i][j] = 0;
    return 0;
}

int solveI() {
    int sp, i, j, d, ni, nj;
    sti[0] = sr;
    stj[0] = sc;
    std[0] = 0;
    sp = 1;
    vis[sr][sc] = 1;
    pa[sr][sc] = 1;
    while (sp > 0) {
        chk();
        i = sti[sp - 1];
        j = stj[sp - 1];
        if (i == er && j == ec)
            return 1;
        if (std[sp - 1] < 4) {
            d = std[sp - 1]++;
            ni = i + di[d];
            nj = j + dj[d];
            if (ok(ni, nj)) {
                vis[ni][nj] = 1;
                pa[ni][nj] = 1;
                sti[sp] = ni;
                stj[sp] = nj;
                std[sp] = 0;
                sp++;
            }
        } else {
            pa[i][j] = 0;
            sp--;
        }
    }
    return 0;
}

void gen(int n) {
    int i, j;
    r = n;
    c = n;
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++) {
            if (i % 2 == 0 || i == n - 1)
                m[i][j] = '0';
            else if (j == ((i / 2) % 2 == 0 ? n - 1 : 0))
                m[i][j] = '0';
            else
                m[i][j] = '1';
        }
    m[0][0] = 'S';
    m[n - 1][n - 1] = 'E';
    sr = 0;
    sc = 0;
    er = n - 1;
    ec = n - 1;
}

int main() {
    int n, k;
    double tr, ti;
    clock_t s;
    t0 = clock();
    printf("n\tsize\trecursive(s)\titerative(s)\n");
    for (n = 3; n <= 11; n++) {
        gen(n);
        s = clock();
        for (k = 0; k < REP; k++) {
            reset();
            solveR(sr, sc);
        }
        tr = (double)(clock() - s) / CLOCKS_PER_SEC;
        s = clock();
        for (k = 0; k < REP; k++) {
            reset();
            solveI();
        }
        ti = (double)(clock() - s) / CLOCKS_PER_SEC;
        printf("%d\t%dx%d\t%f\t%f\n", n, n, n, tr, ti);
    }
    printf("(each time is for %d runs)\n", REP);
    return 0;
}
