#include <stdio.h>
#include <stdlib.h>

int cont = 0;
int contador = 0;
     
//struct com os dados//
typedef struct NODE {
    int dado;
    struct NODE *right;
    struct NODE *left;
     
} node;
     
    //cria um nó//
node *create_node(int dado){
    node *tmp;
    tmp = (node*) malloc(sizeof(node));
    tmp->dado = dado;
    tmp->right = NULL;
    tmp->left = NULL;
        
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
     
    //printa a arvore em ordem//
void print_tree_em_ordem(node *tree){
    if(tree == NULL){
        return;
    }
    print_tree_em_ordem(tree->left);
    
    contador++;
    if(contador == cont){
        printf("%d",tree->dado);
    }
    else{
        printf("%d ",tree->dado);
    }

    print_tree_em_ordem(tree->right);
}
     
    //printa a arvore em pos ordem//
void print_tree_pos_ordem(node *tree){
    if(tree == NULL){
        return;
    }
    print_tree_pos_ordem(tree->left);
    print_tree_pos_ordem(tree->right);
    
    contador++;
    if(contador == cont){
        printf("%d",tree->dado);    
    }
    else{ 
        printf("%d ",tree->dado);
    }
}
     
    //printa a arvore em pre ordem//
void print_tree_pre_ordem(node *tree){
    if(tree == NULL){
        return;
    }
    contador++;
    if(contador == cont){
        printf("%d",tree->dado);
    }
    else{
        printf("%d ",tree->dado);
    }
    print_tree_pre_ordem(tree->left);
    print_tree_pre_ordem(tree->right);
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
     
     
int main(){
    node *raiz = NULL;
    int number;
    int casosdeteste1;
    int casosdeteste2;
    int count = 1;
     
    scanf("%d",&casosdeteste1);

    while(casosdeteste1--){
        cont = 0;
        scanf("%d",&casosdeteste2);
        
        while(casosdeteste2--){
            scanf("%d",&number);
            raiz = insert_node(raiz,number);
            cont++;    
        }
        printf("Case %d:\n",count);
        
        contador = 0;
        printf("Pre.: ");
        print_tree_pre_ordem(raiz);
        printf("\n");

        contador = 0;
        printf("In..: ");
        print_tree_em_ordem(raiz);
        printf("\n");

        contador = 0;
        printf("Post: "); 
        print_tree_pos_ordem(raiz);
        printf("\n");
        printf("\n");

        count++;
        raiz = clear_tree(raiz);
        
    }

   return 0;
}