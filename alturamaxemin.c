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

int altura_arvore_bin(node *tree2){
    int alturaesquerda;
    int alturadireita;

    if(tree2 == NULL){
        return 0;
    }
  
    alturadireita = altura_arvore_bin(((tree2)->right));
    alturaesquerda = altura_arvore_bin(((tree2)->left));
  
    if(alturaesquerda > alturadireita){
        return (alturaesquerda+1);
    }
    else{
        return (alturadireita+1);
    }

}

 
void bubble_sort(int *vector,int indice){   
    int j,i;
    int aux;
    for(j = 0; j < indice;j++){
        for(i = 0; i < (indice-1); i++){

            if(vector[i] > vector[i+1]){
                aux = vector[i];
                vector[i] = vector[i+1];
                vector[i+1] = aux;
            }        
        }
    }

    return;
}

node *arruma_essa_caralha(node *tree2,int *vector,int start,int end){
    if(start == end){
        tree2 = insert_node(tree2,vector[start]);
        return tree2;
    }

    if(start > end){
        return tree2;
    }

    int mid = (start + end)/2;
    tree2 = insert_node(tree2,vector[mid]);

    tree2 = arruma_essa_caralha(tree2,vector,start,mid-1);
    tree2 = arruma_essa_caralha(tree2,vector,mid+1,end);

    return tree2;
}

int main(){
    node *tree = NULL;
    node *tree2 = NULL;
    int number,i;
    int find;
    int count = 0,j = 0;
    int vector[1000],indices[1000] = {-1};
 
    while(scanf("%d",&number) != EOF){
        vector[j] = number;
        j++;
    }

    bubble_sort(vector,j);
    for(i = 0; i < j; i++){
        tree = insert_node(tree,vector[i]);
    }

    tree2 = arruma_essa_caralha(tree2,vector,0,j-1);
   
    printf("%d\n",altura_arvore_bin(tree));
    printf("%d\n",altura_arvore_bin(tree2));

    tree = clear_tree(tree);
    tree2 = clear_tree(tree2);
  
    return 0;
}