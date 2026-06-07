#include <stdio.h>
#include <stdlib.h>

typedef struct list{
  int number;
  struct list * next;
}pntr;
pntr * tower[4];
int stat[4];
int result,n,i;

int pop(pntr ** p);
void push(pntr ** p,int valr);
int possible(pntr *t1,pntr *t2);
void move(pntr **t1,pntr **t2,int n);

int main(){
  scanf(" %d",&n);
  for(i=0;i<3;i++){
    tower[i] = NULL;
    stat[i] = 1;
  }
  for(i=n;i>0;i--){
    push(&tower[0],i);
  }
  result = 0;
  i = 0;
  while (tower[0] != NULL || tower[1] != NULL){
    int r = (i+1+n%2)%3;
    int b = (i+1+(n+1)%2)%3;
    if (stat[i] && tower[i] != NULL){
      if (possible(tower[i],tower[r])){
        move(&tower[i],&tower[r],1+n%2);
      }else if (possible(tower[i],tower[b])){
        move(&tower[i],&tower[b],1+(n+1)%2);
      }else{i = r;}
    }else{i = r;}
  }
  printf("%d\n",result);
  return 0;
}
int pop(pntr ** p){
  if (*p != NULL) {  
  int value = (*p)->number;
  pntr *nxt_node = *p;
  *p= (*p)->next;
  free(nxt_node);
  return value;
  } 
  return -1;
}
void push(pntr ** p,int valr){
  pntr *y;
  y= (pntr*) malloc(sizeof(pntr));
  y->number = valr;
  y->next = *p;
  *p = y;
}

int possible(pntr *t1,pntr *t2){
  if (t1 !=NULL){
    if (t2 ==NULL){
      return 1;
    }else if(t1->number < t2->number){
      return 1;
    }
  }
  return 0;
}
void move(pntr **t1,pntr **t2,int n){
  stat[i] = stat[(i+(n%2)+1)%3] = 1;
  stat[(i+n)%3] = 0;
  result++;
  i = 0;
  push(t2,pop(t1)); 
}