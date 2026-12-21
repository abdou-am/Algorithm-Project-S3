#include<stdio.h>
#include<stdbool.h>
#include<stdlib.h>
typedef struct patient
{
    int matricle ;
    int perioriti ;  
}patient;

typedef struct node
{
    patient data;
    struct node* next ;
}node;

typedef struct Queue
{
    node* head ;
    node* tail ;
}Queue;


Queue InitQueue()
{
    Queue x ;
    x.head =NULL ;
    x.tail=NULL ;
    return x ;
}

bool isEmptyQueue(Queue q)
{
    return(q.head==NULL) ;
}

patient HeadQueue(Queue q)
{
    patient tmp={0,0};
    if (!isEmptyQueue(q))
    {
        tmp.matricle =q.head->data.matricle;
        tmp.perioriti=q.head->data.perioriti ;
    }else{
        printf("error") ;
    }
    return tmp ;
}
void Enqueue(Queue* q,patient x)
{
    node* new=malloc(sizeof(node)) ;
    new->data =x ;
    new->next=NULL ;
    if(isEmptyQueue(*q))
    {
       q->head=new ;
       q->tail=new ; 
    }else
    {
        q->tail->next=new ;
        q->tail=new ;
    }
    return ;
}
patient Dequeue(Queue* q)
{
    patient x={0,0} ;
    if(!isEmptyQueue(*q))
    {
        x = q->head->data;     
        node* tpr = q->head;   
        q->head = tpr->next;   
        if (q->head == NULL)
        {
            q->tail = NULL;
        }
        free(tpr) ;
    }else{
        printf("error") ;
    }
    return x ;
}