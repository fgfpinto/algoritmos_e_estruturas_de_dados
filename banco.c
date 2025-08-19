#include <stdio.h>

int j;

int dinheiro(int vet[],int notas[], int n, int j ){
    if(n == 0){
        return 1;
    }

    if(j > 5){
        return 0;
    }

    if(n < 0) {
        return 0;
    }

    int i,x = 0;

    for(i = 0; i <= vet[j]; i++) {

        x += dinheiro(vet,notas, n-notas[j]*i,j+1);

    }

    return x;
}

int main() {
    int vet[6],i,n;
    int notas[6] = {2,5,10,20,50,100};

    scanf("%d", &n);

    for(i = 0;i < 6;i++){
        scanf("%d",&vet[i]);
    }

    printf("%d\n", dinheiro(vet,notas,n,j));

    return 0;
}
