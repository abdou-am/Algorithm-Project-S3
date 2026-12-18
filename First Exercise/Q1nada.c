#include<stdio.h>

void hanoi_recursive(int n, char A, char B, char C) {

    if (n == 1) {
        printf("move disk 1 from %c to %c\n", A, C);
        exit(0); // or return; idk which one
    }
    hanoi_recursive(n - 1, A, C, B);
    printf("move disk %d from %c to %c\n", n, A, C);
    hanoi_recursive(n - 1, B, A, C);
}

int main() {
    int n;
    printf("Enter the number of disks: ");
    scanf("%d", &n);
    hanoi_recursive(n, 'A', 'B', 'C');
    return 0;
}