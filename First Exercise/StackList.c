#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
// defining each element of the stack as a cell

typedef struct cell{
    int data ;
    struct cell *next ;
} Cell ;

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
<<<<<<< HEAD
        return (s->data);
    }
    else{
        printf("Error, the stack is empty you can not TOP");
        return -1;
    }
=======
    return (s->data);}
    else{
        printf("error");
        return -1 ;
    } 
>>>>>>> d716d1645d0fee0cccb31d81e48d4eaa3455e149
}


void push(Stack *s,int x){
    Stack new;
    new=malloc(sizeof(Cell)) ;
    if(new==NULL){
        printf("error");
        return ;
    }
    new->data=x ;
    new->next=*s ;
    *s=new ;
}


int pop(Stack *s){
    if(!IsEmptyStack(*s)){
    int x=(*s)->data ;
    Stack temp=*s ;
    *s=(*s)->next ;
    free(temp);
    return x ;
    }else{return -1;}
}