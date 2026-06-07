#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct array{
    int num;
    char c;
}pile;
int find(pile stack[],int n,char cc){
    for (int i=0;i<n && cc!='\0';i++){
        if (stack[i].c==cc && stack[i].num>0 ){
            return i;
        }
    }
    return -1;
}
void add(char list[],int i,char c){
    strcat(list,"x");
    for(int j=strlen(list)-1;j>i;j--){
        list[j]=list[j-1];
    }
    list[i]=c;
}
int search(char list[],char c){
    if (list[0]=='\0'){
        return-1;
    }
    int len = strlen(list);
    while(--len>=0){
        if (list[len]==c){
            for (int i =len;i<strlen(list)-1;i++){
                list[i]=list[i+1];
            }
            list[strlen(list)-1]='\0';
            return len;
        }
    }
    return -1;
}
int check(char list[]){
    if (list[0]!='\0'){
        for(int i=0;i<strlen(list);i++){
            int l=0; 
            int index=i;
            while(list[i]==list[i+1] && i<strlen(list)-1){
                i++;
                l++;
            }
            if (l>1){
                for(int k=0;k<=l;k++){
                    for (int j =index;j<strlen(list)-1;j++){
                        list[j]=list[j+1];
                    }
                    list[strlen(list)-1]='\0';
                } 
                return 1;
            } 
        }
    } 
    return 0;
}    
int c ;
int zuma(char list[],char hand[]){
    c = (strlen(list)-1)/2;
    int bb =1;
    int result=0;
    int stat =search(hand,list[c]);
    while(list[0]!='\0'){
        int b=check(list) ;
        if (b){
            continue;
        }else if (stat!=-1){
            add(list,c,list[c]);
            result++;                    
            c = (strlen(list)-1)/2;
            stat =search(hand,list[c]);
        }else {
            
            if(bb==1){
                if (c>strlen(list)-1){
                    bb=2;
                }
                c++;
            }else if (c>=0 && bb==2){
                if (c==0){
                    bb=3;
                }
                c--;
                
            }else {
                result =0;
                break;
            }
            stat =search(hand,list[c]);
        }
    }
    return result;
} 
int minway(char list[],char hand[]){
    int n= strlen(hand);
    int m= strlen(list);
    int j =0;
    pile stack[n],board[m];
    for (int i=0;i<n;i++){
        stack[i].num=0;
        stack[i].c='\0';
    }
    for (int i=0;i<n;i++){
        int index =find(stack,n,hand[i]);
        if (index != -1){
           stack[index].num++; 
        }else{
            stack[j].num=1;
            stack[j].c=hand[i];
            j++;
        }
    }
    for (int i=0;i<n;i++){
        int b=search(hand,hand[0]);
    }
    for (int i=0;i<m;i++){
        board[i].num=0;
        board[i].c='\0';
    }
    for (int i=0;i<m;i++){
        int index =find(board,m,list[i]);
        if (index != -1){
           board[index].num++; 
        }else{
            board[j].num=1;
            board[j].c=list[i];
            j++;
        }
    }
    for (int i=0;i<m;i++){
        if (board[i].num == 2){
            int index = find(stack,n,board[i].c);
            if (index != -1){
                stack[index].num--;
                add(hand,0,board[i].c);
            }else {return 0;}
        }else if(board[i].num ==1){
            for (int k=0;k<2;k++){
                int index = find(stack,n,board[i].c);
                if (index != -1){
                    stack[index].num--;
                    add(hand,0,board[i].c);
                }else {return 0;}    
            }
        }
    }
    int stat =zuma(list,hand);
    if (stat !=0){
        return stat;
    }else {
        int index =find(stack,n,list[c]);
        if (index != -1){
            stack[index].num--;
            add(hand,0,stack[index].c);
            return minway(list,hand);
        }
    }
    return 0;
}
int main(){
    char list[]="bbarrab";
    char hand[]="brac";
    printf("%d\n%s",minway(list,hand),list);

    return 0;
}
