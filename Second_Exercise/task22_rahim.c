#include <stdio.h>
#include "bibfortask22(rahim).c"
#include <stdbool.h>
#include <time.h>

int n ;
void fillmatrixe(int mat[n+1][n+1],char way[n+1][n+1]) ;
bool chekifyes(int mat[n+1][n+1],char way[n+1][n+1]);
bool turn(ij x , int mat[n+1][n+1],char direction,char way[n+1][n+1]) ;
void turnoff(ij x,int mat[n+1][n+1]) ;
void displayway(char way[n+1][n+1]) ;

int main ()
{
    clock_t Start ,end ;
    double time_pased ;
    do
    {
        printf("give a valeu of n to the demention of the game (n>1) : " );
        scanf("%d",&n);
    }while(n<=1) ;
    n=n+1 ;

    int mat[n+1][n+1] ;
    char way[n+1][n+1] ;

    fillmatrixe(mat,way) ;
    Start=clock() ;
    bool b= chekifyes(mat,way);
    if (b)
    {
        printf("yes ther is a Way :)\n") ;
        displayway(way) ;
    }else
    {
        printf("No ther is no Way :(") ;
    }

    end=clock();
    time_pased=(double)(end-Start)/CLOCKS_PER_SEC ;
    printf("the time taken is = %.15f ",time_pased) ;

    return 0 ;
}

void fillmatrixe(int mat[n+1][n+1],char way[n+1][n+1])
{
    int i,j ;
    for(i=0;i<=n;i++){
        for(j=0;j<=n;j++){
            if(i==0 ||j==0 ||i==n ||j==n || (i==1 && j==1) || (i==n-1 && j==n-1))
            {
                if(i==1 && j==1){
                    mat[i][j]=0 ;
                    way[i][j]='S' ;
                
                }else if(j==n-1&&i==n-1){
                    mat[i][j]=2 ;
                    way[i][j]='E' ;
                }
                else{
                   mat[i][j]=1 ;
                   way[i][j]='X' ;
                }
            }else{
                do
                {
                    printf("giev [%d][%d] (1 if wall 0 if not )",i,j) ;
                    scanf("%d",&mat[i][j]);
                }while(mat[i][j]!=0 && mat[i][j]!=1) ;
                way[i][j]='X' ;
            }
        }
    }
}

bool chekifyes(int mat[n+1][n+1],char way[n+1][n+1])
{
    ij first ={1,1},y ;
    Stack maza=initStack();

    push(&maza,first);
    while (!IsEmptyStack(maza) && mat[TopStack(maza).i][TopStack(maza).j]!=2)
    {
        turnoff(TopStack(maza),mat);
        if(turn(TopStack(maza),mat,'R',way))
        {
            y.i=TopStack(maza).i ;
            y.j=TopStack(maza).j+1 ;
            push(&maza,y);
            turnoff(y,mat) ;
        }else if(turn(TopStack(maza),mat,'L',way))
        {
            y.i=TopStack(maza).i ;
            y.j=TopStack(maza).j-1 ;
            push(&maza,y);
            turnoff(y,mat) ;
        }else if(turn(TopStack(maza),mat,'U',way))
        {
            y.i=TopStack(maza).i-1 ;
            y.j=TopStack(maza).j ;
            push(&maza,y);
            turnoff(y,mat) ;
        }else if(turn(TopStack(maza),mat,'D',way))
        {
            y.i=TopStack(maza).i+1 ;
            y.j=TopStack(maza).j ;
            push(&maza,y);
            turnoff(y,mat) ;
        }else
        {
            way[TopStack(maza).i][TopStack(maza).j] = 'X';
            pop(&maza);
        }
    }
    return !IsEmptyStack(maza) ;
    
}

void turnoff(ij x,int mat[n+1][n+1])
{
    if(mat[x.i][x.j]==0) mat[x.i][x.j]=8 ;

    return ;
}

bool turn(ij x , int mat[n+1][n+1],char direction,char way[n+1][n+1])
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
void displayway(char way[n+1][n+1])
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