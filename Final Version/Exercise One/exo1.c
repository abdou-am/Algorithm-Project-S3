#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "StackList.c"

/*  from 17 to 99 recursive +display task 1 and task3
    from 100 to 192 iterative +display
    from 193 to 243 time execution 
    fram 244  int main
*/

#define REP 1000
int a1 = 1; // 1 = print , 0 = nothing (for the timing)
long a2 = 0; /* number of moves made since the last reset */
int N,b1,b2;

/*             recersive solution            */

//display one stack task 1
void printdisks(Stack s){

    if (IsEmptyStack(s)){return;}

    printdisks(s->next);
    printf("[%d]", s->data);
}

// display all the task 1
void displayall(Stack rod[3]){

    for (int r = 0; r < 3; r++){
        printf("%c ={ ", 'A' + r);
        printdisks(rod[r]);
        printf(" }\n");
    }
    printf("\n");
}

//display task 3
void displayroadall(Stack rod[3]){

    for (int r = 0; r < 3; r++){
        Stack p = initStack();
        int count = 0;
        if (IsEmptyStack(rod[r])){
            printf("|\n");
        }

        while (!IsEmptyStack(rod[r])){

            int x = pop(&rod[r]);
            for (int t = 1; t <= x; t++){
                printf("#");
            }

            printf("\n");
            push(&p, x);
            count++;
        }
        while (!IsEmptyStack(p)){
            push(&rod[r], pop(&p));
        }
        for (int i = 1; i <= count / 2; i++){
            printf(" ");
        }
        printf("%c\n", 'A' + r);
    }
    printf("\n");
}

// Moves the top disk. Used by BOTH func
void move(char from, char to, Stack rod[3]){
    push(&rod[to - 'A'], pop(&rod[from - 'A'])); //using the code ASCII
    a2++;

    if (b1 == 1){displayall(rod);} 
    if (b2 == 1){displayroadall(rod);}
        
}

void hanoi_recursive(int n, char A, char B, char C, Stack rod[3]){

    if (n == 1){
        if (a1){
            printf("Move disk 1 from %c to %c\n", A, C);
        }
        move(A, C, rod);
        return;
    }
    hanoi_recursive(n - 1, A, C, B, rod);
    if (a1){
        printf("Move disk %d from %c to %c\n", n, A, C);
    }
    move(A, C, rod);

    hanoi_recursive(n - 1, B, A, C, rod);
}


/*             iterative solution            */


void moveDisk(char from, char to, Stack rod[3]){
    if (a1){
        printf("Move disk %d from %c to %c\n", TopStack(rod[from - 'A']), from, to);
    }
    move(from, to, rod);
}

/*
 * Disk 1 always goes around the rods in the same direction:
 * odd number of disks:  A -> C -> B -> A
 * even number of disks: A -> B -> C -> A
*/

//move disk 1
void moveTheSmallestDisk(Stack rod[3]){

    if (!IsEmptyStack(rod[0]) && TopStack(rod[0]) == 1){
        if (N % 2 == 0) {
            moveDisk('A', 'B',rod);
        } else {
            moveDisk('A', 'C',rod);
        }
    }
    else{
        if (!IsEmptyStack(rod[1]) && TopStack(rod[1]) == 1){
        if (N % 2 == 0) {
            moveDisk('B', 'C',rod);
        } else {
            moveDisk('B', 'A',rod);
        }
        }
        else{
            if (N % 2 == 0) {
                moveDisk('C', 'A',rod);
            } else {
                moveDisk('C', 'B',rod);
            }
        }
    } 
}

// Makes the only legal move between two rods
void moveLegalDisk(char st, char nd, Stack rod[3]){
    Stack s1 = rod[st - 'A'];
    Stack s2 = rod[nd - 'A'];

    if (IsEmptyStack(s1)){
        moveDisk(nd, st, rod);
    }
    else{
        if (IsEmptyStack(s2)){
            moveDisk(st, nd, rod);
        }
        else{
            if (TopStack(s1) < TopStack(s2)){
                moveDisk(st, nd, rod);
            }
            else{
                moveDisk(nd, st, rod);
            }
        } 
    } 
}

// Moves a disk other than disk 1
void moveNotTheSmallestDisk(Stack rod[3]){
    if (!IsEmptyStack(rod[0]) && TopStack(rod[0]) == 1){
        moveLegalDisk('B', 'C', rod);
    }
    else{
        if (!IsEmptyStack(rod[1]) && TopStack(rod[1]) == 1){
            moveLegalDisk('A', 'C', rod);
        }
        else{
            moveLegalDisk('A', 'B', rod);
        }
    } 
}

