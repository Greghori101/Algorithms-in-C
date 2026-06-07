#include <stdio.h>
#include <stdlib.h>

typedef struct tree{
    char data;
    int visited;//for incoming edges
    int nChild;
    struct tree * R[];
}pntr;

int b=0;
void dfs(pntr * t,pntr * previous,char wanted){
    if (t && !b){
        if (t->data == wanted){
            b=1;
            return;
        }
        if (!t->visited){
            t->visited = 1;
            for (int i=0;i<t->nChild;i++){
                dfs(t->R[i],t,wanted);
            }   
        }
    }
    return;
}
int main() {
    pntr * t;
    t=NULL;
    dfs(t,NULL,'a');
    printf("%d",b);
    return 0;
}

















