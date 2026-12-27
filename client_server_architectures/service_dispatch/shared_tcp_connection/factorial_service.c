#include <stdio.h>
#include <stdlib.h>

int fact(int a){
    int prod=1;
    while(a>0){
        prod*=a;
        a--;
    }
    return prod;
}

int main(){
    int a;
    scanf("%d\n", &a);
    printf("Square : %d", fact(a));
    return 0;
}