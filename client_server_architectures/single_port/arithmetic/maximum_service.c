#include <stdio.h>
#include <stdlib.h>

int main(){
    int arr[5];
    for(int i=0; i<5; i++){
        scanf("%d", &arr[i]);
    }
    int max=-999;
    for(int i=0; i<5; i++){
        if(arr[i]>max)
            max=arr[i];
    }
    printf("The maximum value from the array is : %d", max);
    return 0;
}