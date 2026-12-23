#include <stdio.h>
#include <stdlib.h>
#include "StackList.c"

/*
 * Move the top disk from one rod to another, then print the move.
 * The caller must make sure the source is not empty and the move is legal.
 */
void moveDisk(Stack *from, Stack *to, char fromName, char toName) {
    int disk = pop(from);
    push(to, disk);

    printf("Move disk %d from %c to %c\n", disk, fromName, toName);
}

/*
 * Move disk 1 one step around the rods.
 *
 * For an odd number of disks, its route is A -> C -> B -> A.
 * For an even number of disks, its route is A -> B -> C -> A.
 *
 * The smallest disk is always on top of its rod, so we can find it by
 * checking the top disk of each stack.
 */
void moveTheSmallestDisk(int num, Stack *SA, Stack *SB, Stack *SC) {

    if (!IsEmptyStack(*SA) && TopStack(*SA) == 1) {
        if (num % 2 == 0) {
            moveDisk(SA, SB, 'A', 'B');
        } else {
            moveDisk(SA, SC, 'A', 'C');
        }
    } 

    else if (!IsEmptyStack(*SB) && TopStack(*SB) == 1) {
        if (num % 2 == 0) {
            moveDisk(SB, SC, 'B', 'C');
        } else {
            moveDisk(SB, SA, 'B', 'A');
        }
    } 

    else {
        if (num % 2 == 0) {
            moveDisk(SC, SA, 'C', 'A');
        } else {
            moveDisk(SC, SB, 'C', 'B');
        }
    }
}

/*
 * Move the only legal disk between two rods.
 *
 * An empty rod can always receive the other rod's top disk. If both rods
 * contain disks, move the smaller top disk onto the larger one.
 */
void moveLegalDisk(Stack *first, char firstName, Stack *second, char secondName) {
    if (IsEmptyStack(*first)) {
        moveDisk(second, first, secondName, firstName);
    } 
    else if (IsEmptyStack(*second)) {
        moveDisk(first, second, firstName, secondName);
    } 
    else if (TopStack(*first) < TopStack(*second)) {
        moveDisk(first, second, firstName, secondName);
    } 
    else {
        moveDisk(second, first, secondName, firstName);
    }
}

/*
 * Move one non-smallest disk.
 *
 * Do not compare against the rod holding disk 1: the smallest-disk move
 * handles that rod separately. The other two rods have exactly one legal
 * move between them.
 */
void moveTNotheSmallestDisk(Stack *SA, Stack *SB, Stack *SC) {
    if (!IsEmptyStack(*SA) && TopStack(*SA) == 1) {
        moveLegalDisk(SB, 'B', SC, 'C');
    } else if (!IsEmptyStack(*SB) && TopStack(*SB) == 1) {
        moveLegalDisk(SA, 'A', SC, 'C');
    } else {
        /* Disk 1 is on C, so make the legal move between A and B. */
        moveLegalDisk(SA, 'A', SB, 'B');
    }
}

int main(void) {
    int numberOfDisks;
    Stack SA;
    Stack SB;
    Stack SC;

    printf("Enter the amount of disks: ");
    if (scanf("%d", &numberOfDisks) != 1 || numberOfDisks <= 0) {
        fprintf(stderr, "Please enter a positive whole number of disks.\n");
        return EXIT_FAILURE;
    }

    /* Start with all disks on A, largest at the bottom and disk 1 on top. */
    SA = initStack();
    SB = initStack();
    SC = initStack();

    for (int disk = numberOfDisks; disk >= 1; disk--) {
        push(&SA, disk);
    }

    /*
     * Keep going until A and B are empty, meaning every disk is on C.
     * Each round moves disk 1, then (unless the puzzle is already solved)
     * makes one legal move with a different disk.
     */
    while (!IsEmptyStack(SA) || !IsEmptyStack(SB)) {
        moveTheSmallestDisk(numberOfDisks, &SA, &SB, &SC);

        /* Do not make an extra move after the last disk reaches C. */
        if (!IsEmptyStack(SA) || !IsEmptyStack(SB)) {
            moveTNotheSmallestDisk(&SA, &SB, &SC);
        }
    }

}
