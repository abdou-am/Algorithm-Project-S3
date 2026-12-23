/* Exercise 2 - Task 2: iterative implementation (no recursion) */
#include <stdio.h>

#define MAX 50

char maze[MAX][MAX];
int visited[MAX][MAX];
int path[MAX][MAX];
int rows, cols;
int sr, sc, er, ec;
int di[4] = {0, 1, 0, -1};
int dj[4] = {1, 0, -1, 0};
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

int solveI() {
    int stackI[MAX * MAX], stackJ[MAX * MAX], stackD[MAX * MAX];
    int sp, i, j, d, ni, nj;
    stackI[0] = sr;
    stackJ[0] = sc;
    stackD[0] = 0;
    sp = 1;
    visited[sr][sc] = 1;
    path[sr][sc] = 1;
    while (sp > 0) {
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
                        }
        } else {
            path[i][j] = 0;
            sp--;
                }
    }
    return 0;
}

int main() {
    int choice;
    printf("1. Example maze\n2. Enter my own maze\nChoice: ");
    scanf("%d", &choice);
    if (choice == 1)
        example();
    else
        readMaze();
    if (solveI() == 1) {
        printf("A path exists:\n");
        show();
    } else {
        printf("No path.\n");
    }
    return 0;
}
