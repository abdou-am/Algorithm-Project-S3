//** Implementation tae Hanoi Tower 
//n9dro ndo chwiya functions li ktbthom hna njm3ohom m3a final */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAXD 20

int rod[3][MAXD];
int top[3];
int N, disp = 0, pr = 1; //test
long cnt;
clock_t t0;

typedef struct {
    int n, a, b, c, mv;
} Fr;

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
            for (k = 0; k < N - s; k++) printf(" ");
            for (k = 0; k < s; k++) printf("=");
            printf("|");
            for (k = 0; k < s; k++) printf("=");
            for (k = 0; k < N - s; k++) printf(" ");
            printf("  ");
        }
        printf("\n");
    }
    for (j = 0; j < 3; j++) {
        for (k = 0; k < N; k++) printf("-");
        printf("%c", 'A' + j);
        for (k = 0; k < N; k++) printf("-");
        printf("  ");
    }
    printf("\n\n");
}

void init(int n) {
    int i;
    N = n;
    cnt = 0;
    top[0] = n;
    top[1] = 0;
    top[2] = 0;
    for (i = 0; i < n; i++)
        rod[0][i] = n - i;
}

void move(int a, int b) {
    int d;
    d = rod[a][--top[a]];
    rod[b][top[b]++] = d;
    cnt++;
    if (pr)
        printf("Move disk %d from %c -> %c\n", d, 'A' + a, 'A' + b);
    if (disp)
        show();
    chk();
}

void hanoiR(int n, int a, int b, int c) {
    if (n == 0)
        return;
    hanoiR(n - 1, a, c, b);
    move(a, b);
    hanoiR(n - 1, c, b, a);
}

void hanoiI(int n, int a, int b, int c) {
    Fr st[100], f;
    int sp = 0;
    st[sp].n = n; st[sp].a = a; st[sp].b = b; st[sp].c = c; st[sp].mv = 0;
    sp++;
    while (sp > 0) {
        f = st[--sp];
        if (f.mv) {
            move(f.a, f.b);
            continue;
        }
        if (f.n == 0)
            continue;
        st[sp].n = f.n - 1; st[sp].a = f.c; st[sp].b = f.b; st[sp].c = f.a; st[sp].mv = 0;
        sp++;
        st[sp].n = 0; st[sp].a = f.a; st[sp].b = f.b; st[sp].c = 0; st[sp].mv = 1;
        sp++;
        st[sp].n = f.n - 1; st[sp].a = f.a; st[sp].b = f.c; st[sp].c = f.b; st[sp].mv = 0;
        sp++;
    }
}

void bench() {
    int n, r, REP = 2000;
    double tr, ti;
    clock_t s;
    pr = 0;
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
        printf("%d\t%ld\t%f\t%f\n", n, cnt, tr, ti);
    }
    printf("(each time is for %d runs)\n", REP);
}

int main(int argc, char *argv[]) {
    int i, n, ch, bn = 0;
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
    printf("n = "); //y printi
    scanf("%d", &n);
    if (n < 1 || n > MAXD) {
        printf("n must be between 1 and %d\n", MAXD);
        return 1;
    }
    printf("1. recursive\n2. iterative\nchoice: ");
    scanf("%d", &ch);
    init(n);
    if (disp)
        show();
    s = clock();
    if (ch == 1)
        hanoiR(n, 0, 2, 1);
    else
        hanoiI(n, 0, 2, 1);
    t = (double)(clock() - s) / CLOCKS_PER_SEC;
    printf("total moves = %ld\n", cnt);
    printf("Execution time: %f seconds\n", t);
    return 0;
}