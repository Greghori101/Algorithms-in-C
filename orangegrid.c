#include <stdio.h>
#include <stdlib.h>

int done(int grid[10][10],int gridSize,int gridColSize){
    for (int i=0;i<gridSize;i++){
        for (int j=0;j<gridColSize;j++){
            if (grid[i][j]==1) return 0;
        }
    }
    return 1;
}
int minute=0;
int changed =1;
int orangesRotting(int grid[10][10], int gridSize, int gridColSize){    
    if (done(grid,gridSize,gridColSize)){
        return minute;
    }else if (!changed) return-1;
    changed =0;
    for (int i=0;i<gridSize;i++){
        for (int j=0;j<gridColSize;j++){
            if (grid[i][j]==2){
                if (i>0 ) {if (grid[i-1][j]!=0 && grid[i-1][j]!=2) {grid[i-1][j]=2;changed=1;}}
                if (i<gridSize ) {if  (grid[i+1][j]!=0 && grid[i+1][j]!=2){ grid[i+1][j]=2;changed=1;i++;}}
                if (j>0 ){if  (grid[i][j-1]!=0 && grid[i][j-1]!=2) {grid[i][j-1]=2;changed=1;}}
                if (j<gridColSize ){if (grid[i][j+1]!=0 && grid[i][j+1]!=2) {grid[i][j+1]=2;changed=1;j++;}}
            }
        }
    }
    minute++; 
    return orangesRotting(grid,gridSize,gridColSize);
}

int main(){
    int grid[10][10]={{2,1,1},{0,0,0},{0,0,0}};
    printf("%d",orangesRotting(grid,3,3));
    
    return 0;
}