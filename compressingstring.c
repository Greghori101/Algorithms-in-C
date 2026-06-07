#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct array{
    int num;
    char c;
    struct array *next;
}pile;

int find(pile **stack,char cc){
    pile *p=*stack;
    if(p!=NULL){
        if (p->c==cc && p->num>0) return 1;
        while(p->next){
            if (p->next->c==cc && p->next->num>0 ){
                pile *var=p->next;
                p->next=p->next->next;
                var->next=*stack;
                *stack=var;
                return 1;
            }
            p=p->next;
        }
    }
    return 0;
}
void push(pile **stack,char list[]){
    for (int i=0;i<strlen(list);i++){
        int b =find(stack,list[i]);
        if (b==1){
           (*stack)->num++; 
        }else if(*stack==NULL){
            *stack=malloc(sizeof(pile));
            (*stack)->num=1;
            (*stack)->c=list[i];
            (*stack)->next=NULL;
        }else{
            pile * p=*stack;
            while(p->next){
                p=p->next;    
            }
            p->next=malloc(sizeof(pile));
            p->next->num=1;
            p->next->c=list[i];
            p->next->next=NULL;
        }
    }
}
void add(char list[],int *index,int c){
    char str[10];
    itoa(c,str,10);
    int i=*index;
    *index+=strlen(str);
    if (list[0]=='\0') {
        strcat(list,str);
        return;
    }
    char s[strlen(list)-i];
    for (int j=0;j<strlen(s);j++){
        s[j]=list[j+i];
    }
    for(int j=strlen(list)-1;j>=i;j--){
        list[j]='\0';
    }
    strcat(list,str);
    strcat(list,s);
}
void compress(char list[]){ 
    int len = strlen(list); 
    char str[len];
    for (int i=len-1;i>=0;i--){
        str[i]=list[i];
        list[i]='\0';
    }
    int j=0;
    for (int i = 0; i < len; i++) { 
        int count = 1; 
        while (i < len - 1 && str[i] == str[i + 1]) { 
            count++; 
            i++; 
        }
        if (count == 1){
          list[j]=str[i];
          j++;
        }else{
          list[j]=str[i];
          j++;
          add(list,&j,count);
        }
    } 
} 
void searchmin(pile *stack,char list[]){
    int min=strlen(list);
    char target=list[0];
    while(stack){
        if (min>stack->num){
            min = stack->num;
            target = stack->c;
        }
        stack=stack->next;
    }
    if (list[0]=='\0') return;
    int len = strlen(list);
    while(--len>=0){
        if (list[len]==target){
            for (int i =len;i<strlen(list)-1;i++){
                list[i]=list[i+1];
            }
            list[strlen(list)-1]='\0';
            break;
        }
    }
}
void delete(char list[]){
    pile *stack=NULL;//initializing the pointer is important;
    push(&stack,list);
    searchmin(stack,list);
}
int updateString(char list[],int k){
    for (int i=0;i<k;i++){
        delete(list);
    }
    int b=1;
    compress(list);
    return strlen(list);
}
int main(){
    char list[]="aaaerr";
    printf("%d",updateString(list,3));
}