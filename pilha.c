//PILHA
#include <stdio.h>
#include <stdlib.h>

typedef struct List {
    int valor;
    struct List *next;
} list;

//cria nó
 list *create_node(int parametroinserido){
     list *pinto;
     pinto = (list*) malloc(sizeof(list));
     pinto->valor = parametroinserido;
     pinto->next = NULL;
     return pinto;
 }
//inserção no topo
list *insert(list *lista, int parametroinserido){
    list *tmp;
    tmp = create_node(parametroinserido);
    tmp->next = lista;
    return tmp;
}   

//remoção no topo
list *remove_node(list *lista){
    list *tmp;
   
    tmp = lista->next; 
    free(lista);
    return tmp;
}


//verificação se está vazia
int empty(list *lista){
    if(lista == NULL){
        return 1;
    }
    return 0;
}

//retorna o topo da pilha
int top(list *lista){
    return lista->valor;
}

int main(){
    int parametroinserido;
    list *lista = NULL;

    for(int j = 0; j < 10; j++){
        parametroinserido = j+1;
        lista = insert(lista,parametroinserido);
    }
    
    /*

    parte mutável do código
    */
    while(empty(lista) == 0){
        printf("%d\n",top(lista));
        lista = remove_node(lista);
    }
    return 0;
}