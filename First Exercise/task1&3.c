#include <stdio.h>

typedef struct road
{
    char name ;
    int disk ;
}road;

void hanoi(int n,road A[],road B[],road C[],int b1,int b2) ;
void display(road A[]);
void displayall(road a[],road b[],road c[]) ;
void move(road from[],road to[]);
void moveanddisplayandpresent(road from[],road to[],road A[],road B[],road C[],int b1, int b2) ;
void displayroadall(road a[],road b[], road c[]);
void displayroad(road x[]) ;
int N ;



int main (){

    int n,i ;
    int b1 ,b2 ;
    do
    {
        printf("give the number of disks :");
        scanf("%d",&n) ;
    }while(n<=0) ;
    N =n ;
    road A[n+1],B[n+1],C[n+1] ;

    A[0].name='A' ;
    A[0].disk=n ;
    B[0].name='B' ;
    B[0].disk=0 ;
    C[0].name='C' ;
    C[0].disk=0 ;
    do
    {
        printf("do you want to display(task1/3)(if yes --> 1 if no --> 0): ");
        scanf("%d",&b1) ;
    } while (b1!=1 && b1!=0);
    do
    {
        printf("do you want to display(task3) (if yes --> 1 if no --> 0) :");
        scanf("%d",&b2) ;
    } while (b2!=1 && b2!=0);
    for(i=1;i<=n;i++)
    {
        A[i].disk=n-i+1 ;
    }
    if(b1==1)
    displayall(A,B,C) ;
    if(b2==1)
    displayroadall(A,B,C) ;
    hanoi(n,A,B,C,b1,b2) ;
    return 0 ;
}

void hanoi(int n, road A[],road B[], road C[],int b1,int b2)
{
    if (n == 1) {
        printf("Move disk 1 from %c to %c\n", A[0].name, C[0].name);
        moveanddisplayandpresent(A,C,A,B,C,b1,b2);
        return;
    }
    hanoi(n - 1, A, C, B,b1,b2);
    printf("Move disk %d from %c to %c\n", n, A[0].name, C[0].name);
    moveanddisplayandpresent(A,C,A,B,C,b1,b2);
    hanoi(n - 1, B, A, C,b1,b2);
}

void display(road T[])
{
    printf("%c ={ ",T[0].name) ;
    for(int i=1;i<=T[0].disk;i++){
        printf("[%d]",T[i].disk);
    }
    printf(" }\n");
}

void displayall(road a[],road b[],road c[])
{
    if(a[0].name=='A') display(a);
    else if(b[0].name=='A') display(b);
    else display(c);

    if(a[0].name=='B') display(a);
    else if(b[0].name=='B') display(b);
    else display(c);

    if(a[0].name=='C') display(a);
    else if(b[0].name=='C') display(b);
    else display(c);

    printf("\n");
}

void move(road from[],road to[])
{
    int x = from[from[0].disk].disk;
    to[to[0].disk+1].disk = x;
    from[0].disk--;
    to[0].disk++;
}

void moveanddisplayandpresent(road from[],road to[],road A[],road B[],road C[],int b1,int b2){
    if(b1==1)
    {
        move(from,to);
        displayall(A,B,C) ;
    }
    if(b2==1)
    displayroadall(A,B,C);
}
void displayroad(road x[])
{
    int i,t ;
    if(x[0].disk==0)
    {   
        printf("|\n") ;
    }
    for(i=x[0].disk;i>=1;i--)
    {
        for(t=1; t<=N-x[i].disk; t++){  
            printf(" ");
        }
        for(t=1; t<=2*x[i].disk-1; t++){
            printf("#");
        }    
        printf("\n") ;
    }
}
void displayroadall(road a[],road b[], road c[])
{
    int i ;
    if(a[0].name=='A') {
        displayroad(a);
        if(a[0].disk!=0){
            for(i=1;i<=a[0].disk/2;i++)
            {    
                printf(" ") ;
            } 
        }
        printf("A\n") ;
    }
    else if(b[0].name=='A') {
        displayroad(b);
        if(b[0].disk!=0){
            for(i=1;i<=b[0].disk/2;i++)
            {    
                printf(" ") ;
            } 
        }
        printf("A\n") ;
    }
    else {
        displayroad(c);
        if(c[0].disk!=0){
            for(i=1;i<=c[0].disk/2;i++)
            {    
                printf(" ") ;
            } 
        }
        printf("A\n") ;
    }

    if(a[0].name=='B') {
        displayroad(a);
        if(a[0].disk!=0){
            for(i=1;i<=a[0].disk/2;i++)
            {    
                printf(" ") ;
            } 
        }
        printf("B\n") ;
    }
    else if(b[0].name=='B') {
        displayroad(b);
        if(b[0].disk!=0){
            for(i=1;i<=b[0].disk/2;i++)
            {    
                printf(" ") ;
            } 
        }
        printf("B\n") ;
    }
    else {
        displayroad(c);
        if(c[0].disk!=0){
            for(i=1;i<=c[0].disk/2;i++)
            {    
                printf(" ") ;
            } 
        }
        printf("B\n") ;
    }

    if(a[0].name=='C') {
        displayroad(a);
        if(a[0].disk!=0){
            for(i=1;i<=a[0].disk/2;i++)
            {    
                printf(" ") ;
            } 
        }
        printf("C\n") ;
    }
    else if(b[0].name=='C') {
        displayroad(b);
        if(b[0].disk!=0){
            for(i=1;i<=b[0].disk/2;i++)
            {    
                printf(" ") ;
            } 
        }
        printf("C\n") ;
    }
    else {
        displayroad(c);
        if(c[0].disk!=0){
            for(i=1;i<=c[0].disk/2;i++)
            {    
                printf(" ") ;
            } 
        }
        printf("C\n") ;
    }

    printf("\n");
}
