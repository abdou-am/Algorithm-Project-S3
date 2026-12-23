/* Exercise 1 - Task 4: execution time (uses the whole exercise) */
#include <stdio.h>
#include <time.h>
#include <stdlib.h>

#define MAXD 20
#define REP 2000

int rod[3][MAXD];
int top[3];
char names[3] = {'A', 'B', 'C'};
int N;
int disp = 0;   /* 1 = draw the rods after each move */
int verb = 1;   /* 1 = print the moves */
int moves = 0;
clock_t t0;

/* stops the program after 10 minutes */
void chk() {
    if ((double)(clock() - t0) / CLOCKS_PER_SEC > 600) {
        printf("Execution time exceeded 10 minutes. Terminating process.\n");
        exit(0);
    }
}

void show() {
    int i, j, k, s;
    for (i = N - 1; i >= 0; i--) {
        for (j = 0; j < 3; j++) {
            s = 0;
            if (i < top[j])
                s = rod[j][i];
            for (k = 0; k < N - s; k++)
                printf(" ");
            for (k = 0; k < s; k++)
                printf("=");
            printf("|");
            for (k = 0; k < s; k++)
                printf("=");
            for (k = 0; k < N - s; k++)
                printf(" ");
            printf("  ");
        }
        printf("\n");
    }
    for (j = 0; j < 3; j++) {
        for (k = 0; k < N; k++)
            printf("-");
        printf("%c", names[j]);
        for (k = 0; k < N; k++)
            printf("-");
        printf("  ");
    }
    printf("\n\n");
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
    if (verb == 1)
        printf("Move disk %d from %c -> %c\n", d, names[a], names[b]);
    if (disp == 1)
        show();
    chk();
}

/* Task 1: recursive */
void hanoiR(int n, int a, int b, int c) {
    if (n == 0)
        return;
    hanoiR(n - 1, a, c, b);
    move(a, b);
    hanoiR(n - 1, c, b, a);
}

/* Task 2: iterative */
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

/* small example: n = 3 with the drawing */
void example() {
    int ch;
    printf("1. recursive  2. iterative: ");
    scanf("%d", &ch);
    verb = 1;
    disp = 1;
    init(3);
    show();
    if (ch == 1)
        hanoiR(3, 0, 2, 1);
    else
        hanoiI(3, 0, 2, 1);
    printf("Total moves: %d\n", moves);
    disp = 0;
}

/* Task 4: execution time for n = 3 ... 11 */
void test() {
    int n, r;
    double tr, ti;
    clock_t s;
    verb = 0;
    disp = 0;
    printf("n\tmoves\trecursive(s)\titerative(s)\n");
    for (n = 3; n <= 11; n++) {
        s = clock();
        for (r = 0; r < REP; r++) {
            init(n);
            hanoiR(n, 0, 2, 1);
        }
        tr = (double)(clock() - s) / CLOCKS_PER_SEC;
        s = clock();
        for (r = 0; r < REP; r++) {
            init(n);
            hanoiI(n, 0, 2, 1);
        }
        ti = (double)(clock() - s) / CLOCKS_PER_SEC;
        printf("%d\t%d\t%f\t%f\n", n, moves, tr, ti);
    }
    printf("(each time is for %d runs)\n", REP);
}

int main() {
    int choice;
    t0 = clock();
    do {
        printf("\n1. Small example (drawing)\n2. Execution time test\n0. Quit\nChoice: ");
        scanf("%d", &choice);
        if (choice == 1)
            example();
        else if (choice == 2)
            test();
    } while (choice != 0);
    return 0;
}
