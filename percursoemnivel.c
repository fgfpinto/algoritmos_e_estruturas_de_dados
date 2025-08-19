#include <stdio.h>
#include <stdlib.h>

//struct com os dados//
typedef struct NODE {
    int dado;
    struct NODE *right;
    struct NODE *left;

} node;

 
typedef struct File {
    node *element;
    struct File *next;
} file;



//cria um nó//
node *create_node(int dado){
    node *tmp;
    tmp = (node*) malloc(sizeof(node));
    tmp->dado = dado;
    tmp->right = NULL;
    tmp->left = NULL;
    
    return tmp;
}

file *create_no(node *element){
    file *tmp;
    tmp = (file*) malloc(sizeof(file));
    tmp->element = element;
    tmp->next = NULL;
    
    return tmp;
}

//insere um elemento na arvore//
node *insert_node(node *tree, int dado){
    if(tree == NULL){
        return create_node(dado);
    }
    if(dado > tree->dado){
        tree->right = insert_node(tree->right,dado);
    }
    if(dado < tree->dado){
        tree->left = insert_node(tree->left,dado);
    }
    
    return tree;
}

file *insert(file *fila, node *element){
    if(fila == NULL){
        return create_no(element);
    }
    fila->next = insert(fila->next,element);
 
    return fila;
}
 

//acha o menor elemento da arvore//
node *find_minimum(node *tree){
    if(tree->left == NULL){
        return tree;
    } 
    return find_minimum(tree->left);
}

file *remove_no(file *fila){
    file *tmp;
    tmp = fila->next;
    free(fila);
    return tmp;
}

//remove um elemento da arvore//
node *remove_node(node *tree, int x){
    if(tree == NULL){
        return NULL;
    }

    //primeiro caso de remoção - START //
    if(tree->dado < x){
        tree->left = remove_node(tree->left, x);
    } 
    else if(tree->dado > x){
        tree->right = remove_node(tree->right, x);
    }
    //primeiro caso de remoção - END//

    //primeiro caso de remoção - START//
    else{
        //primeiro caso de remoção - caso os dois filhos sejam nulos - FOLHAS - START//
        if(tree->left == NULL && tree->right == NULL){
            free(tree);
            return NULL;
        }
        //primeiro caso de remoção - caso os dois filhos sejam nulos- FOLHAS - END//

        //segundo caso de remoção - caso o filho esquerdo exista e o filho direito seja nulo - START//
        else if(tree->left != NULL && tree->right == NULL){
            node *tmp = tree->left;
            free(tree);
            return tmp;
        }
        //segundo caso de remoção - caso o filho esquerdo exista e o filho direito seja nulo - END//
        
        //segundo caso de remoção - caso o filho esquerdo seja nulo e o filho direito exista - START//
        else if(tree->right != NULL && tree->left == NULL){
            node *tmp = tree->right;
            free(tree);
            return tmp;
        }
        //segundo caso de remoção - caso o filho esquerdo seja nulo e o filho direito exista - END//

        //terceiro caso de remoção - caso que remove um elemento que tem 2 filhos - START //
        else{
            node *tmp = tree->right;
            node *dad = NULL;
            while(tmp->left != NULL){
                dad = tmp;
                tmp = tmp->left;
            } 
            dad->left = tmp->right;
            tree->dado = dad->dado;
            free(dad);
            return tree;
        }
        //terceiro caso de remoção - caso que remove um elemento que tem 2 filhos - END//
    }
}

//printa a arvore em ordem//
void print_tree_em_ordem(node *tree){
    if(tree == NULL){
        return;
    }
    print_tree_em_ordem(tree->left);
    printf("%d ",tree->dado);
    print_tree_em_ordem(tree->right);
}

//printa a arvore em pos ordem//
void print_tree_pos_ordem(node *tree){
    if(tree == NULL){
        return;
    }
    print_tree_pos_ordem(tree->left);
    print_tree_pos_ordem(tree->right);
    printf("%d ",tree->dado);
}

//printa a arvore em pre ordem//
void print_tree_pre_ordem(node *tree){
    if(tree == NULL){
        return;
    }
    printf("%d ",tree->dado);
    print_tree_pre_ordem(tree->left);
    print_tree_pre_ordem(tree->right);
}


//procura o elemento na arvore e retorna a posição do elemento//
node *search_in_tree(node *tree,int elementoprocurado){
    if(tree == NULL){
        return NULL;
    }
    if(elementoprocurado < tree->dado){
        return search_in_tree(tree->left,elementoprocurado);
    }

    if(elementoprocurado > tree->dado){
        return search_in_tree(tree->right,elementoprocurado);
    }

    if(elementoprocurado == tree->dado){
        return tree;
    }
}


//procura o elemento na arvore e diz se ele está presente(retorna 1) ou não(retorna 0)//
int search_in_tree_bin(node *tree,int elementoprocurado){
    if(tree == NULL){
        return 0;
    }
    if(elementoprocurado < tree->dado){
        return search_in_tree_bin(tree->left,elementoprocurado);
    }

    if(elementoprocurado > tree->dado){
        return search_in_tree_bin(tree->right,elementoprocurado);
    }

    if(elementoprocurado == tree->dado){
        return 1;
    }
}

node *clear_tree(node *tree){
    if(tree == NULL){
        return NULL;
    }
    clear_tree(tree->right);
    clear_tree(tree->left);
    free(tree);
    return NULL;
}

int empty(file *fila){
    if(fila == NULL){
        return 1;
    }
    return 0;
}
 
node *top_element(file *fila){
    return fila->element;
}


 
int main(){
    node *tree = NULL;
    node *tmptree = NULL;
    file *fila = NULL;
    
    int elements;
    
    while(scanf("%d",&elements) != EOF){
        tree = insert_node(tree,elements);
    }

    fila = insert(fila,tree);
    while(empty(fila) == 0){
        tmptree = top_element(fila);
        if(tmptree->left != NULL){
            fila = insert(fila,tmptree->left);
        }
        if(tmptree->right != NULL){
            fila = insert(fila,tmptree->right);
        }
        
        printf("%d ",tmptree->dado);
        fila = remove_no(fila);
    
    }
    printf("\n");
    return 0;
}
