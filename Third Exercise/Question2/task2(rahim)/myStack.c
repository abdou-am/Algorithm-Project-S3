#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "myqueue.c"

typedef struct cell{
    patient data ;
    struct cell *next ;
} Cell ;

typedef  Cell *Stack ;

Stack initStack (){
    return NULL ;
}


bool IsEmptyStack(Stack p){
    return (p==NULL);
}


patient TopStack(Stack s){
    if(!IsEmptyStack(s)){
        return (s->data);
    }
    else{
        printf("Error, the stack is empty you can not TOP");
        patient x={0,0} ;
        return x;
    }
}


void push(Stack *s,patient x){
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


patient pop(Stack *s){
    if(!IsEmptyStack(*s)){
        patient x=(*s)->data ;
        Stack temp=*s ;
        *s=(*s)->next ;
        free(temp);
        return x ;
    }
    else{
        printf("Error, the stack is empty you can not POP");
        patient x={0,0} ;
        return x;
    }
}