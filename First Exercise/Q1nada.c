#include <stdio.h>

void hanoi_recursive(int n, char A, char B, char C) {

    if (n == 1) {
        printf("move disk 1 from %c to %c\n", A, C);
        return; 
    }
    hanoi_recursive(n - 1, A, C, B);
    printf("move disk %d from %c to %c\n", n, A, C);

    hanoi_recursive(n - 1, B, A, C);
}

int main() {
    int N;
    char x;

    do{
        printf("Enter the amount of disks: ");
        scanf("%d",&N);
    }while(N<=0);

    hanoi_recursive(N, 'A', 'B', 'C');
    return 0;
}