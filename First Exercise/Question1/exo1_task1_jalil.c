/* Exercise 1 - Task 1: recursive implementation */
#include <stdio.h>

#define MAXD 20

int rod[3][MAXD];
int top[3];
char names[3] = {'A', 'B', 'C'};
int N;
int disp = 0;
int moves = 0;

void state() {
    int i, j;
    for (i = 0; i < 3; i++) {
        printf("%c: ", names[i]);
        for (j = 0; j < top[i]; j++)
            printf("%d ", rod[i][j]);
        printf("\n");
    }
    printf("\n");
}

void init(int n) {
    int i;
    N = n;
    top[0] = n;
    top[1] = 0;
    top[2] = 0;
    for (i = 0; i < n; i++)
        rod[0][i] = n - i;
    moves = 0;
}

void move(int a, int b) {
    int d;
    top[a]--;
    d = rod[a][top[a]];
    rod[b][top[b]] = d;
    top[b]++;
    moves++;
    printf("Move disk %d from %c -> %c\n", d, names[a], names[b]);
    if (disp == 1)
        state();
}

void hanoiR(int n, int a, int b, int c) {
    if (n == 0)
        return;
    hanoiR(n - 1, a, c, b);
    move(a, b);
    hanoiR(n - 1, c, b, a);
}

int main() {
    int n;
    printf("Number of disks (1-%d): ", MAXD);
    scanf("%d", &n);
    if (n < 1 || n > MAXD) {
        printf("Wrong number\n");
        return 0;
    }
    printf("Show the state of the rods after each move? (1 = yes, 0 = no): ");
    scanf("%d", &disp);
    init(n);
    if (disp == 1)
        state();
    hanoiR(n, 0, 2, 1);
    printf("Total moves: %d\n", moves);
    return 0;
}
