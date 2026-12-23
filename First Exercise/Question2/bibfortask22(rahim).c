#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

typedef struct ij 
{
    int i ;
    int j ;
}ij;

typedef struct cell
{
    ij Coordonnées ;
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
ij TopStack(Stack s)
{
    ij toreturn={-1,-1} ;
    if(!IsEmptyStack(s)){
    return (s->Coordonnées);}
    else{return toreturn;} 
}
void push(Stack *s,ij x)
{
    Stack new;
    new=malloc(sizeof(Cell)) ;
    if(new==NULL){
        printf("error");
        return ;
    }
    new->Coordonnées=x ;
    new->next=*s ;
    *s=new ;
}
ij pop(Stack *s)
{
    ij toreturn={-1,-1};
    if(!IsEmptyStack(*s)){
    ij x=(*s)->Coordonnées ;
    Stack temp=*s ;
    *s=(*s)->next ;
    free(temp);
    return x ;
    }else{return toreturn;}
}