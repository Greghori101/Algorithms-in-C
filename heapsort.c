#include <stdio.h>
#include <stdlib.h>
void swap(int a[],int i,int j){
    int c=a[i];
    a[i] =a[j];
    a[j] =c;
}
void maxheap(int a[],int n){
    int i=1;
    while (i<=n){
        int j=i;
        while(j>1){
            if(a[j-1]>a[j/2-1]){
                swap(a,j-1,j/2-1);
                j/=2;
            }else break;
        }
        i++;
    }
}
void delete(int a[],int h){
    swap(a,0,h-1);
    maxheap(a,h-1);
}
void heapsort(int a[],int n){
    maxheap(a,n);
    for(int k=0;k<n;k++){
        delete(a,n-k);
    }
}

int main(){
    int a[10]={9,1,5,3,4,8,2,6,7,0};
    heapsort(a,10);
    for(int k=0 ;k<10;k++){
        printf("%d ",a[k]);
    }
    return 0;
}