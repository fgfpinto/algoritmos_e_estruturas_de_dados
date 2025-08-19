#include <stdio.h>
#include <stdlib.h>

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

//acha o menor elemento da arvore//
node *find_minimum(node *tree){
    if(tree->left == NULL){
        return tree;
    } 
    return find_minimum(tree->left);
}


//remove um elemento da arvore//
node *remove_node(node *r, int c){
    if (r == NULL){
        return r;
    }

    // If the key to be deleted is smaller than the root's key,
    // then it lies in left subtree
    if (c < r->dado) {
        r->left = remove_node(r->left, c);
    }

        // If the key to be deleted is greater than the root's key,
        // then it lies in right subtree
    else if (c > r->dado) {
        r->right = remove_node(r->right, c);
    }
        // if key is same as root's key, then This is the node
        // to be deleted
    else {
        // node with only one child or no child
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

        // node with two children: Get the inorder successor (smallest
        // in the right subtree)
        node* temp = find_minimum(r->right);

        // Copy the inorder successor's content to this node
        r->dado = temp->dado;

        // Delete the inorder successor
        r->right  = remove_node(r->right, temp->dado);
    }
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

int altura_arvore_bin(node *tree){
    int alturaesquerda = 0;
    int alturadireita = 0;

    if(tree == NULL){
        return 0;
    }
  
    alturaesquerda = altura_arvore_bin(((tree)->left));
    alturadireita = altura_arvore_bin(((tree)->right));  
    
     if(alturaesquerda > alturadireita){
        return (alturaesquerda+1);
    }
    else{
        return (alturadireita+1);
    }
    
}


int main(){
    node *tree = NULL;
    int casesoftest;
    int opt;
    int elements;
    int result = 0;
    scanf("%d",&casesoftest);
    while(casesoftest--){
        scanf("%d %d",&opt,&elements);
        
        if(opt == 1){
            tree = insert_node(tree,elements);
        }

        if(opt == 2){
            tree = remove_node(tree,elements);
        }

    }
    result = altura_arvore_bin(tree);
    printf("%d\n",result-1);
  
    return 0;
}