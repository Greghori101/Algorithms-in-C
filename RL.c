#include <stdio.h>
#include <stdlib.h>

typedef struct list{
    char data;
    struct list * next;
}pntr;
void reversed(pntr **list){
    pntr * previous = NULL,*current = *list,*Next;
    while(current){
        Next = current->next;
        current->next = previous;
        previous = current;
        current = Next;
    }
    *list = previous;
}

void read(pntr **list,int num){

  int i;
  if (i<1){return ;}
  *list =(pntr *)malloc(sizeof(pntr));
  scanf(" %c",&((*list)->data));
  (*list)->next = NULL;
  pntr *y = *list;

  for (i=2 ;i<= num;i++) {
    y->next =(pntr *) malloc(sizeof(pntr));
    scanf(" %c",&(y->next->data));
    y = y->next;
    y->next=NULL;
  }
}
int main(){
    pntr *list;
    read(&list,10);
    reversed(&list);
    printf("\n");
    pntr * p=list;
    while(p){
        printf("%c",p->data);
        p=p->next;
    }
    return 0;
}