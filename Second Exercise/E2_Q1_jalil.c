#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 50

char m[MAX][MAX];
int vis[MAX][MAX], pa[MAX][MAX];
int r, c, sr, sc, er, ec;
int di[4] = {0, 1, 0, -1};
int dj[4] = {1, 0, -1, 0};
int disp = 0;
int sti[MAX * MAX], stj[MAX * MAX], std[MAX * MAX];
clock_t t0;

void chk() {
    if ((double)(clock() - t0) / CLOCKS_PER_SEC > 600) {
        printf("Execution time exceeded 10 minutes. Terminating process.\n");
        exit(0);
    }
}

void show() {
    int i, j;
    for (i = 0; i < r; i++) {
        for (j = 0; j < c; j++) {
            if (m[i][j] == '1')
                printf("#");
            else if (m[i][j] == 'S' || m[i][j] == 'E')
                printf("%c", m[i][j]);
            else if (pa[i][j])
                printf("*");
            else
                printf(".");
            printf(" ");
        }
        printf("\n");
    }
    printf("\n");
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
    if (disp)
        show();
    if (i == er && j == ec)
        return 1;
    for (d = 0; d < 4; d++) {
        if (ok(i + di[d], j + dj[d]) && solveR(i + di[d], j + dj[d]))
            return 1;
    }
    pa[i][j] = 0;
    if (disp)
        show();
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
    if (disp)
        show();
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
                if (disp)
                    show();
            }
        } else {
            pa[i][j] = 0;
            sp--;
            if (disp)
                show();
        }
    }
    return 0;
}

void findSE() {
    int i, j;
    for (i = 0; i < r; i++)
        for (j = 0; j < c; j++) {
            if (m[i][j] == 'S') {
                sr = i;
                sc = j;
            }
            if (m[i][j] == 'E') {
                er = i;
                ec = j;
            }
        }
}

void example() {
    char *e[4] = {"S010", "1010", "0000", "111E"};
    int i, j;
    r = 4;
    c = 4;
    for (i = 0; i < r; i++)
        for (j = 0; j < c; j++)
            m[i][j] = e[i][j];
    findSE();
}

void readMaze() {
    int i, j;
    printf("rows cols: ");
    scanf("%d %d", &r, &c);
    printf("enter the maze (S, E, 0, 1):\n");
    for (i = 0; i < r; i++)
        for (j = 0; j < c; j++)
            scanf(" %c", &m[i][j]);
    findSE();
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

void bench() {
    int n, k, REP = 20000;
    double tr, ti;
    clock_t s;
    disp = 0;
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
}

int main(int argc, char *argv[]) {
    int i, ch, ch2, f, bn = 0;
    clock_t s;
    double t;
    t0 = clock();
    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--display") == 0)
            disp = 1;
        if (strcmp(argv[i], "--bench") == 0)
            bn = 1;
    }
    if (bn) {
        bench();
        return 0;
    }
    printf("1. example maze\n2. enter my own maze\nchoice: ");
    scanf("%d", &ch);
    if (ch == 1)
        example();
    else
        readMaze();
    printf("1. recursive\n2. iterative\nchoice: ");
    scanf("%d", &ch2);
    reset();
    s = clock();
    if (ch2 == 1)
        f = solveR(sr, sc);
    else
        f = solveI();
    t = (double)(clock() - s) / CLOCKS_PER_SEC;
    if (f) {
        printf("Path exists:\n");
        show();
    } else
        printf("No path.\n");
    printf("Execution time: %f seconds\n", t);
    return 0;
}
