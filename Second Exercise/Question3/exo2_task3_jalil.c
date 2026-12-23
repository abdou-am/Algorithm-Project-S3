/* Exercise 2 - Task 3: display module (step by step, on/off) */
#include <stdio.h>

#define MAX 50

char maze[MAX][MAX];
int visited[MAX][MAX];
int path[MAX][MAX];
int rows, cols;
int sr, sc, er, ec;
int di[4] = {0, 1, 0, -1};
int dj[4] = {1, 0, -1, 0};
int disp = 0;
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

int main() {
    int choice;
    printf("1. Example maze\n2. Enter my own maze\nChoice: ");
    scanf("%d", &choice);
    if (choice == 1)
        example();
    else
        readMaze();
    printf("Display the search step by step? (1 = yes, 0 = no): ");
    scanf("%d", &disp);
    if (solveR(sr, sc) == 1) {
        printf("A path exists:\n");
        show();
    } else {
        printf("No path.\n");
    }
    return 0;
}
