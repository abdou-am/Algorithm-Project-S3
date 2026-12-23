#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "StackList.c"
#include <time.h>

void printdisks(Stack s) {
    if (IsEmptyStack(s)){return;}

    printdisks(s->next);
    printf("[%d]", s->data);
}

void displayall(Stack rod[3]) {
    for (int r = 0; r < 3; r++) {
        printf("%c ={ ", 'A' + r);
        printdisks(rod[r]);
        printf(" }\n");
    }
    printf("\n");
}

void displayroadall(Stack rod[3],int N) {
    for (int r = 0; r < 3; r++) {
        Stack p = initStack();
        int count = 0;
        if (IsEmptyStack(rod[r])) {printf("|\n");}
        
        while (!IsEmptyStack(rod[r])) { 
            int x = pop(&rod[r]);
            for (int t = 1; t <= N - x; t++) {printf(" ");}
                
            for (int t = 1; t <= 2*x - 1; t++) {printf("#");}
                
            printf("\n");
            push(&p, x);
            count++;
        }
        while (!IsEmptyStack(p)) {push(&rod[r], pop(&p));}
        for (int i = 1; i <= count / 2; i++) { printf(" ");}
        printf("%c\n", 'A' + r);
    }
    printf("\n");
}

void move(char from, char to, int N, int b1, int b2, Stack rod[3]) {
    push(&rod[to - 'A'], pop(&rod[from - 'A']));

    if (b1 == 1){displayall(rod);}
    if (b2 == 1){displayroadall(rod, N);}
}

void hanoi_recursive(int n, char A, char B, char C,int N, int b1 ,int b2 ,Stack rod[3]) {

    if (n == 1) {
        printf("Move disk 1 from %c to %c\n", A, C);
        move(A, C,N, b1, b2, rod);
        return; 
    }
    hanoi_recursive(n - 1, A, C, B, N, b1, b2,rod);
    printf("Move disk %d from %c to %c\n", n, A, C);
    move(A, C,N, b1, b2, rod);

    hanoi_recursive(n - 1, B, A, C, N, b1, b2,rod);
}

int main() {

    int N, b1, b2;
    Stack rod[3];
    clock_t start ,end ;

    do {
        printf("Give the number of disks: ");
        scanf("%d", &N);
    } while (N <= 0);

    do {
        printf("Do you want display task 1? (1 yes / 0 no): ");
        scanf("%d", &b1);
    } while (b1 != 1 && b1 != 0);

    do {
        printf("Do you want display task 2? (1 yes / 0 no): ");
        scanf("%d", &b2);
    } while (b2 != 1 && b2 != 0);

    for (int r = 0; r < 3; r++)
        rod[r] = initStack();

    for (int i = N; i >= 1; i--) {
        push(&rod[0], i);
    }

    start=clock() ;
    if (b1 == 1){displayall(rod);}
    if (b2 == 1){displayroadall(rod, N);}

    hanoi_recursive(N, 'A', 'B', 'C', N, b1, b2, rod);
    end=clock() ;
    double time_of_execution =(double)(end-start)/CLOCKS_PER_SEC ;
    printf("the time of exection is = %.15f s.\n",time_of_execution) ;
    // Free all three stacks
    for (int r = 0; r < 3; r++) {
        while (!IsEmptyStack(rod[r])){pop(&rod[r]);}
    }

    return 0;
}