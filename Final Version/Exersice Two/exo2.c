#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include "bibforexo2.c"

//maze filling function
void fillMaze(int n, int m, char ***path) {
    *path = malloc(n * sizeof(char *));
    for (int i = 0; i < n; i++) {
        (*path)[i] = malloc(m * sizeof(char));
        printf("Enter the values for row %d:\n", i+1);
        for (int j = 0; j < m; j++) {
            do{
                scanf(" %c", &(*path)[i][j]);
                if((*path)[i][j]!='1'&&(*path)[i][j]!='0')
                {
                    printf("wrong value in the column %i try again: \n",j+1);
                }
            }while((*path)[i][j]!='1'&&(*path)[i][j]!='0');
        }
    }
    (*path)[0][0]='S';
    (*path)[n-1][m-1]='E';
}
//copying the maze for second use
char **copyMaze(int n, int m, char **path) {
    char **copy = malloc(n * sizeof(char *));
    for (int i = 0; i < n; i++) {
        copy[i] = malloc(m * sizeof(char));
        for (int j = 0; j < m; j++)
            copy[i][j] = path[i][j];
    }
    return copy;
}

void freemaze(int n, char **maze) {
    for (int i = 0; i < n; i++) free(maze[i]);
    free(maze);
}

/*-----------------------------------------task one------------------------------------------------*/

//task 1 recursive solution
bool find_path_rec(int n, int m, char **path, int i, int j) {
    if (i < 0 || i >= n || j < 0 || j >= m ||path[i][j] == '1' || path[i][j] == '*') {
        return false;
    }
    if (path[i][j] == 'E') {
        return true;
    }
    
    path[i][j] = '*';
    if (find_path_rec(n, m, path, i + 1, j)) {
        path[i][j] = 'v';
        return true;
    }
    if (find_path_rec(n, m, path, i - 1, j)) {
        path[i][j] = '^';
        return true;
    }
    if (find_path_rec(n, m, path, i, j + 1)) {
        path[i][j] = '>';
        return true;
    }
    if (find_path_rec(n, m, path, i, j - 1)) {
        path[i][j] = '<';
        return true;
    }
    
    return false;
}

/*-----------------------------------------task two------------------------------------------------*/

bool can_visit(int i, int j, char **mat, int n, int m)//check if u can move to the cell
{
    if (i < 0 || i >= n || j < 0 || j >= m || mat[i][j] == '*')
        return false;
    return mat[i][j] == '0' || mat[i][j] == 'E';
}

void turnoff(ij x, char **mat)//function to mark cells as visited
{
    if (mat[x.i][x.j] == '0' || mat[x.i][x.j] == 'S')
        mat[x.i][x.j] = '*'; 
}

bool turn(ij x, char **mat, char direction, int n, int m)//function to take a move
{
    if (direction == 'D') { mat[x.i][x.j]='v'; return can_visit(x.i + 1, x.j, mat, n, m);}
    if (direction == 'U') { mat[x.i][x.j]='^'; return can_visit(x.i - 1, x.j, mat, n, m);}
    if (direction == 'R') { mat[x.i][x.j]='>'; return can_visit(x.i, x.j + 1, mat, n, m);}
    if (direction == 'L') { mat[x.i][x.j]='<'; return can_visit(x.i, x.j - 1, mat, n, m);}
    
    return false;
}

// iterative solution
bool find_path_it(char **mat, int n, int m)
{
    ij first = {0, 0}, y;
    Stack path = initStack();

    push(&path, first);
    while (!IsEmptyStack(path) && mat[TopStack(path).i][TopStack(path).j] != 'E')
    {
        ij cur = TopStack(path);
        turnoff(cur, mat);
        y = cur;

        if (turn(cur, mat, 'D', n, m))      y.i++;
        else if (turn(cur, mat, 'U', n, m)) y.i--;
        else if (turn(cur, mat, 'R', n, m)) y.j++;
        else if (turn(cur, mat, 'L', n, m)) y.j--;
        else {
            mat[cur.i][cur.j] = '*';
            pop(&path);
            continue;//go to next iteration
        }
        push(&path, y);
    }

    bool found = !IsEmptyStack(path);
    while (!IsEmptyStack(path))  pop(&path);  //clean up for time calculation
    return found;
}


