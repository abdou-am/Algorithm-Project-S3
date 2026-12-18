#include <stdio.h>

typedef struct road
{
    char name ;
    int disk ;
}road;

void hanoi(int n,road A[],road B[],road C[]) ;
void display(road A[]);
void displayall(road a[],road b[],road c[]) ;
void move(road from[],road to[]);
void moveanddisplay(road from[],road to[],road A[],road B[],road C[]) ;

int main (){

    int n,i ;
    do
    {
        printf("give the number of disks :");
        scanf("%d",&n) ;
    }while(n<=0) ;

    road A[n+1],B[n+1],C[n+1] ;

    A[0].name='A' ;
    A[0].disk=n ;
    B[0].name='B' ;
    B[0].disk=0 ;
    C[0].name='C' ;
    C[0].disk=0 ;

    for(i=1;i<=n;i++)
    {
        A[i].disk=n-i+1 ;
    }

    displayall(A,B,C) ;
    hanoi(n,A,B,C) ;
    return 0 ;
}

void hanoi(int n, road A[],road B[], road C[])
{
    if (n == 1) {
        printf("Move disk 1 from %c to %c\n", A[0].name, C[0].name);
        moveanddisplay(A,C,A,B,C);
        return;
    }
    hanoi(n - 1, A, C, B);
    printf("Move disk %d from %c to %c\n", n, A[0].name, C[0].name);
    moveanddisplay(A,C,A,B,C);
    hanoi(n - 1, B, A, C);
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

void moveanddisplay(road from[],road to[],road A[],road B[],road C[]){
    move(from,to);
    displayall(A,B,C) ;
}