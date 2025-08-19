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
//insere por prioridade máxima, se trocar o > por < é uma fila de prioridade minima
list *insert(list *lista, int parametroinserido){
    if(lista == NULL){
        return create_node(parametroinserido);
    }
    if(parametroinserido > lista->valor){
        list *temp;
        temp = create_node(parametroinserido);
        temp->next = lista;
        return temp;
    }

    lista->next = insert(lista->next,parametroinserido);
    
    return lista;
}   

//remove do começo
list *remove_node(list *lista){
    list *tmp;
   
    tmp = lista->next; 
    return tmp;
}


//verificação se a fila está vazia
int empty(list *lista){
    if(lista == NULL){
        return 1;
    }
    return 0;
}

//retorna o começo da fila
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