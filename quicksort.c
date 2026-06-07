#include <stdio.h>
#include <stdlib.h>

/*
 *int  cmp (const void* a,const void* b){
 *    return *(int*) a - *(int*)b;
 *}
 *int main(){
 *    int a[10]={9,1,4,3,5,8,2,6,7,0};
 *    qsort(a,10,sizeof(int),cmp);
 *    for(int i=0 ;i<10;i++){
 *        printf("%d ",a[i]);
 *    }
 *    return 0;
 *}
 */

/*take the first elment as pivot;
void quicksort(int a[],int l,int h){
    int pivot=l;
    if (l>=h){
        return;
    }
    int i=pivot+1;
    while(i<=h){
        if(a[pivot]>=a[i]){
            int c=a[pivot];
            a[pivot]=a[i];
            a[i]=a[pivot+1];
            a[pivot+1]=c;
            pivot++;
        }
        i++;
    }
    quicksort(a,l,pivot-1);
    quicksort(a,pivot+1,h);
}*/
/*
//take the last elment as pivot;
void swap(int *a, int *b){
    int c =*a;
    *a=*b;
    *b=c;
}
void quicksort(int a[],int l,int h){
    int pivot=h;
    if (l>h){
        return;
    }
    int i=l-1;
    int j=l;
    while(j<h){
        if(a[pivot]>=a[j]){
            i++;
            swap(&a[i],&a[j]);
        }
        j++;
    }
    i++;
    swap(&a[i],&a[pivot]);
    quicksort(a,l,i-1);
    quicksort(a,i+1,h);
}*/
void quicksort(int a[],int l,int h){
    int pivot=(l+h)/2;
    if (l>=h){
        return;
    }
    int i=l;
    while(i<=h && pivot >=l && pivot <=h){
        if(i<pivot && a[i]>a[pivot]){
            int c=a[pivot];
            a[pivot]=a[i];
            a[i]=a[pivot-1];
            a[pivot-1]=c;
            pivot--;
            continue;
        }else if (i>pivot && a[i]<a[pivot]){
            int c=a[pivot];
            a[pivot]=a[i];
            a[i]=a[pivot+1];
            a[pivot+1]=c;
            pivot++;
        }
        i++;
    }
    quicksort(a,l,pivot-1);
    quicksort(a,pivot+1,h);
}
int main(){
    int a[10]={9,1,5,3,8,0,2,6,7,4};
    quicksort(a,0,9);
    for(int k=0 ;k<10;k++){
        printf("%d ",a[k]);
    }
    return 0;
}