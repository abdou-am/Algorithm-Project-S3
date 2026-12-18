#include <stdio.h>
#include "StackList.c"


void hanoi(int n, char A, char B, char C, Stack road[3]) ;
void displaydisks(int n, char A, char B, char C) ;
Stack fellStack (int n) ;
void moveDisk(Stack *from, Stack *to) ;
void displaystack(Stack s) ;
void moveanddisplay(Stack s[3], char from, char to) ;

int main (){
    int n ;
    Stack A,B,C ;
    Stack road[3]={A,B,C} ;

    for(int i=0;i<3;i++)
    {
        road[i]=initStack();
    }  
    do
    {
        printf("Enter the number of disks ): ");
        scanf("%d", &n);
    }while (n <= 0) ;
    A=fellStack(n) ;
    hanoi(n,'A','B','C',road) ;

    return 0 ;
}
void hanoi(int n, char A, char B, char C, Stack road[3]) 
{
    if (n == 1) {
        printf("Move disk 1 from %c to %c\n", A, C);
        moveanddisplay(road, A, C);
        return;
    }
    hanoi(n - 1, A, C, B, road);
    printf("Move disk %d from %c to %c\n", n, A, C);
    moveanddisplay(road, A, C);
    hanoi(n - 1, B, A, C, road);

}

void moveDisk(Stack *from, Stack *to) 
{
    int disk = pop(from);
    push(to, disk);
}

Stack fellStack (int n) 
{
    Stack s=initStack();
    for(int i=n;i>0;i--){
        push(&s,i);
    }
    return s ;
}
Stack reverseStack(Stack s) 
{
    Stack reversed = initStack();
    while (!IsEmptyStack(s)) {
        int disk = pop(&s);
        push(&reversed, disk);
    }
    return reversed;
}
void displaystack(Stack s) 
{
    Stack temp = reverseStack(s);
    while (!IsEmptyStack(temp)) {
        int disk = pop(&temp);
        printf("%d ", disk);
    }
    printf("\n");
}
void moveanddisplay(Stack s[3], char from, char to) 
{
    int fromIndex = from - 'A';
    int toIndex = to - 'A';
    moveDisk(&s[fromIndex], &s[toIndex]);
    printf("Move disk from %c to %c\n", from, to);
    printf("Current state:\n");
    for (int i = 0; i < 3; i++) {
        printf("%c: ", 'A' + i);
        displaystack(s[i]);
    }
}