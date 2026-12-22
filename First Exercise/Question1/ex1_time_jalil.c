#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAXD 20
#define REP 2000

int rod[3][MAXD];
int top[3];
int N;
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

int main() {
    int n, r;
    double tr, ti;
    clock_t s;
    t0 = clock();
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
    return 0;
}
