#include <stdio.h>
#include <stdlib.h>

typedef struct no{
    int dado;
    struct no *next;
} NO;

NO *cria_no(int x){
    NO *novo;
    novo = (NO*) malloc(sizeof(NO));
    novo->dado = x;
    novo->next = NULL;
    return novo;
}

void remove_elemento(NO **lista, int x){
    NO *tmp = *lista;
    if(tmp->dado == x){
        tmp->next = tmp->next->next;
        free(*lista;)
        *lista = tmp;
        return;
    }
    while(lista->next->dado != x){
        tmp = tmp->next;
    }
    NO *aux = tmp->next;
    free(aux);
    tmp->next = tmp->next->next;
}

void insere_apos(NO *lista, int p, int e){
    NO *tmp = encontra(e); 
    NO *tmp1 = cria_no(p);
    tmp1->next = tmp->next;
    tmp->next = tmp1;
}


NO *encontra(NO *lista, int x){
    while(lsta->dado != x){
        lista = lista->next;
    }
    return lista;        
}

int quantos(NO *lista, int i, int k){
    int count = 0;
    while(lista->dado != i || lista->dado != j){
        lista = lista->next;
    }
    lista = lista->next;
    while(lista->dado != i || lista->dado != j){
     count++;
    }
    return count;
}






int main(){
    int n,j,x;
    NO *lista = NULL;
    scanf("%d",&n);
    for(j = 0; j < n; j++){
        scanf("%d",&x);
        inserir(&lista,x);
    }
    imprime(lista);
}