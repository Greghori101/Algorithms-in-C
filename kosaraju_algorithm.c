#include <stdio.h>
#include <stdlib.h>


typedef struct  node {
	int C_visited;
	char component;
	struct node * nxt;
}pntr;
 
typedef struct vertix {
	char  vector1;
  char  vector2;
	struct vertix * nxt;
}pointer;

char  pop(pntr **stack,char val);
void push(pntr ** stack, char val);
void  reset(pointer * vect,pntr *list);
char *popv(pointer **vect);
void pushv(pointer ** vect, char Val[3]);
void read_list(pntr **list,int num);
void read_vect(pointer **vect ,int num);
pntr * search(char c,pntr *list);
int searchv(char c,pointer ** vect);
void delete_list(pntr *vect);
void delete_vector(pointer *vect);
void copy(pointer *vect,pointer **vector);
void move(pointer **v1,pointer **v2);

char charcter,c;
int n,m;
pntr *list=NULL,*p=NULL, *stack=NULL;
pointer *vect=NULL,*v1=NULL,*v2=NULL;

int main(){
  printf("enter the number of component/: ");
  scanf("%d",&n);
  printf("enter the number of virtex/: ");
  scanf("%d",&m);
  printf("enter the value of componnets\n");
  read_list(&list,n);
  printf("enter the value of vertix\n");
  read_vect(&vect,m);
  pointer * vector;
  copy(vect,&vector);
  int found;
  char str[3];
  while (vect != NULL){
    charcter = vect->vector1;
    str[0]= str[1] = charcter;
    pushv(&v1,str);
    while(v1 != NULL){
      found = searchv(charcter,&vect);
      p = search(charcter,list);
      if (found && !p->C_visited){
        move(&v1,&vect);
      }else {
        if(!p->C_visited){
          push(&stack,p->component);
          p->C_visited = 1;
        }
        charcter = v1->vector1;
        pushv(&v2,popv(&v1));
        p = search(charcter,list);
        p->C_visited=0;
      }
    }
  }
  p= stack;
  while (p){
    printf("%c\n",p->component);
    p= p->nxt;
  }
  char beta;

  reset(vector,list);
  pointer *vr =vector;
  while (vr){
    printf("%c%c\n",vr->vector1,vr->vector2);
    vr =vr->nxt;
  }
  while(stack != NULL){
    charcter = stack->component;
    str[0]= str[1] = charcter;
    pushv(&v1,str);
    while(v1 != NULL){
      found = searchv(charcter,&vector);
      p = search(charcter,list);
      if (found && !p->C_visited){
        move(&v1,&vector);
      }else {
        if(!p->C_visited){
          beta = pop(&stack,charcter);
          if (beta != '0'){printf("%c ",beta);}
          p->C_visited = 1;
        }
        charcter = v1->vector1;
        pushv(&v2,popv(&v1));
        p = search(charcter,list);
        p->C_visited=0;
      }
    }
    printf("\n");
  }
  scanf(" %c",&charcter);
  return 0;
}

