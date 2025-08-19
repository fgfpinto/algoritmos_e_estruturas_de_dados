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
 
void inserir(NO **lista, int x){
    NO *tmp = *lista;
    
    if(tmp == NULL){
        *lista = cria_no(x);
        return;
    }
    while(tmp->next != NULL){
        tmp = tmp->next;
    }
    tmp->next = cria_no(x);
}
 
NO *remove_elemento(NO *lista, int x){
    NO *tmp = NULL;
    if(lista->dado == x){
        tmp = lista->next;
        free(lista);
        return tmp;
    }
   lista->next = remove_elemento(lista->next,x);
   return lista;
}
 
NO *encontra(NO *lista, int x){
    while(lista->dado != x){
        lista = lista->next;
    }
    return lista;        
}
 
int retorna_valor(NO *lista){
    return lista->dado;
}
 
 
 
int main(){
    NO *lista = NULL, *tmp = NULL;
    int sizeofqueue,outofqueue;
    int elements,elementsout;
    int count;
    
    scanf("%d",&sizeofqueue);
    for(count = 0; count < sizeofqueue; count++){
        scanf("%d",&elements);
        inserir(&lista,elements);
    }
    
    scanf("%d",&outofqueue);
    for(count = 0; count < outofqueue; count++){
        scanf("%d",&elementsout);
        lista = remove_elemento(lista,elementsout);
    }
 
    for(tmp = lista; tmp != NULL; tmp = tmp->next){
        printf("%d ",tmp->dado);
    }
    puts("");
    return 0;
}