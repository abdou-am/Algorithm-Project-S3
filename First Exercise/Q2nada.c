#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <math.h>//for func pow
#include "StackList.c"
// tryin to fix abdou's solution i did NOT USE the while kheft mnou
// update i just fixed canMove and moveTheSmallest ++ i added my own solution (display without doing the moves) i couldn't try the code without pushing it

// this function checks if there is a possibility to move a disk whcih is not the smallest one . cause we need to move them first to where they can be moved , then when we can't move anyone , we do move the smallest one 

bool canMove(char *x,Stack SA, Stack SB, Stack SC) {
    if (!IsEmptyStack(SA)){
        if (TopStack(SA) != 1){
            if (IsEmptyStack(SB) || TopStack(SA) < TopStack(SB)){
                return true;
            }
            if (IsEmptyStack(SC) || TopStack(SA) < TopStack(SC)){
                return true;
            }    
        }
        else{*x='A';}
    }

    if (!IsEmptyStack(SB)){
        if (TopStack(SB) != 1){
            if (IsEmptyStack(SA) || TopStack(SB) < TopStack(SA)){
                return true;
            }
            if (IsEmptyStack(SC) || TopStack(SB) < TopStack(SC)){
                return true;
            }
        }  
        else {*x='B';}
    }

    if (!IsEmptyStack(SC)){
        if (TopStack(SB) != 1){
            if (IsEmptyStack(SA) || TopStack(SC) < TopStack(SA)){
                return true;
            }
            if (IsEmptyStack(SB) || TopStack(SC) < TopStack(SB)){
                return true;
            }
        } 
    }

    return false;
}

// this function moves the smallest disk to where it should be placed

void moveTheSmallestDisk(int num, int *count,char *x , Stack *SA , Stack *SB , Stack *SC){
    if (num % 2 == 0){
        if (*x=='A'){
            pop(&(*SA));
            push(&(*SB) , 1);
            printf("move disk 1 from A to B \n");
        } 
        else{
            if (*x=='B'){
                pop(&(*SB));
                push(&(*SC) , 1);
                printf("move disk 1 from B to C \n");
                (*count)++;
            }
            else{
                pop(&(*SC));
                push(&(*SA) , 1);
                printf("move disk 1 from C to A\n");
                (*count)--;
            }
        }
        return; 
    }
    if (*x=='A'){
        pop(&(*SA));
        push(&(*SC) , 1);
        printf("move disk 1 from A to C \n");
        (*count)++;
    }
    else{
        if (*x=='B'){
            pop(&(*SB));
            push(&(*SA) , 1);
            printf("move disk 1 from B to A\n");
        }
        else{
            pop(&(*SC));
            push(&(*SB) , 1);
            printf("move disk 1 from C to B\n");
            (*count)--;
        }
    }
}

void moveNotSmallestDisk(Stack *SA ,int *count, Stack *SB , Stack *SC){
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
            (*count)++;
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
                (*count)++;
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
            (*count)++;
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
                (*count)++;
            }
        }
    }
    else if (!IsEmptyStack(*SC)){
        if (IsEmptyStack(*SA)){
            poppedValue = pop(&(*SC));
            push(&(*SA),poppedValue);
            printf("move disk %d from C to A\n",poppedValue);
            (*count)--;
        }
        else if (IsEmptyStack(*SB)){
            poppedValue = pop(&(*SC));
            push(&(*SB),poppedValue);
            printf("move disk %d from C to B\n",poppedValue);
            (*count)--;
        }
        else{
            if (TopStack(*SC) < TopStack(*SA)){
                poppedValue = pop(&(*SC));
                push(&(*SA),poppedValue);
                printf("move disk %d from C to A\n",poppedValue);
                (*count)--;
            }
            else{
                poppedValue = pop(&(*SC));
                push(&(*SB),poppedValue);
                printf("move disk %d from C to B\n",poppedValue);
                (*count)--;
            }
        }
    }

}

// my own solution (displaying the moves without doin them)

void hanoi_display(int n){
    int k,i,count,counter=1;
    char x,y,z,t;
    x='A';
    if (n%2==0){
        y='B';
        z='C';
    }
    else{
        y='C';
        z='B';
    }
    for (k=1;k<pow(2,n);k++){
        count=1;
        i=k;
        while (i%2==0){
            count++;
            i=i/2;
        }
        if (counter%4==1){
            printf("move disk %d from %c to %c\n",count,x,y);
        }
        else if (counter%4==2){
            printf("move disk %d from %c to %c\n",count,x,z);
        }
        else if (counter%4==3){
            printf("move disk %d from %c to %c\n",count,y,z);
        }
        else{
            printf("move disk %d from %c to %c\n",count,x,y);
            t=x; x=z; z=y; y=t; 
        }
        counter++;
    }
}

// my solution (displaying the moves with doin them)

int main(){
    int count,N;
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

    count = 0;
    while(count <= N){
        if (canMove(&x,S1,S2,S3)){
            moveNotSmallestDisk(&S1,&count,&S2,&S3);
        }
        else{
            moveTheSmallestDisk(N,&count,&x,&S1,&S2,&S3);
        }
    }
}