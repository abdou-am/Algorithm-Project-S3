/* Exercise 2 - Task 4: execution time (uses the whole exercise) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 50
#define REP 20000

char maze[MAX][MAX];
int visited[MAX][MAX];
int path[MAX][MAX];
int rows, cols;
int sr, sc, er, ec;
int di[4] = {0, 1, 0, -1};
int dj[4] = {1, 0, -1, 0};
int disp = 0;   /* 1 = show the maze at each step */
clock_t t0;

/* stops the program after 10 minutes */
void chk() {
    if ((double)(clock() - t0) / CLOCKS_PER_SEC > 600) {
        printf("Execution time exceeded 10 minutes. Terminating process.\n");
        exit(0);
    }
}
void show() {
    int i, j;
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            if (maze[i][j] == '1')
                printf("# ");
            else if (maze[i][j] == 'S' || maze[i][j] == 'E')
                printf("%c ", maze[i][j]);
            else if (path[i][j] == 1)
                printf("* ");
            else
                printf(". ");
        }
        printf("\n");
    }
    printf("\n");
}

void findSE() {
    int i, j;
    for (i = 0; i < rows; i++)
        for (j = 0; j < cols; j++) {
            if (maze[i][j] == 'S') {
                sr = i;
                sc = j;
            }
            if (maze[i][j] == 'E') {
                er = i;
                ec = j;
            }
        }
}

void example() {
    char e[4][5] = {"S010", "1010", "0000", "111E"};
    int i, j;
    rows = 4;
    cols = 4;
    for (i = 0; i < rows; i++)
        for (j = 0; j < cols; j++)
            maze[i][j] = e[i][j];
    findSE();
}

void readMaze() {
    int i, j;
    printf("Rows and columns: ");
    scanf("%d %d", &rows, &cols);
    printf("Enter the maze (S, E, 0, 1):\n");
    for (i = 0; i < rows; i++)
        for (j = 0; j < cols; j++)
            scanf(" %c", &maze[i][j]);
    findSE();
}

int isOk(int i, int j) {
    if (i < 0 || i >= rows || j < 0 || j >= cols)
        return 0;
    if (maze[i][j] == '1' || visited[i][j] == 1)
        return 0;
    return 1;
}

int solveR(int i, int j) {
    int d;
    chk();
    visited[i][j] = 1;
    path[i][j] = 1;
    if (disp == 1)
        show();
    if (i == er && j == ec)
        return 1;
    for (d = 0; d < 4; d++) {
        if (isOk(i + di[d], j + dj[d]) == 1) {
            if (solveR(i + di[d], j + dj[d]) == 1)
                return 1;
        }
    }
    path[i][j] = 0;
    if (disp == 1)
        show();
    return 0;
}

int solveI() {
    int stackI[MAX * MAX], stackJ[MAX * MAX], stackD[MAX * MAX];
    int sp, i, j, d, ni, nj;
    stackI[0] = sr;
    stackJ[0] = sc;
    stackD[0] = 0;
    sp = 1;
    visited[sr][sc] = 1;
    path[sr][sc] = 1;
    if (disp == 1)
        show();
    while (sp > 0) {
        chk();
        i = stackI[sp - 1];
        j = stackJ[sp - 1];
        if (i == er && j == ec)
            return 1;
        if (stackD[sp - 1] < 4) {
            d = stackD[sp - 1];
            stackD[sp - 1]++;
            ni = i + di[d];
            nj = j + dj[d];
            if (isOk(ni, nj) == 1) {
                visited[ni][nj] = 1;
                path[ni][nj] = 1;
                stackI[sp] = ni;
                stackJ[sp] = nj;
                stackD[sp] = 0;
                sp++;
                if (disp == 1)
                    show();
            }
        } else {
            path[i][j] = 0;
            sp--;
            if (disp == 1)
                show();
        }
    }
    return 0;
}

void reset() {
    memset(visited, 0, sizeof(visited));
    memset(path, 0, sizeof(path));
}

/* maze n x n with a winding corridor, S top left, E bottom right */
void gen(int n) {
    int i, j, hole;
    rows = n;
    cols = n;
    for (i = 0; i < n; i++) {
        if ((i / 2) % 2 == 0)
            hole = n - 1;
        else
            hole = 0;
        for (j = 0; j < n; j++) {
            if (i % 2 == 0 || i == n - 1)
                maze[i][j] = '0';
            else if (j == hole)
                maze[i][j] = '0';
            else
                maze[i][j] = '1';
        }
    }
    maze[0][0] = 'S';
    maze[n - 1][n - 1] = 'E';
    findSE();
}

/* small example to see the two versions working */
void demo() {
    int ch;
    printf("1. recursive  2. iterative: ");
    scanf("%d", &ch);
    example();
    reset();
    disp = 1;
    if (ch == 1)
        solveR(sr, sc);
    else
        solveI();
    disp = 0;
    printf("Final path:\n");
    show();
}

/* Task 4: execution time for n = 3 ... 11 */
void test() {
    int n, k;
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

int main() {
    int choice;
    t0 = clock();
    do {
        printf("\n1. Small example (step by step)\n2. Execution time test\n0. Quit\nChoice: ");
        scanf("%d", &choice);
        if (choice == 1)
            demo();
        else if (choice == 2)
            test();
    } while (choice != 0);
    return 0;
}
