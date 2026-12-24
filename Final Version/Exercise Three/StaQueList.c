#include<stdio.h>
#include<stdbool.h>
#include<stdlib.h>

/*
queue from 9 to 80
stack from 82 to the end
*/
//queue
typedef struct patient{
    int matricule;
    int priority;
}patient;

typedef struct node{
    patient data;
    struct node *next;
}node;

typedef struct Queue{
    node *head;
    node *tail;
}Queue;

Queue InitQueue(){
    Queue x;
    x.head = NULL;
    x.tail = NULL;
    return x;
}

bool isEmptyQueue(Queue q){
    return (q.head == NULL);
}

patient HeadQueue(Queue q){
    patient tmp={0,0};
    if (!isEmptyQueue(q))
    {
        tmp.matricule =q.head->data.matricule;
        tmp.priority=q.head->data.priority ;
    }else{
        printf("error") ;
    }
    return tmp ;
}
void Enqueue(Queue *q, patient x){
    node *new = malloc(sizeof(node));
    if (new == NULL){
        printf("Error: not enough memory.\n");
        return;
    }
    new->data = x;
    new->next = NULL;
    if (isEmptyQueue(*q)){
        q->head = new;
        q->tail = new;
    }
    else{
        q->tail->next = new;
        q->tail = new;
    }
}

patient Dequeue(Queue *q){
    patient x = {0, 0};
    if (!isEmptyQueue(*q)){
        x = q->head->data;
        node *tpr = q->head;
        q->head = tpr->next;
        if (q->head == NULL){
            q->tail = NULL;
        }
        free(tpr);
    }
    else{
        printf("Error: the queue is empty.\n");
    }
    return x;
}

//stack
typedef struct cell{
    patient data;
    struct cell *next;
}Cell;

typedef Cell *Stack;

Stack initStack(){
    return NULL;
}

bool IsEmptyStack(Stack p){
    return (p == NULL);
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

void push(Stack *s, patient x){
    Stack s2 = malloc(sizeof(Cell));
    if (s2 == NULL){
        printf("Error: not enough memory.\n");
        return;
    }
    s2->data = x;
    s2->next = *s;
    *s = s2;
}

patient pop(Stack *s){
    patient x = {0, 0};
    if (!IsEmptyStack(*s)){
        Stack temp = *s;
        x = temp->data;
        *s = temp->next;
        free(temp);
    }
    else{
        printf("Error: the stack is empty.\n");
    }
    return x;
}