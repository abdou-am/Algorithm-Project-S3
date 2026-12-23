#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
int disp = 0;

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
    printf("Patient %d (%s) arrives, priority %d\n", p->id, p->name, p->prio);
    if (disp == 1)
        display();
}

patient *findR(patient *p, int prio) {
    if (p == NULL)
        return NULL;
    if (p->prio == prio)
        return p;
    return findR(p->next, prio);
}

void treat() {
    patient *p, *q;
    p = findR(head, 1);
    if (p == NULL)
        p = findR(head, 2);
    if (p == NULL)
        p = findR(head, 3);
    if (p == NULL) {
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
    printf("Treating patient %d (%s), priority %d\n", p->id, p->name, p->prio);
    free(p);
    len--;
    if (disp == 1)
        display();
}

void simulation() {
    int i, j, k, x, d, lenN;
    char name[20], tmp[10];
    srand(1);
    for (i = 1; i <= 8; i++) {
        printf("--- round %d ---\n", i);
        k = rand() % 3 + 1;
        for (j = 0; j < k; j++) {
            name[0] = 'p';
            name[1] = 'a';
            name[2] = 't';
            x = nid;
            d = 0;
            if (x == 0) {
                tmp[d++] = '0';
            } else {
                while (x > 0) {
                    tmp[d++] = '0' + (x % 10);
                    x = x / 10;
                }
            }
            lenN = 3;
            while (d > 0) {
                d--;
                name[lenN++] = tmp[d];
            }
            name[lenN] = '\0';
            add(name, rand() % 3 + 1);
        }
        treat();
    }
    printf("--- treating the rest ---\n");
    while (len > 0)
        treat();
}

int main() {
    int choice, prio;
    char name[20];

    printf("Display the waiting patients after each action? (1 = yes, 0 = no): ");
    scanf("%d", &disp);

    do {
        printf("\n1. Add a patient\n2. Treat next patient\n3. Display the queue\n4. Simulation\n0. Quit\nChoice: ");
        scanf("%d", &choice);
        if (choice == 1) {
            printf("Name: ");
            scanf("%19s", name);
            printf("Priority (1-3): ");
            scanf("%d", &prio);
            if (prio < 1 || prio > 3)
                printf("Wrong priority\n");
            else
                add(name, prio);
        } else if (choice == 2) {
            treat();
        } else if (choice == 3) {
            display();
        } else if (choice == 4) {
            simulation();
        }
    } while (choice != 0);

    return 0;
}
