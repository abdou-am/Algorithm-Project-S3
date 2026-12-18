#include<stdio.h>
#include<stdio.h>

 typedef struct Node{
        int data;
        struct Node* next;
    }Node;

 typedef struct {
        Node* top;
    } Stack;

// initStack()
  void initStack(Stack *s){ s->top = NULL; }

// isEmpty()
  bool isEmpty(Stack *s){
        if(s->top == NULL) return true;
        return false;
    }

// push()
  void push(Stack* s, int val){
        Node* newNode = malloc(sizeof(Node));

        if(newNode == NULL) {
            printf("Error allocating memory for new node");
            exit(0);
        }

        newNode->data = val;
        newNode->next = s->top;
        s->top = newNode;
    }

// pop
  void pop(Stack *s,int val){
        if(isEmpty(s)){
            printf("Error, the stack is empty you can not POP");
            return -1;
        }

        Node *tmp = s->top;
        val = s->top->data;
        s->top = s->top->next;
        free(tmp);
    }

// top
  int top(Stack *s){
        if(isEmpty(s)){
            printf("Error, the stack is empty you can not TOP");
            return -1;
        }

        return s->top->data;
    }

// print the values of stack
 void printStack(Stack *s){
        Node* curr = s->top;
        printf("TOP ->");

        while(curr != NULL) {
                printf("%d -> ", curr->data);
                curr = curr->next;
        }

        printf("NULL \n");
    }

//filling the stack A
void fillStack(int n,Stack *A){
    for(int i=1 ; i<=n ; i++){
        push(&A,i);
    }
}


int main(){

   

    return 0;
}


    