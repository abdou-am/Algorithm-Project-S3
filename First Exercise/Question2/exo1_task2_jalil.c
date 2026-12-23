/* Exercise 1 - Task 2: iterative implementation (no recursion) */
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

void hanoiI(int n, int a, int b, int c) {
    int sn[100], sa[100], sb[100], sc[100], smv[100];
    int sp, cn, ca, cb, cc, cm;
    sn[0] = n;
    sa[0] = a;
    sb[0] = b;
    sc[0] = c;
    smv[0] = 0;
    sp = 1;
    while (sp > 0) {
        sp--;
        cn = sn[sp];
        ca = sa[sp];
        cb = sb[sp];
        cc = sc[sp];
        cm = smv[sp];
        if (cm == 1) {
            move(ca, cb);
        } else if (cn > 0) {
            /* pushed in reverse order */
            sn[sp] = cn - 1; sa[sp] = cc; sb[sp] = cb; sc[sp] = ca; smv[sp] = 0;
            sp++;
            sn[sp] = 0; sa[sp] = ca; sb[sp] = cb; sc[sp] = 0; smv[sp] = 1;
            sp++;
            sn[sp] = cn - 1; sa[sp] = ca; sb[sp] = cc; sc[sp] = cb; smv[sp] = 0;
            sp++;
        }
    }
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
    hanoiI(n, 0, 2, 1);
    printf("Total moves: %d\n", moves);
    return 0;
}
