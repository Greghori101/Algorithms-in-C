#include <stdio.h>
#include <stdlib.h>

typedef struct list{
    int component;
    struct list *nxt;
}pntr;

int pop(pntr ** p){
    if (*p != NULL) {  
        int value = (*p)->component;
        pntr *nxt_node = *p;
        *p= (*p)->nxt;
        free(nxt_node);
        return value;
    } 
    return -1;
}

void push(pntr ** stack, int val) {
    pntr * new_node;
    new_node = ( pntr *) malloc(sizeof(pntr));
    new_node->component = val;
    new_node->nxt = *stack;
    *stack = new_node;
}

void merge(int a[],int l,int p,int h){
    int i=l;
    int j=p+1;
    pntr * stack=NULL;  //initializing the variable is important;
    while(i<=p && j<=h){
        if (a[i]>a[j]){
            push(&stack,a[j]);
            j++;
        }else{
            push(&stack,a[i]);
            i++;
        }
    }
    while(i<=p || j<=h){
        if (i<=p){
            push(&stack,a[i]);
            i++;
        }else{
            push(&stack,a[j]);
            j++;
        }
    }
    i=h;
    while(stack!=NULL){
        a[i]=pop(&stack);
        i--;
    }
}

void sort(int a[],int l,int h){
    if (l==h){
        return;
    } 
    int p=(l+h)/2;
    sort(a,l,p);
    sort(a,p+1,h);
    merge(a,l,p,h);
}
int main(){
    int a[10]={9,1,5,3,0,8,2,6,7,4};
    sort(a,0,9);
    for(int k=0 ;k<10;k++){
        printf("%d ",a[k]);
    }
    return 0;
}