void hanoi_iterative(Stack rod[3]){
    
    while (!IsEmptyStack(rod[0]) || !IsEmptyStack(rod[1])){// Repeat until A and B are empty, so every disk is on C.
        moveTheSmallestDisk( rod);
        
        if (!IsEmptyStack(rod[0]) || !IsEmptyStack(rod[1])){// Do not make an extra move after the last disk reaches C
            moveNotTheSmallestDisk( rod);
        }
    }
}

/*               time execution             */

//make it empty to every run starts from the same position
void emptyRods(Stack rod[3]){
    for (int r = 0; r < 3; r++)
    {
        while (!IsEmptyStack(rod[r]))
        {
            pop(&rod[r]);
        }
    }
}

// all disks on A
void resetRods(Stack rod[3]){
    emptyRods(rod);
    for (int i = N; i >= 1; i--)
    {
        push(&rod[0], i);
    }
    a2 = 0;
}

//needed to solve the hanoi REP times to return time
double measureTime(int useRec, Stack rod[3]){
    clock_t start, end;
    int B1,B2;
    B1=b1;b1=0;
    B2=b2;b2=0;
    a1 = 0;
    start = clock(); 

    for (int i = 0; i < REP; i++)
    {
        resetRods(rod); //to every run starts from the same position
        if (useRec){
            hanoi_recursive(N, 'A', 'B', 'C', rod);
        }
        else
        {
            hanoi_iterative( rod);
        }
    }

    end = clock();
    a1 = 1; b1=B1; b2=B2;
    return (double)(end - start) / CLOCKS_PER_SEC;
}

/*             main               */

int main(void)
{
    int max = 11;
    int choice;
    int played = 0;   // 0 = first menu, 1 = "again" menu
    Stack rod[3];

    while (1){

        // ---------- menu ----------
        do{
            printf("\n================================\n");
            if (!played){
                printf("       TOWER OF HANOI\n");
                printf("================================\n");
                printf("1. Solve the Hanoi game\n");
            } else {
                printf("1. Solve Hanoi again\n");
            }
            printf("2. Quit the game\n\n");
            printf("Enter your choice: ");

            choice = 0;
            if (scanf("%d", &choice) == EOF){ return 0; }
            scanf("%*[^\n]");   // throw away the rest of the line
        } while (choice != 1 && choice != 2);

        if (choice == 2){
            return;
        }

        // ---------- questions ----------
        do{
            printf("Do you want to display Task 1? (1 = Yes, 0 = No): ");
            b1 = -1;
            if (scanf("%d", &b1) == EOF){ return 0; }
            scanf("%*[^\n]");
        } while (b1 != 1 && b1 != 0);

        do{
            printf("Do you want to display Task 2? (1 = Yes, 0 = No): ");
            b2 = -1;
            if (scanf("%d", &b2) == EOF){ return 0; }
            scanf("%*[^\n]");
        } while (b2 != 1 && b2 != 0);

        do{
            printf("Give the number of disks (1 to %d): ", max);
            N = 0;
            if (scanf("%d", &N) == EOF){ return 0; }
            scanf("%*[^\n]");
        } while (N <= 0 || N > max);

        // ---------- new game ----------
        a1 = 1;
        for (int r = 0; r < 3; r++){ rod[r] = initStack(); } // A=0 ,B=1 ,C=2

        printf("\n===== Recursive Solution =====\n");
        resetRods(rod);
        if (b1 == 1){ displayall(rod); }
        if (b2 == 1){ displayroadall(rod); }
        hanoi_recursive(N, 'A', 'B', 'C', rod);
        printf("Total moves: %ld\n", a2);

        printf("\n===== Iterative Solution =====\n");
        resetRods(rod);
        if (b1 == 1){ displayall(rod); }
        if (b2 == 1){ displayroadall(rod); }
        hanoi_iterative(rod);
        printf("Total moves: %ld\n", a2);

        // no displays while timing
        b1 = 0;
        b2 = 0;

        double timeRec = measureTime(1, rod);
        double timeIte = measureTime(0, rod);

        printf("\n===== Execution time (%d disks, %d runs each) ====\n", N, REP);
        printf("Recursive: %f seconds\n", timeRec);
        printf("Iterative: %f seconds\n", timeIte);

        emptyRods(rod);
        played = 1;
    }

    printf("Thank you for playing Tower of Hanoi!\n");
    return 0;
}