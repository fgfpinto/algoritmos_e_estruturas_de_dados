#include <stdio.h>
#include <math.h>
#include <stdlib.h>

int main(){
    int tamanhodovetor, *vetor,j,flag = 0,cont = 0,x;
    long long int produto=1;

    vetor = &x;
    scanf("%d", &tamanhodovetor);
    produto = 1;
    vetor = (int *) malloc(sizeof(int) * tamanhodovetor);

    for(j = 0;j < tamanhodovetor;j++){
        scanf("%d", &vetor[j]);
        produto *= vetor[j];
    }

    for(j = 1; 1;j++){
        if(pow(j, tamanhodovetor) > produto){
            break;
        }
    }
    for(x = 0;x < tamanhodovetor; x++){
        printf("%d ", j);
    }
    printf("\n");
    return 0;
}
