#include <stdio.h>
#include <string.h>

char tabuleiro[110][110];


int calculadora(int i,int j,int l,int c){
    int aux1 = 0;

    if(tabuleiro[i][j] == '#'){

        tabuleiro[i][j] = '.';
        aux1 += calculadora(i-1,j,l,c);
        aux1 += calculadora(i+1,j,l,c);
        aux1 += calculadora(i,j-1,l,c);
        aux1 += calculadora(i,j+1,l,c);
        return -99999;

    }
    if(i < 0 || i >= l || j < 0 || j >=c) {
        return 1;
    }

    if(tabuleiro[i][j] == '.'){
        return 1;
    }

    tabuleiro[i][j] = '.';


    aux1 += calculadora(i-1,j,l,c);
    aux1 += calculadora(i+1,j,l,c);
    aux1 += calculadora(i,j-1,l,c);
    aux1 += calculadora(i,j+1,l,c);

    return aux1;
}

int main(){

    int l,c,jogadas;
    int x,y,i,j,barco = 0;


    scanf("%d %d",&l,&c);

    for(i = 0; i < l; i++){
        for(j = 0; j < c; j++) {
            scanf(" %c",&tabuleiro[i][j]);
        }
    }
    scanf("%d",&jogadas);

    for(i = 0; i < jogadas; i++){
        scanf("%d %d",&x,&y);
        if(tabuleiro[x-1][y-1] == '#'){
            tabuleiro[x-1][y-1] = 's';
        }
    }

/*    for(i = 0; i < l; i++){
        for(j = 0; j < c; j++) {
            printf("%c\n",tabuleiro[i][j]);
        }
    } */
    for(i = 0; i < l; i++){
        for(j = 0; j < c; j++) {
            if(tabuleiro[i][j] == 's'){
                if(calculadora(i,j,l,c) >= 0)
                    barco++;
            }

        }
    }

    printf("%d\n",barco);
    return 0;
}
