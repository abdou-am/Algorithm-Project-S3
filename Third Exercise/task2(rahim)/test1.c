#include <stdio.h>
#include "myqueue.c"
#include "myStack.c"

void addone(Queue *q,patient new) ;
void displaylisofmalade (Queue *q) ;
void jwzwahed(Queue* q) ;
Stack reverseStack(Stack s);


int main (){
    int numdepatient =1 ;
    patient new ;
    int choose=0 ;
    int b ,per;
    Queue lesmalade=InitQueue() ;
    do
    {
        do
        {
            printf("do you want to add patien ?(if yes --> 1 if no --> 0): ") ;
            scanf("%d",&b) ;
        } while (b!=1&&b!=0);
        if(b==1)
        {
            do
            {
                printf("give the periorti of this patint ") ;
                scanf("%d",&per) ;
            } while (per>3 ||per<1);
            new.matricle=numdepatient ;
            new.perioriti=per ;
            addone(&lesmalade,new) ;
            numdepatient=numdepatient+1 ;
            printf("l`ordre de patient est :\n") ;
            displaylisofmalade(&lesmalade) ;
        }else if(b==0 && !isEmptyQueue(lesmalade))
        {
            jwzwahed(&lesmalade) ;
            displaylisofmalade(&lesmalade) ;
        }
        if (isEmptyQueue(lesmalade))
        {
            do
            {
                printf("do you want to exit the program ?(if yes --> 1 if no --> 0): ") ;
                scanf("%d",&choose) ;
            }while(choose!=1&&choose!=0) ;
        }
    } while (choose!=1);
    
    return 0 ;
}

void addone(Queue *q, patient new)
{
    Stack s = initStack(), s2;
    patient x;
    int fini = 0;

    while (!isEmptyQueue(*q))
    {
        x = Dequeue(q);
        push(&s, x);
    }
    s2 = reverseStack(s);

    while (!IsEmptyStack(s2) && !fini)
    {
        x = pop(&s2);
        if (x.perioriti <= new.perioriti)
            Enqueue(q, x);
        else
        {
            push(&s2, x);
            fini = 1;
        }
    }
    Enqueue(q, new);
    while (!IsEmptyStack(s2))
    {
        x = pop(&s2);
        Enqueue(q, x);
    }
}
void displaylisofmalade(Queue *q){
    Stack s=initStack() ,s2=initStack();
    patient x;
    while (!isEmptyQueue(*q))
    {
        x=Dequeue(q) ;
        printf("le patient num : %d de la perioriter : %d\n",x.matricle,x.perioriti) ;
        push(&s,x) ;
    }
    printf("\n\n") ;
    s2=reverseStack(s) ;
    while (!IsEmptyStack(s2))
    {
        x=pop(&s2) ;
        Enqueue(q,x) ;
    }
    return ;
}
void jwzwahed(Queue* q) 
{
    patient x=Dequeue(q) ;
    printf("the patient nember : %d is done \n\n" ,x.matricle) ;
    return ;
}
Stack reverseStack(Stack s)
{
    Stack rs = initStack();
    patient x;

    while (!IsEmptyStack(s))
    {
        x = pop(&s);
        push(&rs, x);
    }
    return rs;
}