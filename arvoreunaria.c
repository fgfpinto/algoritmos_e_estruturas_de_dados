#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
    while(tmp != NULL){
        if(tmp->dado == x){
            printf("Numero ''%d'' ja inserido\n",tmp->dado);
            return;
        }
        tmp = tmp->next;
    }

    tmp = *lista;    
    while(tmp->next != NULL){
         
        tmp = tmp->next;
    }

    tmp->next = cria_no(x);
    return;
}

//remove elementos da lista
void remove_elemento(NO **lista, int x){
    NO *tmp = *lista;
    if(tmp->dado == x){
        tmp = tmp->next;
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
    return;
}

//busca na lista;
NO *encontra(NO *lista,int x){
    while(lista->dado != x){
        lista = lista->next;
    }
    return lista;
}

//verifica a quantidade de elementos da lista
int empty(NO *lista){
    int cont = 0;
    while(lista != NULL){
        cont++;
        lista = lista->next;
    }
    return cont;    
}

//imprime a lista 
void imprime(NO **lista){
    NO *list;   
    list = *lista;
    if(list == NULL){
        printf("lista vazia.\n");
        return;
    }
    while(list != NULL){
        printf("%d\n",list->dado);
        list = list->next;                                                               
    }
    
    return;
}

NO *clear_tree(NO *lista){
    while(lista != NULL){
        free(lista);
        lista = lista->next;
    }
    return NULL;
}

int main(){
    int n,j,insert,goaway,count = 0;
    int menu = 0;
    int elementos = 0;
    NO *lista = NULL;
    
    while(menu != 5){
        menup:
        printf("O que quer fazer?\n");
        printf("--------------------------\n");
        printf("1. Inserir;\n2. Remover;\n3. Limpar Árvore;\n4. Imprimir Lista;\n5. Fechar programa;\n");
        printf("--------------------------\n");
        scanf("%d",&menu);
        
        if(menu == 1){
            printf("Insira a quantidade de numeros desejada.\n");
            scanf("%d",&n);
    
            printf("digite os numeros a serem inseridos.\n");
            for(j = 0; j < n; j++){
                scanf("%d",&insert);
                inserir(&lista,insert);
            }

            printf("Operacao bem sucedida, lista abaixo.\n");        
            imprime(&lista);
            elementos = empty(lista);
            printf("Sua lista possui %d elementos.\n",elementos);
        }
        
        if(menu == 2){
            elementos = empty(lista);
            printf("Sua lista possui %d elementos.\n",elementos);

            if(elementos <= 0){
                printf("Sua lista não possui elementos, insira algo antes!\n");
                goto menup;
            }
            if(elementos == 1){
                lista = clear_tree(lista);
                imprime(&lista);
                goto menup;
            }
            printf("Qual elemento deseja remover?\n");
            imprime(&lista);
            scanf("%d",&goaway);
            remove_elemento(&lista,goaway);
            printf("Sua Lista esta assim.\n");
            imprime(&lista);
        }
        
        if(menu == 3){
            lista = clear_tree(lista);
            imprime(&lista);
            if(elementos <= 0){
                printf("Sua lista não possui elementos, insira algo antes!\n");
                goto menup;
            }
        }

        if(menu == 4){
            printf("--------------------------\n");
            imprime(&lista);
            printf("--------------------------\n");         
        }

        if(menu == 5){
            lista = clear_tree(lista);
            imprime(&lista);
            printf("Obrigado por utilizar!\n");
            return 0;
        }
    }
}   