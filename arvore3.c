#include <stdio.h>
#include <stdlib.h>
#include <time.h>

//struct com os dados ABB
typedef struct NODE {
    int dado;
    struct NODE *right;
    struct NODE *left;
} node;

// struct com os dado AB
typedef struct PUDIM{
    int dado;
    struct PUDIM *right;
    struct PUDIM *left;
//    int print;
} pudim;

// cria um nó pra AB
pudim *create_nnode(int dado){
 	pudim *tmp;
    tmp = (pudim*) malloc(sizeof(pudim));
    tmp->dado = dado;
    tmp->right = NULL;
    tmp->left = NULL;
  //  tmp->print = 0;
    return tmp;
}
    
//cria um nó pra ABB
node *create_node(int dado){
    node *tmp;
    tmp = (node*) malloc(sizeof(node));
    tmp->dado = dado;
    tmp->right = NULL;
    tmp->left = NULL;
    
    return tmp;
}
// insere um elemente na ARVORE BINARIA
pudim *insert_nnode(pudim *treeb, int dado){
    if(treeb == NULL){
        return create_nnode(dado);
    }
    if(rand() % 2 == 0 /*&& treeb->print == 0*/ ){
        treeb->right = insert_nnode(treeb->right,dado);
    //	treeb->print = 1;
    }
    if(rand() % 2 != 0 /*&& treeb->print == 0*/){
        treeb->left = insert_nnode(treeb->left, dado);
    //	treeb->print = 1;
    }
    return treeb;
}

//insere um elemento na ARVORE BINARIA DE BUSCA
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

//acha o menor elemento da arvore
node *find_minimum(node *tree){
    if(tree->left == NULL){
        return tree;
    } 
    return find_minimum(tree->left);
}

//remove um elemento da arvore
node *remove_node(node *r, int c){
    if (r == NULL){
        return r;
    }
    if (c < r->dado) {
        r->left = remove_node(r->left, c);
    }
    else if (c > r->dado) {
        r->right = remove_node(r->right, c);
    }
    else {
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
        node* temp = find_minimum(r->right);
        r->dado = temp->dado;
        r->right  = remove_node(r->right, temp->dado);
    }
    return r;
}

//printa a arvore em ordem[]
void print_tree_em_ordem(node *tree){
    if(tree == NULL){
        return;
    }
    print_tree_em_ordem(tree->left);
    printf("%d\n",tree->dado);
    print_tree_em_ordem(tree->right);
}

//printa a arvore em ordem[]
void print_tree_em_ordem_ab(pudim *treeB){
    if(treeB == NULL){
        return;
    }
    print_tree_em_ordem_ab(treeB->left);
    printf("%d\n",treeB->dado);
    print_tree_em_ordem_ab(treeB->right);
}

node *verificaabb(node *tree){
	node *tmpl = tree->left;
	node *tmpr = tree->right;
	if(tree == NULL){
		return NULL;
	}
	if(tree->dado > tmpr->dado){
		printf("Não é abb\n");
		return NULL;
	}
	if(tree->dado < tmpl->dado){
		printf("Não é abb\n");
		return NULL;
	}
	verificaabb(tree->left);
	verificaabb(tree->right);
	return tree;
}
int main(){
    srand(time(NULL));
    node *tree = NULL;
    pudim *treeB = NULL;
    int elementsabb,elementsab;
    int j, i = 0;
    int teste[17],b[17];

    for(j = 0; j < 17; j++){
    	scanf("%d",&teste[j]);
    }
    for(j = 17; j > 0; j--){
    	b[i] = teste[j];
    	i++; 
    }

    //entre com um arquivo para formar a ARVORE BINARIA DE BUSCA "./ex <teste"
    for(j = 0; j < 7; j++){
        tree = insert_node(tree,teste[j]);
    }

    for(j = 0; j < 7; j++){
    	treeB = insert_nnode(treeB,teste[j]);
    } 
  
    printf("A arvore binaria de busca ficou assim\n");
    print_tree_em_ordem(tree);
    printf("A arvore binaria ficou assim\n");
    print_tree_em_ordem_ab(treeB);

    tree = verificaabb(tree);
    treeB = verificaabb(treeB);

    return 0;
 }