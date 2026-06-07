#include <stdio.h>
#include <stdlib.h>
//Advenced binary search;
int Binary(int a[],int numberOfValues ,int value);
int binarySearch(int a[],int l,int h ,int value);//by recursion

int main(){
    int a[10] ={2,4,5,6,8,9,12,17,21,20};
    printf("%d\n",Binary(a,10,17));
    printf("%d\n",binarySearch(a,0,9,4));
    return 0; 
}

int Binary(int a[],int numberOfValues  ,int value){
    int l=0,h=numberOfValues-1,mid;
    while(l <= h){
        mid = (l+h)/2;
        if (a[mid] == value){
            return mid;
        }
        if (a[l] == value){
            return l;
        }
        if (a[h] == value){
            return h;
        }
        if (a[mid] < value){
            l = mid +1;
        }else{
            h = mid -1;
        }
    }
    return -1;
}
int binarySearch(int a[],int l, int h ,int value){
    int mid = (l + h)/2;
    if (a[mid] == value){
        return mid;
    }
    if (a[l] == value){
        return l;
    }
    if (a[h] == value){
        return h;
    }
    if (l == h && a[l] != value){
        return -1;
    }
    if (l>h){
        return -1;
    }
    if (a[mid] < value){
        return binarySearch(a,mid++,h,value);
    }else{
        return binarySearch(a,l,mid--,value);    
    }
}


