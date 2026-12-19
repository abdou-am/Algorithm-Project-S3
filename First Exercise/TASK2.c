#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "StackList.c"

// this function checks if there is a possibility to move a disk whcih is not the smallest one . cause we need to move them first to where they can be moved , then when we can't move anyone , we do move the smallest one 

bool canMove(Stack SA , Stack SB , Stack SC){
    bool firstBool,secondBool,thirdBool;
    if (!IsEmptyStack(SA)){
        if (TopStack(SA) == 1){
            firstBool = false;
        }
        else{
            if ((IsEmptyStack(SB)) || (IsEmptyStack(SC))){
                firstBool = true;
            }
            else{
                if ((TopStack(SA) > TopStack(SB)) && (TopStack(SA) > TopStack(SC))){
                    firstBool = false;
                }
                else{
                    firstBool = true;
                }
            }
        }
    }
    
    else if (!IsEmptyStack(SB)){
        if (TopStack(SB) == 1){
            secondBool = false;
        }
        else{
            if ((IsEmptyStack(SA)) || (IsEmptyStack(SC))){
                secondBool = true;
            }
            else{
                if ((TopStack(SB) > TopStack(SA)) && (TopStack(SB) > TopStack(SC))){
                    secondBool = false;
                }
                else{
                    secondBool = true;
                }
            }
        }
    }
    else {
        if (TopStack(SC) == 1){
            thirdBool = false;
        }
        else{
            if ((IsEmptyStack(SA)) || (IsEmptyStack(SB))){
                thirdBool = true;
            }
            else{
                if ((TopStack(SC) > TopStack(SA)) && (TopStack(SC) > TopStack(SB))){
                    thirdBool = false;
                }
                else{
                    thirdBool = true;
                }
            }
        }
    }
    
    return (thirdBool || secondBool || firstBool);
}

// this function moves the smallest disk to where it should be placed

void moveTheSmallestDisk(int num, int *counter , Stack *SA , Stack *SB , Stack *SC){
    if (num % 2 == 0){
        if (!IsEmptyStack(*SA)){
            if (TopStack(*SA) == 1){
                pop(&(*SA));
                push(&(*SB) , 1);
                printf("move disk 1 from A to B \n");
            }
            else{
                if (!IsEmptyStack(*SB)){
                    if (TopStack(*SB) == 1){
                        pop(&(*SB));
                        push(&(*SC) , 1);
                        printf("move disk 1 from B to C \n");
                        (*counter)++;
                    }
                    else{
                        pop(&(*SC));
                        push(&(*SA) , 1);
                        printf("move disk 1 from C to A\n");
                    }
                }
            }
        }
    }
    else{
        if (!IsEmptyStack(*SA)){
            if (TopStack(*SA) == 1){
                pop(&(*SA));
                push(&(*SC) , 1);
                printf("move disk 1 from A to C \n");
                (*counter)++;
            }
            else{
                if (!IsEmptyStack(*SB)){
                    if (TopStack(*SB) == 1){
                        pop(&(*SB));
                        push(&(*SA) , 1);
                        printf("move disk 1 from B to A\n");
                    }
                    else{
                        pop(&(*SC));
                        push(&(*SB) , 1);
                        printf("move disk 1 from C to B\n");
                    }
                }
            }
        } 
    }
}


void moveNotSmallestDisk(Stack *SA ,int *counter, Stack *SB , Stack *SC){
    int poppedValue;
    if (!IsEmptyStack(*SA)){
        if (IsEmptyStack(*SB)){
            poppedValue = pop(&(*SA));
            push(&(*SB),poppedValue);
            printf("move disk %d from A to B\n",poppedValue);
        }
        else if (IsEmptyStack(*SC)){
            poppedValue = pop(&(*SA));
            push(&(*SC),poppedValue);
            printf("move disk %d from A to C\n",poppedValue);
            (*counter)++;
        }
        else{
            if (TopStack(*SA) < TopStack(*SB)){
                poppedValue = pop(&(*SA));
                push(&(*SB),poppedValue);
                printf("move disk %d from A to B\n",poppedValue);
            }
            else{
                poppedValue = pop(&(*SA));
                push(&(*SC),poppedValue);
                printf("move disk %d from A to C\n",poppedValue);
                (*counter)++;
            }
        }
    }
    else if (!IsEmptyStack(*SB)){
        if (IsEmptyStack(*SA)){
            poppedValue = pop(&(*SB));
            push(&(*SA),poppedValue);
            printf("move disk %d from B to A\n",poppedValue);
        }
        else if (IsEmptyStack(*SC)){
            poppedValue = pop(&(*SB));
            push(&(*SC),poppedValue);
            printf("move disk %d from B to C\n",poppedValue);
            (*counter)++;
        }
        else{
            if (TopStack(*SB) < TopStack(*SA)){
                poppedValue = pop(&(*SB));
                push(&(*SA),poppedValue);
                printf("move disk %d from B to A\n",poppedValue);
            }
            else{
                poppedValue = pop(&(*SB));
                push(&(*SC),poppedValue);
                printf("move disk %d from B to C\n",poppedValue);
                (*counter)++;
            }
        }
    }
    else if (!IsEmptyStack(*SC)){
        if (IsEmptyStack(*SA)){
            poppedValue = pop(&(*SC));
            push(&(*SA),poppedValue);
            printf("move disk %d from C to A\n",poppedValue);
        }
        else if (IsEmptyStack(*SB)){
            poppedValue = pop(&(*SC));
            push(&(*SB),poppedValue);
            printf("move disk %d from C to B\n",poppedValue);
            (*counter)++;
        }
        else{
            if (TopStack(*SC) < TopStack(*SA)){
                poppedValue = pop(&(*SC));
                push(&(*SA),poppedValue);
                printf("move disk %d from C to A\n",poppedValue);
            }
            else{
                poppedValue = pop(&(*SC));
                push(&(*SB),poppedValue);
                printf("move disk %d from C to B\n",poppedValue);
            }
        }
    }

}
int main(){

    int count,N;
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

    count = 0;
    while(count < N){
        if (canMove(S1,S2,S3)){
            moveNotSmallestDisk(&S1,&count,&S2,&S3);
        }
        else{
            moveTheSmallestDisk(N,&count,&S1,&S2,&S3);
        }
    }
}
