#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
#include "StackList.c"



//can move functions
bool up(int i, int j, char (*maze)[4], int n, int m){
  i=i-1; 
  if (i<0 || i>=n || j<0 || j>=m || maze[i][j]=='1' || maze[i][j]=='x'){
    return false;
  }
  return true;
}

bool down(int i, int j, char (*maze)[4], int n, int m){
  i=i+1; 
  if (i<0 || i>=n || j<0 || j>=m || maze[i][j]=='1' || maze[i][j]=='x'){
    return false;
  }
  return true;
}

bool left(int i, int j, char (*maze)[4], int n, int m){
  j=j-1; 
  if (i<0 || i>=n || j<0 || j>=m || maze[i][j]=='1' || maze[i][j]=='x'){
    return false;
  } 
  return true;
}

bool right(int i, int j, char (*maze)[4], int n, int m){
  j=j+1; 
  if (i<0 || i>=n || j<0 || j>=m || maze[i][j]=='1' || maze[i][j]=='x'){
    return false;
  }else 
    return true;
}

}

//moving functions
void move_up(int *i, int *j){
  (*i)--;
}

void move_down(int *i, int *j){
  (*i)++;
}

void move_right(int *i, int *j){
  (*j)++;
}

void move_left(int *i, int *j){
  (*j)--;
}

//backtracing function to find if we're stuck and need to go back
bool stuck(int i, int j, char (*maze)[4], Stack p, int n, int m){
<<<<<<< HEAD
    if (TopStack(p)==1 && !down(i,j,maze,n,m) && !right(i,j,maze,n,m) && !left(i,j,maze,n,m))
        return true;
    if(TopStack(p)==2 && !up(i,j,maze,n,m) && !right(i,j,maze,n,m) && !left(i,j,maze,n,m))
        return true;
    if(TopStack(p)==3 && !up(i,j,maze,n,m) && !right(i,j,maze,n,m) && !down(i,j,maze,n,m))
        return true;
    if(TopStack(p)==4 && !up(i,j,maze,n,m) && !left(i,j,maze,n,m) && !down(i,j,maze,n,m))
        return true;
    
    return false;
=======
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
>>>>>>> e8ddb6d1325c24eb688d71c9e113338edccbe34b
}

//now if we're stuck we need to get out like this
void escape(int *i, int *j, char (*maze)[4], Stack *p){
    
    int x;
    if (TopStack(*p)==1){
        (*i)++;
        maze[*i][*j]='0';
    
    }else if(TopStack(*p)==2){
        (*i)--;
        maze[*i][*j]='0';
        
    }else if(TopStack(*p)==3){
        (*j)++;
        maze[*i][*j]='0';
        
    }else if(TopStack(*p)==3){
        (*j)--;
        maze[*i][*j]='0';
        
    }
}

//function iterative to find a path
bool find_path(int n, int m, char (*maze)[4], int i, int j){
    Stack p;
    p=initStack();
    int x;
    char prv;
    while(up(i,j,maze,n,m) || down(i,j,maze,n,m) || left(i,j,maze,n,m) || right(i,j,maze,n,m)){
        prv=maze[i][j];
        push(&p,1);
        while(prv!='E' && !stuck(i,j,maze,p,n,m)){
            x=pop(&p);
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
        escape(&i,&j,maze,p);
    }
    
    return false;

}

int main(){

    
    char maze[4][4] = {
        {'S','0','1','1'},
        {'1','0','1','0'},
        {'0','0','0','0'},
        {'1','1','1','E'}
        
    };

    if(find_path(4,4,maze,0,0))
      printf("path found!!!\n");
    else
      printf("path not found TT\n");

  return 0;
}