char pop(pntr** stack, char val) {
  pntr *current =*stack,*previous;
  if (current != NULL){
    if ((*stack)->component == val){
      previous = *stack;
      *stack = (*stack)->nxt;
      free(previous);
      return val;
    }else{
      while(current->nxt){
        if (current->nxt->component== val){
          previous = current->nxt;
          current->nxt = current->nxt->nxt;
          free(previous);
          return val;
        }
        current = current->nxt;
      }
    }
  } 

  return '0';
}
void push(pntr ** stack, char val) {

  pntr * new_node;
  new_node = ( pntr *) malloc(sizeof(pntr));
  new_node->component = val;
  new_node->nxt = *stack;
  *stack = new_node;
}
void  reset(pointer * vect,pntr *list){

  char c;
  pointer *p = vect;
  while (p != NULL) {
    c = p->vector1;
    p->vector1 = p->vector2;     
    p->vector2 = c;
    p = p->nxt;
  }
  pntr *y = list;
  while (y != NULL){
    y->C_visited = 0;
    y = y->nxt;
  }
}
char *popv(pointer **vect){
    
  static char str[3];
  if (*vect != NULL) {  
  str[0] = (*vect)->vector1;
  str[1] = (*vect)->vector2;
  pointer *nxt_node = *vect;
  *vect= (*vect)->nxt;
  free(nxt_node);
  return str;
  }
  str[0]='0';
  str[1]='0';
  return str;  
}
void pushv(pointer ** vect, char Val[3]) {

  pointer * new_node;
  new_node =  (pointer*) malloc(sizeof(pointer));
  new_node->vector1 = Val[0];
  new_node->vector2 = Val[1];
  new_node->nxt = *vect;
  *vect = new_node;
}
void read_list(pntr **list,int num){

  int i;
  *list =(pntr *)malloc(sizeof(pntr));
  printf("component N°= 1\n");
  scanf(" %c",&((*list)->component));
  (*list)->C_visited = 0;
  (*list)->nxt = NULL;
  pntr *y = *list;

  for (i=2 ;i<= num;i++) {
    y->nxt =(pntr *) malloc(sizeof(pntr));
    printf("component N°= %d\n",i);
    scanf(" %c",&(y->nxt->component));
    y->nxt->C_visited = 0;
    y = y->nxt;
    y->nxt=NULL;
  }
}
void read_vect(pointer **vect ,int num){

 int i;
  *vect =(pointer *)malloc(sizeof(pointer));
  printf("vector N°= 1\n");
  scanf(" %c %c",&((*vect)->vector1),&((*vect)->vector2));
  (*vect)->nxt = NULL;
  pointer *y = *vect;

  for (i=2 ;i<= num;i++) {
    y->nxt =(pointer *) malloc(sizeof(pointer));
    printf("vector N°= %d\n", i);
    scanf(" %c %c",&(y->nxt->vector1),&(y->nxt->vector2));
    y = y->nxt;
    y->nxt=NULL;
  }
}   
pntr * search(char c,pntr *list){
  pntr * p = NULL;
  p= list;
  while ((p != NULL) && (p->component != c)) {
    p = p->nxt;
  }
  return p;
}
int searchv(char value,pointer **vect){
  pointer *v = *vect, *vr;
  if (v != NULL){
    if (v->vector1 == value){
      return 1;
    }else{
      while(v->nxt){
        if (v->nxt->vector1 == value){
          char str[3];
          str[0] = value;
          str[1] = v->nxt->vector2;
          vr = v->nxt;
          v->nxt = v->nxt->nxt;
          pushv(vect,str);
          free(vr);
          return 1;
        }
        v = v->nxt;
      }
    }
  } 
  return 0;
}
void delete_list(pntr *vect) {
  pntr  *current = vect, *nxt = vect;
  while (current) {
    nxt = current->nxt;
    free(current);
    current = nxt;
  }
}
void delete_vector(pointer *vect)   {
  pointer  *current = vect,*nxt = vect;
  while (current) {
    nxt = current->nxt;
    free(current);
    current = nxt;
  }
}
void copy(pointer *vect,pointer **vector){
  pointer *w=vect;
  if (w != NULL){
    *vector = (pointer *)malloc(sizeof(pointer));
    (*vector)->vector1 = w->vector1;
    (*vector)->vector2 = w->vector2;
    pointer *y = *vector;
    w = vect;
    while(w->nxt != NULL) {
      y->nxt = (pointer *) malloc(sizeof(pointer));
      y->nxt->vector1 = w->nxt->vector1;
      y->nxt->vector2 = w->nxt->vector2;
      y = y->nxt; 
      w = w->nxt;
      y->nxt = NULL;
    }
  }
}

void move(pointer **v1,pointer **v2){
  p->C_visited = 1;
  pushv(v1,popv(v2));
  charcter = (*v1)->vector2;
}