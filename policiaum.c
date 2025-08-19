#include <stdio.h>
#include <string.h>

char minimundo[1000][1000];
int aux1 = 0;


int prender(int j,int i,int presos,int distancia,int linhas,int colunas) {

    if((minimundo[i][j] == 'L' && minimundo[i][j+distancia] == 'P') ||
       (minimundo[i][j] == 'L' && minimundo[i][j-distancia] == 'P'))
    {

        minimundo[i][j] = 'P';
        aux1 += prender(i-1,j,presos,distancia,linhas,colunas);
        aux1 += prender(i+1,j,presos,distancia,linhas,colunas);
        aux1 += prender(i,j-1,presos,distancia,linhas,colunas);
        aux1 += prender(i,j+1,presos,distancia,linhas,colunas);
        return 1;
    }

    if(i < 0 || i > linhas || j < 0 || j > colunas) {
        return 0;
    }

    minimundo[i][j] = 'P';
    aux1 += prender(i,j-1,presos,distancia,linhas,colunas);
    aux1 += prender(i,j+1,presos,distancia,linhas,colunas);

    return aux1;
}

int main() {

    int casoteste,linhas,colunas;
    int tamanho,distancia;
    int j,i,presos;

    scanf("%d",&casoteste);

    while(casoteste--){
        presos = 0;
        scanf("%d %d",&tamanho,&distancia);
        linhas = tamanho;
        colunas = tamanho;
        for(i = 0; i <= linhas; i++){
            for(j = 0; j <= colunas; j++){
                scanf("%c",&minimundo[i][j]);
            }
        }

        for(i = 0; i <= linhas; i++){
            for(j = 0; j <= colunas; j++){
                if(prender(j,i,presos,distancia,linhas,colunas) > 0){
                    presos++;
                }
            }
        }

        printf("%d\n",presos);
    }
    return 0;
}
