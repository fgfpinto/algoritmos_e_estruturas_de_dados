#include <stdio.h>
#include <string.h>

int aux[510][510];
char tabuleiro[510][510];

int saifora(int tamanho, int i, int j){

    if(i < 0 || i >= tamanho || j < 0 || j >= tamanho){
        return 0;
    }
    if(aux[i][j] == 1){
        return 1;
    }
    aux[i][j] = 1;

    if(tabuleiro[i][j] == '>'){
        j++;
    }
    else if(tabuleiro[i][j] == '<'){
        j--;
    }
    else if (tabuleiro[i][j] == 'V'){
        i++;
    }
    else if (tabuleiro[i][j] == 'A'){
        i--;
    }

    return saifora(tamanho,i,j);
}

int main() {
    int tamanho,i,j,casaseg = 0;

    scanf("%d",&tamanho);

    if(tamanho < 1 || tamanho > 500){
        return 0;
    }
    for(i = 0; i < tamanho; i++){
        for(j = 0; j < tamanho; j++){
            scanf(" %c",&tabuleiro[i][j]);
        }

    }

    for(i = 0; i < tamanho; i++){
        for(j = 0; j < tamanho; j++){
            memset(aux,0,sizeof(aux));
            casaseg += saifora(tamanho,i,j);

        }

    }
    printf("%d\n",casaseg);

    return 0;
}
