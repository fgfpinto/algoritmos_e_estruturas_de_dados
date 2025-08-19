#include <stdio.h>
 
int main() {
 
    int lanchonetes;
    int preco[1000];
    int diaspracompra;
    int moedas;
    int i,cont;
 
    scanf("%d",&lanchonetes);
    for (i = 0; i < lanchonetes ; ++i){
        scanf("%d",&preco[i]);
    }
    
    scanf("%d",&diaspracompra);
    
    while(diaspracompra--){
        cont = 0;
        scanf("%d",&moedas);
        
        for (i = 0; i < lanchonetes; i++){
            if(moedas >= preco[i]) {
                cont++;
            }
        }
        printf("%d\n",cont);
    }
 
    return 0;
}