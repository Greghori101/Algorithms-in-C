#include <stdio.h>
#include <stdlib.h>

int botelesDrinked(int boteles,int exchange){
    int drinked =boteles;
    int d = boteles;
    int r =d;
    if (exchange == 1){//Butter Overflow: infinite loop
        printf("+oo\n");
        return -1;
    }
    else if(exchange == 0){//segmentation fault, core dumped
        printf("Error, Deviding by zero!\n");
        return -1;
    }
    while(d>=exchange){
        d /= exchange;
        drinked += d;
        
        d += r % exchange;
        r=d;
    }
    return drinked;
}
int main(){ 
    int m,n;
    scanf(" %d \n %d",&m,&n);
    int stat = botelesDrinked(m,n);
    if (stat != -1){
        printf("%d",stat);
    }
    
}











