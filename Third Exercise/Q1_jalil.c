#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct P {
    int id;
    char name[20];
    int pr;
    struct P *next;
} P;

P *head = NULL, *tail = NULL;
int nid = 1, len = 0, disp = 0;

void showR(P *p) {
    if (p == NULL)
        return;
    printf("[%d %s P%d] ", p->id, p->name, p->pr);
    showR(p->next);
}

void show() {
    printf("Queue (%d): ", len);
    if (head == NULL)
        printf("empty");
    else
        showR(head);
    printf("\n\n");
}

void add(char *name, int pr) {
    P *p = (P *)malloc(sizeof(P));
    p->id = nid++;
    strcpy(p->name, name);
    p->pr = pr;
    p->next = NULL;
    if (head == NULL) {
        head = p;
        tail = p;
    } else {
        tail->next = p;
        tail = p;
    }
    len++;
    printf("Patient %d (%s) arrives, priority %d\n", p->id, p->name, p->pr);
    if (disp)
        show();
}

P *findR(P *p, int pr) {
    if (p == NULL)
        return NULL;
    if (p->pr == pr)
        return p;
    return findR(p->next, pr);
}

P *nextR(int k) {
    P *p;
    if (k > 3)
        return NULL;
    p = findR(head, k);
    if (p != NULL)
        return p;
    return nextR(k + 1);
}

int treat() {
    P *p, *q;
    p = nextR(1);
    if (p == NULL) {
        printf("No patients waiting.\n");
        return 0;
    }
    if (p == head) {
        head = head->next;
        if (head == NULL)
            tail = NULL;
    } else {
        q = head;
        while (q->next != p)
            q = q->next;
        q->next = p->next;
        if (p == tail)
            tail = q;
    }
    printf("Treating patient %d (%s), priority %d\n", p->id, p->name, p->pr);
    free(p);
    len--;
    if (disp)
        show();
    return 1;
}

void sim() {
    int round, k, a;
    char nm[20];
    srand(1);
    for (round = 1; round <= 8; round++) {
        printf("--- round %d ---\n", round);
        a = rand() % 3 + 1;
        for (k = 0; k < a; k++) {
            sprintf(nm, "pat%d", nid);
            add(nm, rand() % 3 + 1);
        }
        treat();
    }
    printf("--- closing: treating the rest ---\n");
    while (len > 0)
        treat();
}

int main(int argc, char *argv[]) {
    int i, ch, p;
    char nm[20];
    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--display") == 0)
            disp = 1;
    }
    do {
        printf("\n1. add patient\n2. treat next patient\n3. show queue\n4. simulation\n0. quit\nchoice: ");
        scanf("%d", &ch);
        if (ch == 1) {
            printf("name: ");
            scanf("%19s", nm);
            printf("priority (1-3): ");
            scanf("%d", &p);
            if (p < 1 || p > 3)
                printf("wrong priority\n");
            else
                add(nm, p);
        } else if (ch == 2)
            treat();
        else if (ch == 3)
            show();
        else if (ch == 4)
            sim();
    } while (ch != 0);
    return 0;
}
