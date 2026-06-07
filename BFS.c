#include <stdio.h>
#include <stdlib.h>

typedef struct tree{
    char data;
    int nChild;
    struct tree * R[];
}pntr;
int b=0;
void search(pntr *t,char wanted){
    if (t){
        if (t->data== wanted){
            b=1;
        }
    }
}
void bfs(pntr * t,char wanted){
    if (t && !b){
        search(t,wanted);
        if (b){return;}
        for (int i=0;i<t->nChild;i++){
            search(t->R[i],wanted);
            if (b){return;}//Do something;
        }
        for (int i=0;i<t->nChild;i++){
            bfs(t->R[i],wanted);            
        }
    }
    return;
}
int main() {
    pntr * t;
    t=NULL;
    bfs(t,'a');
    printf("%d",b);
    return 0;
}