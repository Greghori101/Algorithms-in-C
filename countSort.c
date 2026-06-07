#include <stdio.h>
#include <stdlib.h> 
typedef struct object{
    int num;
    int passed;
}list;
int search(list b[],int n,int i,int pass){
    for (int j=0;j<n;j++){
        if ((b[j].num/pass)%10 == i && b[j].passed==0){
            b[j].passed =1;
            return b[j].num;
        }
    }
    return -1;
} 
int min(int a[],int n){
    int min = a[0];
    for (int i=1;i<n;i++){
        if (min>a[i]){
            min = a[i];
        }
    }
    return min;
}
int max(int a[],int n){
    int max = a[0];
    for (int i=1;i<n;i++){
        if (max<a[i]){
            max = a[i];
        }
    }
    return max;
}
void count(int a[],int n,int pass){
    int count[10];
    int index=0;
    list b[n];
    for (int i=0;i<10;i++){
        count[i]=0;
    }
    for (int i=0;i<n;i++){
        count[(a[i]/pass)%10]++;
        b[i].num=a[i];
        b[i].passed=0;
    }
    for (int i=0;i<10;i++){
        for(int j=1;j<=count[i];j++){
            a[index]=search(b,n,i,pass);
            index++;   
        }
    }
}
void radix(int a[],int n){
    int MIN=min(a,n);
    for (int i=0;i<n;i++){
        a[i]-=MIN;
    }
    int m = max(a,n);
    for (int pass=1;pass<=m;pass*=10){
        count(a,n,pass);
    }
    for (int i=0;i<n;i++){
        a[i]+=MIN;
    }
}
int main(){
    int a[10]={9,1,4,3,5,8,2,6,7,0};
    radix(a,10);
    for(int i=0 ;i<10;i++){
        printf("%d ",a[i]);
    }
    return 0;
}