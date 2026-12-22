#include <stdio.h>
#include "myStack.c"


void recsolution (Queue *q, int end) ;
void Iterativesolutoin(Queue *patientQueue);

Stack reverseStack(Stack stack) {
    Stack RS = initStack();
    patient x;
    while (!IsEmptyStack(stack)) {
        x = pop(&stack);
        push(&RS, x);
    }
    return RS;
}

void addPatient(Queue *Q, patient newPatient) {

    Stack  S = initStack(), TS;
    patient x;
    int stop = 0;

    while (!isEmptyQueue(*Q)) {
        x = Dequeue(Q);
        push(&S, x);
    }

    TS = reverseStack(S);

    while (!IsEmptyStack(TS) && !stop) {
        x = pop(&TS);

        if (x.priority <= newPatient.priority) {
            Enqueue(Q, x);
        }
        else {
            push(&TS, x);
            stop = 1;
        }
    }

    Enqueue(Q, newPatient);

    while (!IsEmptyStack(TS)) {
        x = pop(&TS);
        Enqueue(Q, x);
    }
}

void displayPatients(Queue *Q) {

    Stack stack = initStack(), TS = initStack();
    patient x;
    int i=1 ;
    printf("la list des patients et leur ordre est :\n") ;
    printf("===================V=======================\n");
    while (!isEmptyQueue(*Q)) {
        x = Dequeue(Q);

        printf("{%d} Patient Number --> %d  ,Priority --> %d\n",i,x.matricule,x.priority);
        i++ ;
        push(&stack, x);
    }
    printf("===================^=======================\n");

    TS = reverseStack(stack);

    while (!IsEmptyStack(TS)) {
        x = pop(&TS);
        Enqueue(Q, x);
    }
}

void treatPatient(Queue *Q) {
    patient x = Dequeue(Q);
    printf("===================V=======================\n\n");
    printf("       Patient Number: %d is done.\n\n",x.matricule);
    printf("===================^=======================\n");
}

int patientNumber = 1;

int main() {

    int solution ;
    Queue patientQueue = InitQueue();
    do
    {
        printf("Choose a version (0: iterative, 1: recursive):") ;
        scanf("%d",&solution) ;
    } while (solution!=1 &&solution!=0);
    if(solution==1){
        recsolution(&patientQueue,0) ;
    }else
    {
        Iterativesolutoin(&patientQueue) ;
    }
    return 0;
}
void recsolution (Queue *q, int end)
{
    if (end==1)
    {
        return ;
    }
    int b=0 ;
    if(isEmptyQueue(*q)){
        do {
                printf("Do you want to exit the program? (Yes: 1 / No: 0): ");
                scanf("%d", &b);
            } while (b != 1 && b != 0);
    }
    if (b==1)
    {
        return ;
    }
    int addChoice ,priority;
    patient newPatient ;
    do 
    {
        printf("Do you want to: \n0. Treat next patient \n1. Add a patient\n Enter your choice:");
        scanf("%d", &addChoice);
    } while (addChoice != 1 && addChoice != 0);
    if (addChoice==1)
    {
        do {
                printf("\nEnter the patient's priority: ");
                scanf("%d", &priority);
            } while (priority < 1 || priority > 3);

            newPatient.matricule = patientNumber;
            newPatient.priority = priority;
            addPatient(q, newPatient);
            patientNumber++;
            displayPatients(q);
    }else if (addChoice == 0 && !isEmptyQueue(*q)) {
        treatPatient(q);
        displayPatients(q);
    }
    recsolution(q,b) ;
}
void Iterativesolutoin(Queue *patientQueue)
{
    int exitChoice = 0;
    int addChoice, priority;
    patient newPatient;

    do {
        do {
            printf("Do you want to: \n0. Treat next patient \n1. Add a patient\n Enter your choice:");
            scanf("%d", &addChoice);
        } while (addChoice != 1 && addChoice != 0);
        if (addChoice == 1) {
            do {
                printf("\nEnter the patient's priority: ");
                scanf("%d", &priority);
            } while (priority < 1 || priority > 3);

            newPatient.matricule = patientNumber;
            newPatient.priority = priority;
            addPatient(patientQueue, newPatient);
            patientNumber++;
            displayPatients(patientQueue);
        }
        else if (addChoice == 0 && !isEmptyQueue(*patientQueue)) {
            treatPatient(patientQueue);
            displayPatients(patientQueue);
        }
        if (isEmptyQueue(*patientQueue)) {
            do {
                printf("Do you want to exit the program? (Yes: 1 / No: 0): ");
                scanf("%d", &exitChoice);
            } while (exitChoice != 1 && exitChoice != 0);
        }
    } while (exitChoice != 1);
    return ;
}