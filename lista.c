#include <stdio.h>
#include <stdlib.h>

typedef struct no{
    int dado;
    struct no *next;
} NO;


//cria
NO *cria_no(int x){
    NO *novo;
    novo = (NO*) malloc(sizeof(NO));
    novo->dado = x;
    novo->next = NULL;
    return novo;
}


//insere no final
void inserir(NO **lista, int x){
    NO *tmp = *lista;
    if(tmp == NULL){
        *lista = cria_no(x);
        return;
    } 
    while(tmp->next != NULL){
        tmp = tmp->next;
    }
}


//remove
void remove_elemento(NO **lista, int x){
    NO *tmp = *lista;
    if(tmp->dado == x){
        tmp->next = tmp->next->next;
        free(*lista);
        *lista = tmp;
        return;
    }
    while(tmp->next->dado != x){
        tmp = tmp->next;
    }
    NO *aux = tmp->next;
    free(aux);
    tmp->next = tmp->next->next;
}

//encontra
NO *encontra(NO *lista, int x){
    while(lista->dado != x){
        lista = lista->next;
    }
    return lista;        
}

//imprime
void imprime(NO *lista){
    while(lista != NULL){
        printf("%d\n",lista->dado);
        lista = lista->next;                                                               
    }
}
//insere em um ponto especifico da lista
void insere_apos(NO *lista, int p, int e){
    NO *tmp = encontra(lista,e); 
    NO *tmp1 = cria_no(p);
    tmp1->next = tmp->next;
    tmp->next = tmp1;
}

int quantos(NO *lista, int i, int k){
    int count = 0;
    while(lista->dado != i || lista->dado != k){
        lista = lista->next;
    }
    lista = lista->next;
    while(lista->dado != i || lista->dado != k){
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