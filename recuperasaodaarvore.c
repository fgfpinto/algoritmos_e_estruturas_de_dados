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

void posfix(node *tree){

	if(tree == NULL){
		return;
	}
	posfix(tree->left);
	posfix(tree->right);
	contador++;
	/*if(contador == cont){
		printf("%c",tree->palavras);
	}
	else{ */ 
	printf("%c",tree->palavras);
	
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

node *acharaiz(char preordem[36],char emordem[36], int tamanho){
	int c1,c2,e1,e2;
	int j,i;
	c1 = c2 = e1 = e2 = 0;
	
	if(tamanho == 0){
		return NULL;
	}
	
	char lef1[tamanho],lef2[tamanho],rig1[tamanho],rig2[tamanho];
	for(j = 0; j < tamanho; j++){
		if(emordem[j] == preordem[0]){
			break;
		}
		lef2[c1] = emordem[j];
		c1++; 
	}
	for(i = j+1; i < tamanho; i++){
		rig2[c2] = emordem[i];
		c2++;
	}
	for(j = 1; j < c1+1; j++){
		lef1[e1] = preordem[j];
		e1++;
	}
	for(i = j; i < tamanho; i++){
		rig1[e2] = preordem[i];
		e2++;
	}

	node *r = NULL;
	r = (node*)malloc(sizeof(node));
	r->palavras = preordem[0];
	r->left = acharaiz(lef1,lef2,e1);
	r->right = acharaiz(rig1,rig2,e2);
	return r;
}

int main(){
	node *tree = NULL;
	int j,tamanho;
	char raiz;
	int cont1,cont2;

	scanf("%d",&cont1);
	while(cont1--){
		scanf("%d",&cont2);
		char string1[36],string2[36];
		for(j = 0; j < cont2; j++){
			
			scanf("%s %s",string1,string2);
			tamanho = strlen(string1);
		
			tree = acharaiz(string1,string2,tamanho);
			posfix(tree);
			printf("\n");	
		
		for (j = 0; j < 36; j++){
			string1[j] = 0;
			string2[j] = 0;
		}
		tree = clear_tree(tree);
		}
	}


	return 0;
}