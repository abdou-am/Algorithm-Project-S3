#include <stdio.h>
#include <stdbool.h>
#include <time.h>
#include "bibfortask22(rahim).c"

int n ;
int m;
void fill_matrix(int mat[n+1][n+1], char way[n+1][m+1])
{
    int i, j;
    for(i = 1; i < n; i++)
    {
        printf("\nEnter row %d: ", i);
        for(j = 1; j < m; j++)
        {
            if(i == 1 && j == 1)
            {
                mat[i][j] = 0;
                way[i][j] = 'S';
            }
            else if(i == n-1 && j == m-1)
            {
                mat[i][j] = 2;
                way[i][j] = 'E';
            }
            else
            { 
                scanf("%d", &mat[i][j]);
                while(mat[i][j] != 0 && mat[i][j] != 1)
                {
                    printf("Invalid value! Enter 0 or 1: ");
                    scanf("%d", &mat[i][j]);
                }
                way[i][j] = 'X';
            }
        }
    }

    for ( i = 0; i <=n; i++)
    {
        for ( i = 0; i <=n; i++)
        {
            if(i == 0 || j == 0 || i == n || j == m)
            {
                mat[i][j] = 1;
                way[i][j] = 'X';
            }
        }
    }
    
}

    void turnoff(ij x,int mat[n+1][m+1])
    {
        if(mat[x.i][x.j]==0) mat[x.i][x.j]=8 ;

        return ;
    }

bool turn(ij x , int mat[n+1][m+1],char direction,char way[n+1][m+1])
{
    if (direction=='R'&&(mat[x.i][x.j+1]==0||mat[x.i][x.j+1]==2))
    {
        if(way[x.i][x.j]!='S') way[x.i][x.j]='>';
        return true ;
    }
    if (direction=='L'&&(mat[x.i][x.j-1]==0||mat[x.i][x.j-1]==2))
    {
        if(way[x.i][x.j]!='S') way[x.i][x.j]='<' ;
        return true ;
    }
    if (direction=='U'&&(mat[x.i-1][x.j]==0||mat[x.i-1][x.j]==2))
    {
        if(way[x.i][x.j]!='S') way[x.i][x.j]='^' ;
        return true ;
    }
    if (direction=='D'&&(mat[x.i+1][x.j]==0||mat[x.i+1][x.j]==2))
    {
        if(way[x.i][x.j]!='S') way[x.i][x.j]='V' ;
        return true ;
    }
    return false ; 
}

bool find_path_it(int mat[n+1][m+1],char way[n+1][m+1])
{
    ij first ={1,1},y ;
    Stack path=initStack();

    push(&path,first);
    while (!IsEmptyStack(path) && mat[TopStack(path).i][TopStack(path).j]!=2)
    {
        turnoff(TopStack(path),mat);
        if(turn(TopStack(path),mat,'R',way))
        {
            y.i=TopStack(path).i ;
            y.j=TopStack(path).j+1 ;
            push(&path,y);
            turnoff(y,mat) ;
        }else if(turn(TopStack(path),mat,'L',way))
        {
            y.i=TopStack(path).i ;
            y.j=TopStack(path).j-1 ;
            push(&path,y);
            turnoff(y,mat) ;
        }else if(turn(TopStack(path),mat,'U',way))
        {
            y.i=TopStack(path).i-1 ;
            y.j=TopStack(path).j ;
            push(&path,y);
            turnoff(y,mat) ;
        }else if(turn(TopStack(path),mat,'D',way))
        {
            y.i=TopStack(path).i+1 ;
            y.j=TopStack(path).j ;
            push(&path,y);
            turnoff(y,mat) ;
        }else
        {
            way[TopStack(path).i][TopStack(path).j] = 'X';
            pop(&path);
        }
    }
    return !IsEmptyStack(path) ;
    
}

//task 3 function to print the path
void display_way(char way[n+1][m+1])
{
    for (int i = 1; i <= n-1; i++)
    {
        for(int j=1;j<=n-1;j++)
        {
            printf("%c",way[i][j]) ;
        }
        printf("\n") ;
    }
}

int main ()
{
    clock_t start2, end2;
    double time_taken2;

    do{
        printf("Enter the number of rows: ");
        scanf("%d",&n);
    }while(n<=1) ;
    n++;
    do{
        printf("Enter the number of columns: ");
        scanf("%d",&m);
    }while(m<=1) ;
    m++;

    int mat[n+1][m+1] ;
    char way[n+1][m+1] ;

    fill_matrix(mat,way) ;
    
    start2 = clock();
    if (find_path_it(mat,way))
    {
        printf("\n>> ESCAPE SUCCESSFUL! A WAY OUT HAS BEEN FOUND! <<\n");
        display_way(way) ;
    }else
        printf("\n>> GAME OVER! NO ESCAPE ROUTE DISCOVERED! <<\n");

    end2 = clock();
    time_taken2 = (double)(end2 - start2) / CLOCKS_PER_SEC;
    printf("Execution time: %f seconds\n", time_taken2);
    
    return 0 ;
}