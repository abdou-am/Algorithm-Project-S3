#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>
#include "StaQueList.c"

clock_t totalTime = 0; // so we can calculate the time in part as rahim said 
clock_t start,end ;
double time_taken ;

/*
func treat add display from 16 to 92
ligne 94 declatation of total time
recersive func from 95 to 165
iterative func from 166 to 230
time execution kayenha inside the rec and itera func and ttahseb in the main
int main       from 231 to the end
*/

// keeps the info ie halpin to make the queue emply without deletin the information
Stack revsatck(Stack S) {
    Stack RS = initStack();
    patient x;
    while (!IsEmptyStack(S)) {
        x = pop(&S);
        push(&RS, x);
    }
    return RS;
}

// add patient in the patient queue
void addPatient(Queue *Q, patient newP) {
    start=clock() ;
    Stack  S = initStack(), TS;
    patient x;
    int stop = 0;

    while (!isEmptyQueue(*Q)) {
        x = Dequeue(Q);
        push(&S, x);
    }

    TS = revsatck(S);

    while (!IsEmptyStack(TS) && !stop) {
        x = pop(&TS);

        if (x.priority <= newP.priority) {
            Enqueue(Q, x);
        }
        else {
            push(&TS, x);
            stop = 1;
        }
    }

    Enqueue(Q, newP);

    while (!IsEmptyStack(TS)) {
        x = pop(&TS);
        Enqueue(Q, x);
    }
    end=clock() ;
    totalTime=totalTime+(end-start) ;
}

// display the queue 
void displayPatients(Queue *Q) {

    start=clock() ;
    Stack S = initStack(), TS = initStack();
    patient x;
    int i=1 ;
    printf("Patients' queue in priority order :\n") ;
    printf("===================V=======================\n");
    while (!isEmptyQueue(*Q)) {
        x = Dequeue(Q);

        printf("{%d} Patient Number --> %d  ,Priority --> %d\n",i,x.matricule,x.priority);
        i++ ;// number of patient in the list
        push(&S, x);
    }
    printf("===================^=======================\n");

    TS = revsatck(S); // reversin the stack so we can keep the queue order as it is

    while (!IsEmptyStack(TS)) { //fill the queue again
        x = pop(&TS);
        Enqueue(Q, x);
    }
    end=clock() ;
    totalTime=totalTime+(end-start) ;
}

// no need to make comments 
void treatPatient(Queue *Q) {
    start=clock() ;
    patient x = Dequeue(Q);
    printf("===================V=======================\n\n");
    printf("       Patient Number: %d is done.\n\n",x.matricule);
    printf("===================^=======================\n");
    end=clock() ;
    totalTime=totalTime+(end-start) ;
}


/*        recersive function       */
void recFunc(Queue *q, int done, int pN){ // first call done=0 in the main so when the user click quit done=1 
    if (done == 1) {
        return;
    }
    int choice = 0, priority = 0;
    patient newP; // new patient

    printf("\nWhat do you want to do?\n");
    printf("1. Add a patient.\n");
    printf("2. Treat a patient.\n");
    printf("3. Show the patients' queue.\n");
    printf("4. Quit.\n");
    do {
            printf("Enter your choice: ");
            scanf("%d", &choice);
        } while (choice < 1 || choice > 4);

    if (choice == 1) {// add patient ie fillin the info and add to the queue
        do {
            printf("Enter the patient's priority (1, 2 or 3): ");
            scanf("%d", &priority);
        } while (priority < 1 || priority > 3);

        newP.matricule = pN;
        newP.priority = priority;

        addPatient(q, newP);
        printf("Patient number %d added.\n", pN);
        pN++;
    }
    else if (choice == 2) {
            start = clock();
            if (isEmptyQueue(*q)) {
                printf("The queue is empty, there is no patient to treat.\n");
            }
            else {
                printf("Treating a patient with priority %d\n", q->head->data.priority);
                treatPatient(q);
            }
    }
    else if (choice == 3) {
            start = clock();
            if (isEmptyQueue(*q)) {
                printf("The queue is empty.\n");
            }
            else {
                displayPatients(q);
            }
    }
    else if (choice == 4) {
        if (choice ==4){ // treat all the left patient
        while (!isEmptyQueue(*q)){
            treatPatient(q);
        }
    }
        done = 1; // so we stop the rec callind
    }
    recFunc(q, done, pN);
}

/*          iterative function        */

void iterFunc(Queue *pq, int pN){ // same concept of the recersive
    int choice = 0, priority = 0;
    patient newP;

    do {
        printf("\nWhat do you want to do?\n");
        printf("1. Add a patient.\n");
        printf("2. Treat a patient.\n");
        printf("3. Show the patients' queue.\n");
        printf("4. Quit.\n");
        do {
            printf("Enter your choice: ");
            scanf("%d", &choice);
        } while (choice < 1 || choice > 4);
        if (choice == 1) {
            do {
                printf("Enter the patient's priority (1, 2 or 3): ");
                scanf("%d", &priority);
            } while (priority < 1 || priority > 3);

            newP.matricule = pN;
            newP.priority = priority;

            addPatient(pq, newP);
            printf("Patient number %d added.\n", pN);
            pN++;
        }
        else if (choice == 2) {
            start = clock();
            if (isEmptyQueue(*pq)) {
                printf("The queue is empty, there is no patient to treat.\n");
            }
            else {
                printf("Treating a patient with priority %d\n", pq->head->data.priority);
                treatPatient(pq);
            }
        }
        else if (choice == 3) {
            start = clock();
            if (isEmptyQueue(*pq)) {
                printf("The queue is empty.\n");
            }
            else {
                displayPatients(pq);
            }
        }
    } 
    while (choice != 4);
        if (choice ==4)
        {
            while (!isEmptyQueue(*pq))
            {
                treatPatient(pq);
            }
        }
}

// the mainnnnnn finaly!!!!!!!!!!!!

int main() {
    int pN = 1; //patient number
    int sol = 0;
    Queue pq = InitQueue(); //patient queue
     

    do {
        printf("Choose the implementation:\n");
        printf("1. Recursive solution\n");
        printf("2. Iterative solution\n");
        printf("Enter your choice: ");
        scanf("%d", &sol);
    } while (sol != 1 && sol != 2);

    if (sol == 1) {
        recFunc(&pq, 0, pN);
        time_taken = (double)(totalTime) / CLOCKS_PER_SEC;
        printf("\nImplementation used:'Recursive'\n ");
        printf("Total execution time: %.15f seconds\n", time_taken);
    }
    else {
        iterFunc(&pq, pN);
        printf("\nImplementation used:'Iterative'\n ");
        time_taken = (double)(totalTime) / CLOCKS_PER_SEC;
        printf("Total execution time: %.15f seconds\n", time_taken);
    }

    return 0;
}