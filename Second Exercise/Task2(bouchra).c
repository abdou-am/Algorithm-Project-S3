#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
#include "StackList.c"



//can move functions
bool up(int i, int j, char **maze, int n, int m){
  i=i-1; 
  if (i<0 || i>n || j<0 || j>m || maze[i][j]=='1' || maze[i][j]=='x'){
    return false;
  }else 
    return true;
}

bool down(int i, int j, char **maze, int n, int m){
  i=i+1; 
  if (i<0 || i>n || j<0 || j>m || maze[i][j]=='1' || maze[i][j]=='x'){
    return false;
  }else 
    return true;
}

bool left(int i, int j, char **maze, int n, int m){
  j=j-1; 
  if (i<0 || i>n || j<0 || j>m || maze[i][j]=='1' || maze[i][j]=='x'){
    return false;
  }else 
    return true;
}

bool right(int i, int j, char **maze, int n, int m){
  j=j+1; 
  if (i<0 || i>n || j<0 || j>m || maze[i][j]=='1' || maze[i][j]=='x'){
    return false;
  }else 
    return true;
}

//moving functions
void move_up(int *i, int *j){
  i--;
}

void move_down(int *i, int *j){
  i++;
}

void move_right(int *i, int *j){
  j++;
}

void move_left(int *i, int *j){
  j--;
}

//backtracing function to find if we're stuck and need to go back
bool stuck(int i, int j, char **maze, Stack p, int n, int m){
    if (TopStack(p)==1 && !down(i,j,maze,n,m) && !right(i,j,maze,n,m) && !left(i,j,maze,n,m)){
        return false;
    }else if(TopStack(p)==2 && !up(i,j,maze,n,m) && !right(i,j,maze,n,m) && !left(i,j,maze,n,m)){
        return false;
    }else if(TopStack(p)==3 && !up(i,j,maze,n,m) && !right(i,j,maze,n,m) && !down(i,j,maze,n,m)){
        return false;
    }else if(TopStack(p)==3 && !up(i,j,maze,n,m) && !left(i,j,maze,n,m) && !down(i,j,maze,n,m)){
        return false;
    }else 
      return true;
}

//now if we're stuck we need to get out like this
void escape(int *i, int *j, char **maze, Stack *p){
    int I=&i;
    int J=&j;
    int x;
    if (TopStack(p)==1){
        i++;
        maze[I][J]='0';
        x=pop(&p);
    }else if(TopStack(p)==2){
        i--;
        maze[I][J]='0';
        x=pop(&p);
    }else if(TopStack(p)==3){
        j++;
        maze[I][J]='0';
        x=pop(&p);
    }else if(TopStack(p)==3){
        j--;
        maze[I][J]='0';
        x=pop(&p);
    }
}

//function iterative to find a path
bool find_path(int n, int m, char **maze, int i, int j){
    Stack p;
    p=initStack();
    char prv;
    while(up(i,j,maze,n,m) || down(i,j,maze,n,m) || left(i,j,maze,n,m) || right(i,j,maze,n,m)){
         
        prv=maze[i][j];

        while(prv!='E' && !stuck(i,j,maze,p,n,m)){
            while (up(i,j,maze,n,m)){
                push(&p,1);//up=1
                prv=maze[i][j];
                maze[i][j]='x';
                move_up(&i,&j);
            }

            while (down(i,j,maze,n,m)){
                push(&p,2);//down=2
                prv=maze[i][j];
                maze[i][j]='x';
                move_down(&i,&j);
            }

            while (left(i,j,maze,n,m)){
                push(&p,3);//left=3
                prv=maze[i][j];
                maze[i][j]='x';
                move_left(&i,&j);
            }

            while (right(i,j,maze,n,m)){
                push(&p,4);//right=4
                prv=maze[i][j];
                maze[i][j]='x';
                move_right(&i,&j);
            }
        }

        if(prv='E')
          return true;
        else{
           escape(&i,&j,maze,p);
        }
    }
     
     return false;

}

int main(){

    return 0;
}


