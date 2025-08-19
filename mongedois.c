#include <stdio.h>

int main() {
    unsigned long long int casoteste,i;
    unsigned long long int A,B,C,x;
    unsigned long long int k,y;

    A = 0;
    B = 0;
    C = 0;
    k = 0;
    y = 0;
    x = 0;

    scanf("%llu",&casoteste);
    while(casoteste--){
        x = 0;
        scanf("%llu %llu %llu %llu",&A,&B,&C,&k);
        //if(A > 100000 || B > 100000 || C > 100000 || k > 10000000000 || A < 1 || B < 1 || C < 1 || k < 1){
        //    return 0;
       // }
        while(1){
            y = (A*(x*x)) + (B*x) + C;
            if(y >= k){
                printf("%llu",x);
                break;
            }
            else {
                x++;
            }
        }
        if(casoteste > 0){
            printf("\n");
        }
    }
    return 0;
}
