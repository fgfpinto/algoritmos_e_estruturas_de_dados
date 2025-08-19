#include <stdio.h>

int mdc(int d,int n){

    int resto = 0;
    resto = n%d;

    while(resto != 0){
        n = d;
        d = resto;
        resto = n%d;
    }
    return d;
}

int main() {

    unsigned long long int numerodelinhas,n,d,cont = 0;
    int flag = 0;

    while(1){
        flag = 0;
        cont = 0;
        scanf("%llu",&numerodelinhas);
        if(numerodelinhas == 0){
            return 0;
        }
        for(d = 1;d!= 0;d++){
            if(flag == 1){
                break;
            }
            for(n = 0; n <= d;n++){
                if(flag == 1){
                    break;
                }
                if(mdc(d,n) == 1){
                    cont++;
                }
                if(numerodelinhas == cont){
                    printf("%llu/%llu\n",n,d);
                    flag = 1;
                }
            }
        }
    }
    return 0;
}
