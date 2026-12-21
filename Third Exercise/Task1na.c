#include<stdio.h>
#include<stdlib.h>
#include <stdbool.h>
// Declaration
typedef struct Node{
int data;
struct Node* next;
} Node;
typedef struct Queue{
Node* front;
Node* rear;
} Queue;

// 1- Initialize the queue
void InitQueue(Queue *q){
q->front = NULL;
q->rear = NULL;
}

// 2- Check if the queue is empty
int IsEmpty(Queue* q){
return (q->front == NULL);
}
// 3- Enqueue (Insert an element at the rear of the Queue)
void Enqueue(Queue* q, int val){
Node* newNode = (Node*) malloc(sizeof(Node));
if(newNode == NULL){
printf("Error when allocating memory space for the new element");
exit(0);
}
newNode->data = val;
newNode->next = NULL;
if(IsEmpty(q)){
q->front = newNode;
q->rear = newNode;
}
else{
q->rear->next = newNode;
q->rear = newNode;
}
}

// 4- Dequeue (Removes an element from the front)
int Dequeue(Queue* q){
if(IsEmpty(q)){
printf("The queue is empty we can not Dequeue");
return -1;
}
Node* tmp = q->front;
int data = q->front->data;
q->front = q->front->next;
if(q->front == NULL) {
q->rear = NULL;
}
free(tmp);
return data;
}

// 5- Front (return only the value without deleting it)
int Front(Queue* q){
if(IsEmpty(q)){
printf("The queue is empty we can not Dequeue");
return -1;
}
int data = q->front->data;
return data;
}
//Helper function: Dispaly
void Dispaly(Queue* q){
Node* curr = q->front;
printf("Queue: ");
while(curr != NULL){
printf("%d -> ", curr->data);
curr = curr->next;
}
printf(" END-Queue\n");
}
