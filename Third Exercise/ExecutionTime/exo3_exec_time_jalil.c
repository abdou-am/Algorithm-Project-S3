/* Exercise 3 - Task 4: execution time (uses the whole exercise) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct patient {
    int id;
    char name[20];
    int prio;
    struct patient *next;
} patient;

patient *head = NULL;
patient *tail = NULL;
int nid = 1;
int len = 0;
int mode = 1;   /* 1 = recursive search, 2 = iterative search */
int disp = 0;   /* 1 = display the queue after each action */
int verb = 1;   /* 1 = print the messages */
clock_t t0;

/* stops the program after 10 minutes */
void chk() {
    if ((double)(clock() - t0) / CLOCKS_PER_SEC > 600) {
        printf("Execution time exceeded 10 minutes. Terminating process.\n");
        exit(0);
    }
}

/* Task 3: display module */
void display() {
    int k;
    patient *p;
    printf("Waiting patients: %d\n", len);
    for (k = 1; k <= 3; k++) {
        printf("Priority %d: ", k);
        p = head;
        while (p != NULL) {
            if (p->prio == k)
                printf("[%d %s] ", p->id, p->name);
            p = p->next;
        }
        printf("\n");
    }
    printf("\n");
}

void add(char name[], int prio) {
    patient *p;
    p = malloc(sizeof(patient));
    p->id = nid;
    nid++;
    strcpy(p->name, name);
    p->prio = prio;
    p->next = NULL;
    if (head == NULL) {
        head = p;
        tail = p;
    } else {
        tail->next = p;
        tail = p;
    }
    len++;
    if (verb == 1)
        printf("Patient %d (%s) arrives, priority %d\n", p->id, p->name, p->prio);
    if (disp == 1)
        display();
    chk();
}

/* Task 1: recursive search */
patient *findR(patient *p, int prio) {
    if (p == NULL)
        return NULL;
    if (p->prio == prio)
        return p;
    return findR(p->next, prio);
}

/* Task 2: iterative search */
patient *findI(patient *p, int prio) {
    while (p != NULL && p->prio != prio)
        p = p->next;
    return p;
}

patient *search(int prio) {
    if (mode == 1)
        return findR(head, prio);
    else
        return findI(head, prio);
}

void treat() {
    patient *p, *q;
    p = search(1);
    if (p == NULL)
        p = search(2);
    if (p == NULL)
        p = search(3);
    if (p == NULL) {
        if (verb == 1)
            printf("No patients waiting.\n");
        return;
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
    if (verb == 1)
        printf("Treating patient %d (%s), priority %d\n", p->id, p->name, p->prio);
    free(p);
    len--;
    if (disp == 1)
        display();
    chk();
}

/* small example to see the three tasks working */
void demo() {
    printf("Search: 1 = recursive, 2 = iterative: ");
    scanf("%d", &mode);
    verb = 1;
    disp = 1;
    add("anna", 3);
    add("omar", 1);
    add("lina", 2);
    add("sara", 1);
    treat();
    treat();
    treat();
    treat();
    disp = 0;
    nid = 1;
}

/* Task 4: execution time for n = 3 ... 11 */
void test() {
    int n, i, k, np;
    double t[3];
    char name[20];
    clock_t s;
    strcpy(name, "p");
    verb = 0;
    disp = 0;
    printf("n\tpatients\trecursive(s)\titerative(s)\n");
    for (n = 3; n <= 11; n++) {
        np = n * 500;
        for (k = 1; k <= 2; k++) {
            mode = k;
            s = clock();
            for (i = 0; i < np; i++)
                add(name, (i * i + i / 2) % 3 + 1);
            while (len > 0)
                treat();
            t[k] = (double)(clock() - s) / CLOCKS_PER_SEC;
        }
        printf("%d\t%d\t\t%f\t%f\n", n, np, t[1], t[2]);
    }
    nid = 1;
}

int main() {
    int choice;
    t0 = clock();
    do {
        printf("\n1. Small example (display on)\n2. Execution time test\n0. Quit\nChoice: ");
        scanf("%d", &choice);
        if (choice == 1)
            demo();
        else if (choice == 2)
            test();
    } while (choice != 0);
    return 0;
}
