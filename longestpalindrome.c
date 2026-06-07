#include <stdio.h>
#include <string.h>
#include <stdlib.h>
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
int longestPalindrome(char * s){
    int len=0;
    pile *stack=NULL;
    push(&stack,s);
    pile *p=stack;
    while (p){
        len+=(p->num)-((p->num)%2);
        p=p->next;
    }
    if (len<strlen(s)) len++;
    return len;
}
int main(int argc,char *argv[]){
    char *s ="aaaaaaaaaacceeeeiiiiiiiillmmmmnnnnnnoouurrrrssssttttzzed";
    printf("%d",longestPalindrome(s));
}