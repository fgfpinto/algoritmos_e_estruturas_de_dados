#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int cont = 0;
int contador = 0;

typedef struct NODE {
	
	char palavras;
	struct NODE *right;
	struct NODE *left;
	
} node;

node *create_node(char letras){
	node *tmp;
	tmp = (node*)malloc(sizeof(node));
	tmp->palavras = letras;
	tmp->right = NULL;
	tmp->left = NULL;
	return tmp;
}

node *insert_node(node *tree, char letras){
	
	if(tree == NULL){
		return create_node(letras);
	}
	if(letras < tree->palavras){
	  	tree->left = insert_node(tree->left, letras);
	}
	else if(letras > tree->palavras){
		tree->right =  insert_node(tree->right, letras);
	}
	
	return tree;
} 

node *find_minimum(node *tree){
	if(tree == NULL){
		return NULL;
	}
	if(tree->left == NULL){
		return tree;
	}

	return find_minimum(tree->left);
}



void prefix(node *tree){
	if(tree == NULL){
		return;
	}
	
	contador++;
	if(contador == cont){
		printf("%c",tree->palavras);
	}
	else{ 
		printf("%c ",tree->palavras);
	}
	
	prefix(tree->left);
	prefix(tree->right);
}

void infix(node *tree){
	if(tree == NULL){
		return;
	}

	infix(tree->left);
	
	contador++;
	if(contador == cont){
		printf("%c",tree->palavras);
	}
	else{ 
		printf("%c ",tree->palavras);
	}

	infix(tree->right);
}

void posfix(node *tree){

	if(tree == NULL){
		return;
	}
	posfix(tree->left);
	posfix(tree->right);
	contador++;
	if(contador == cont){
		printf("%c",tree->palavras);
	}
	else{ 
		printf("%c ",tree->palavras);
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

void search_letter(node *tree, char letrasprocurada){
	if(tree == NULL){
		printf("%c nao existe\n",letrasprocurada);
		return;
	}
	if(tree->palavras == letrasprocurada){
		printf("%c existe\n",letrasprocurada);
		return;
	} else if(letrasprocurada > tree->palavras){
	
		return search_letter(tree->right, letrasprocurada);
	
	}	else{

		return search_letter(tree->left, letrasprocurada);

		}

	return;
}


int main(){
	node *raiz = NULL;
	char teste;
	char procura;
	char selector[10];	


	while(scanf("%s",selector) != EOF){
		if(strcmp(selector,"I") == 0){
			scanf(" %c",&teste);
			raiz = insert_node(raiz, teste);
			cont++;
		}
		if(strcmp(selector,"P") == 0){
			scanf(" %c",&procura);
			search_letter(raiz,procura);
		}

		if(strcmp(selector,"INFIXA") == 0){
			contador = 0;
			infix(raiz);
			printf("\n");
		}
		if(strcmp(selector,"POSFIXA") == 0){
			contador = 0;
			posfix(raiz);
			printf("\n");
		}
		if(strcmp(selector,"PREFIXA") == 0){
			contador = 0;
			prefix(raiz);
			printf("\n");
		}
		

	}
	
	raiz = clear_tree(raiz);
	return 0;
}