/*-----------------------------------------task three------------------------------------------------*/

//task 3 function to print the path(with recursive solution)
void print_path(int n, int m, char **path) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (i==0 && j==0)
            {
                printf("%c ", 'S');
            }else
                printf("%c ", path[i][j]);
        }
        printf("\n");
    }
}

/*-----------------------------------------task four------------------------------------------------*/

void resetMaze(int n, int m, char **path, char **path2) //function to reset the values of the maze
{ 
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            path[i][j] = path2[i][j];
}

int main(){
    int choice;
    bool y=true;
    int played = 0; 
    int n,m;
    clock_t start,end ;
    bool b ;

    while(y){
        do{
            printf("\n================================\n");
            if (played==0){
                printf("           <<MAZE ESCAPE>>\n");
                printf("================================\n");
                printf("1. Solve a maze\n");
            } else {
                printf("1. Solve another maze\n");
            }
            printf("2. Quit the game\n\n");
            printf("Enter your choice: ");
            scanf("%d", &choice);
        } while (choice != 1 && choice != 2);

        if(choice ==1)
        {
            do{
                printf("Enter the number of rows: ");
                scanf("%d",&n);
            }while(n<=1) ;
            
            do{
                printf("Enter the number of columns: ");
                scanf("%d",&m);
            }while(m<=1) ;
            char **path;
            fillMaze(n, m, &path);
            char **cpath = copyMaze(n, m, path);
            
            printf("\n========== recursive solution ===========\n");
            int repetitions=100000 ;
            start = clock();
            for (int i = 0; i < repetitions; i++) {
                resetMaze(n, m, path, cpath);
                b=find_path_rec(n, m, path, 0, 0);
            }
            end = clock();
            double total1 = (double)(end - start) / CLOCKS_PER_SEC;
            total1 =total1/ repetitions;
            if (b) {
                printf("\n>>ESCAPE SUCCESSFUL! A WAY OUT HAS BEEN FOUND! <<\n");
            }
            else {
                printf("\n>> GAME OVER! NO ESCAPE ROUTE DISCOVERED! <<\n");
            }

            resetMaze(n,m,path,cpath);

            printf("\n========== iterative solution ===========\n");
            start = clock();
            for (int i = 0; i < repetitions; i++) {
                resetMaze(n, m, path, cpath);
                b = find_path_it(path, n, m);
            }
            end = clock();
            double total2 = (double)(end - start) / CLOCKS_PER_SEC;
            total2 =total2/ repetitions;
            if (b) {
                printf("\n>> ESCAPE SUCCESSFUL! A WAY OUT HAS BEEN FOUND! <<\n");
                printf("\nhere's the way out:\n");
                print_path(n, m, path);
            }
            else {
                printf("\n>> GAME OVER! NO ESCAPE ROUTE DISCOVERED! <<\n");
            }
            
            printf("\n===== Execution time =====\n");
            if (total1 / CLOCKS_PER_SEC >= 600){
            printf("Execution time exceeded 10 minutes'Recursive'. Terminating process.\n");
            }
            else{
                printf("Recursive: %.15f seconds\n", total1);
            }
            if (total2 / CLOCKS_PER_SEC >= 600){
            printf("Execution time exceeded 10 minutes'Iterative'. Terminating process.\n");
            }
            else{
                printf("Iterative: %.15f seconds\n", total2);
            }

            freemaze(n,path);
            freemaze(n,cpath);

            played=1;
        }else{
            y=false;        
        }
    }
    printf("Thank you for playing maze escape!\n");
    return 0;
}
