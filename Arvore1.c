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

//remove um elemento da arvore
node *remove_node(node *r){
    if (r == NULL){
        return r;
    }

    
        //no com um ou sem nenhum filho
        if (r->left == NULL) {
            node* temp = r->right;
            free(r);
            return temp;
        }
        else if (r->right == NULL) {
            node* temp = r->left;
            free(r);
            return temp;
        }


        //no com dois filhos: pegue o sucessor em ordem, menor da subarvore direita
        node* temp = find_minimum(r->right);

        //copia o sucessor em ordem pra esse nó
        r->dado = temp->dado;

        //remove o nó sucessor
        r->right  = remove_node(r->right);
    
    return r;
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
        
         while(tmptree!=NULL && tmptree->dado % 2 == 0){
             tmptree = remove_node(tmptree);
         }
        if(tmptree!=NULL && tmptree->left != NULL){
            fila = insert(fila,tmptree->left);
        }
        if( tmptree!=NULL && tmptree->right != NULL){
            fila = insert(fila,tmptree->right);
        }
        if( tmptree!=NULL)
             printf("%d\n",tmptree->dado);
        fila = remove_no(fila);
    }
    return 0;
}