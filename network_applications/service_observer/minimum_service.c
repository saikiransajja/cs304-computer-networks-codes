#include <stdio.h>
#include <stdlib.h>

int main(){
    int arr[5];
    for(int i=0; i<5; i++){
        scanf("%d", &arr[i]);
    }
    int min=999;
    for(int i=0; i<5; i++){
        if(arr[i]<min)
            min=arr[i];
    }
    printf("The minimum value from the array is : %d", min);
    return 0;
}