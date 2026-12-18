#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

typedef struct cell
{
    int data ;
    struct cell *next ;
} Cell ;
typedef  Cell *Stack ;

Stack initStack ()
{
    return NULL ;
}
bool IsEmptyStack(Stack p)
{
    return (p==NULL);
}
int TopStack(Stack s)
{
    if(!IsEmptyStack(s)){
    return (s->data);}
    else{
        printf("error");
        return -1 ;
    } 
}
void push(Stack *s,int x)
{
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
int pop(Stack *s)
{
    if(!IsEmptyStack(*s)){
    int x=(*s)->data ;
    Stack temp=*s ;
    *s=(*s)->next ;
    free(temp);
    return x ;
    }else{return -1;}
}