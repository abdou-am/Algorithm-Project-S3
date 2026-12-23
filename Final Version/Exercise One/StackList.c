
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
// defining each element of the stack as a cell

typedef struct cell{
    int data ;
    struct cell *next ;
} Cell ;
x
// defining the stack as a pointer to the first cell of the stack


typedef  Cell *Stack ;

// defining the stack primitives

Stack initStack (){
    return NULL ;
}


bool IsEmptyStack(Stack p){
    return (p==NULL);
}


int TopStack(Stack s){
    if(!IsEmptyStack(s)){
        return (s->data);
    }
    else{
        printf("Error, the stack is empty you can not TOP");
        return -1;
    }
}


void push(Stack *s,int x){
    Stack s2;
    s2=malloc(sizeof(Cell)) ;
    if(s2==NULL){
        printf("error");
        return ;
    }
    s2->data=x ;
    s2->next=*s ;
    *s=s2 ;
}


int pop(Stack *s){
    if(!IsEmptyStack(*s)){
        int x=(*s)->data ;
        Stack temp=*s ;
        *s=(*s)->next ;
        free(temp);
        return x ;
    }
    else{
        printf("Error, the stack is empty you can not POP");
        return -1;
    }
}
