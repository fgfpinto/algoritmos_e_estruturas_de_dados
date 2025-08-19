#include <stdio.h>
#include <stdlib.h>

//struct com os dados
typedef struct NODE {
    int dado;
    struct NODE *right;
    struct NODE *left;

} node;

//cria um nó
node *create_node(int dado){
    node *tmp;
    tmp = (node*) malloc(sizeof(node));
    tmp->dado = dado;
    tmp->right = NULL;
    tmp->left = NULL;
    
    return tmp;
}

//insere um elemento na arvore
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

//remove um elemento da arvore
node *remove_node(node *tree, int x){
    if(tree == NULL){
        return NULL;
    }
 
    if(tree->dado < x){
        tree->left = remove_node(tree->left, x);
    } 
    else if(tree->dado > x){
        tree->right = remove_node(tree->right, x);
    }
 
    else{
        if(tree->left == NULL && tree->right == NULL){
            free(tree);
            return NULL;
        }
        else if(tree->left != NULL && tree->right == NULL){
            node *tmp = tree->left;
            free(tree);
            return tmp;
        }
 
        else if(tree->right != NULL && tree->left == NULL){
            node *tmp = tree->right;
            free(tree);
            return tmp;
        }
 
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
    }
}

//printa a arvore em ordem
void print_tree_em_ordem(node *tree){
    if(tree == NULL){
        return;
    }
    print_tree_em_ordem(tree->left);
    printf("%d\n",tree->dado);
    print_tree_em_ordem(tree->right);
}

//printa a arvore em pos ordem
void print_tree_pos_ordem(node *tree){
    if(tree == NULL){
        return;
    }
    print_tree_pos_ordem(tree->left);
    print_tree_pos_ordem(tree->right);
    printf("%d\n",tree->dado);
}

//printa a arvore em pre ordem
void print_tree_pre_ordem(node *tree){
    if(tree == NULL){
        return;
    }
    printf("%d\n",tree->dado);
    print_tree_pre_ordem(tree->left);
    print_tree_pre_ordem(tree->right);
}

int contador = 0;
int plus_leaf(node *tree){
	if(tree == NULL){
        return 0;
    }

    if(tree->right == NULL && tree->left == NULL){
    	printf("%d\n",tree->dado);
    	contador++;
    }

    plus_leaf(tree->left); 
    plus_leaf(tree->right);

    return contador;
} 

int main(){
    node *tree = NULL;
    int elements,cont;
    cont = 0;
    //Para inserir coloque os números em um arquivo e execute com "./ex <arquivo", sendo arquivo o arquivo contendo os numeros para inserção;
    while(scanf("%d",&elements) != EOF){
        tree = insert_node(tree,elements);
    }
    //print_tree_em_ordem(tree);
    cont = plus_leaf(tree);
    printf("total de nos folha: %d\n",cont);

    return 0;
}