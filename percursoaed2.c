#include <stdio.h>
#include <stdlib.h>

int contador = 0;
int cont = 0;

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
//fila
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
    int casosdeteste1,casosdeteste2;
    int count = 1;

    scanf("%d",&casosdeteste1);
    while(casosdeteste1--){
        scanf("%d",&casosdeteste2);
        printf("Case %d:\n",count);
        while(casosdeteste2--){
            
            scanf("%d",&elements);
            tree = insert_node(tree,elements);
            contador++;            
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
            cont++;
            if(cont == contador){
                printf("%d",tmptree->dado);
            } else{
                printf("%d ",tmptree->dado);    
            }
                fila = remove_no(fila);
            }
        
        printf("\n");
        printf("\n");
        count++;
        tree = clear_tree(tree);
    }
    return 0;
}