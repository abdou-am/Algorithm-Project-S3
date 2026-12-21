#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <math.h>//for func pow
#include "StackList.c"

// tryin to fix abdou's solution
// i am not sure about the main
// this function checks if there is a possibility to move a disk whcih is not the smallest one . cause we need to move them first to where they can be moved , then when we can't move anyone , we do move the smallest one 

bool canMove(Stack a, Stack b) {
    
    if(IsEmptyStack(a)){ return false; }
    if(IsEmptyStack(a)){ return true; }
    return (TopStack(a)<TopStack(b));

}

// my pov on his solution 

void moveEven(Stack SA, Stack SB, Stack SC){
    int poppedValue;
    if (canMove(SA,SB)){
        poppedValue = pop(&(*SA));
        push(&(*SB),poppedValue);
        printf("move disk %d from A to B\n",poppedValue);
        return;
    }
    if (canMove(SB,SC)){
        poppedValue = pop(&(*SB));
        push(&(*SC),poppedValue);
        printf("move disk %d from B to C\n",poppedValue);
        return;
    }
    if (canMove(SC,SA)){
        poppedValue = pop(&(*SC));
        push(&(*SA),poppedValue);
        printf("move disk %d from C to A\n",poppedValue);
        return;
    }

}

void moveOdd(Stack SA, Stack SB, Stack SC){
    int poppedValue;
    if (canMove(SA,SC)){
        poppedValue = pop(&(*SA));
        push(&(*SC),poppedValue);
        printf("move disk %d from A to C\n",poppedValue);
        return;
    }
    if (canMove(SC,SB)){
        poppedValue = pop(&(*SC));
        push(&(*SB),poppedValue);
        printf("move disk %d from C to B\n",poppedValue);
        return;
    }
    if (canMove(SB;SA)){
        poppedValue = pop(&(*SB));
        push(&(*SA),poppedValue);
        printf("move disk %d from B to A\n",poppedValue);
        return;
    }
}

int main(){
    int N;
    char x;
    Stack S1,S2,S3;

    // reading the amount of disks
    do{
        printf("Enter the amount of disks: ");
        scanf("%d",&N);
    }while(N<=0);

    S1 = initStack();
    S2 = initStack();
    S3 = initStack();
    // filling the first stack in ascending order

    for (int i=1 ; i<=N ; i++){
        push(&S1, (N-i+1)); 
    }

    for (int i=1 ; i<=N ; i++){
        push(&S1, (N-i+1)); 
    }
    int mov = pow(2,N) - 1;
    for (int i = 1; i <= mov; i++) {
        if (N % 2 == 0) {
            
            if (i % 2 == 1){
                moveEven(&S1,&S2,&S3);
            }
            else{
                moveOdd(&S1,&S2,&S3);
            }
        }
        else {
            if (i % 2 == 1){
                moveOdd(&S1,&S2,&S3);
            }
            else{
                moveEven(&S1,&S2,&S3);
            }
        }
    }
    return 0;
}