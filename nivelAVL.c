#include <stdio.h>
#include <stdlib.h>

typedef struct no{
	int num;
	struct no* esq;
	struct no* dir;
}No;

typedef No* ArvBin;

ArvBin * newArv(){
	ArvBin* raiz = (ArvBin*) malloc(sizeof(ArvBin));
	if(raiz)	(*raiz) = NULL;
	
	return raiz;
}

void limpaNo(No* no){
	if(!no)	return;
	limpaNo(no->esq);
	limpaNo(no->dir);
	free(no);
	no = NULL;
}

void limpaArv(ArvBin* arv){
	if(!arv)	return;
	limpaNo(*arv);
	free(arv);
}

int isEmpty(ArvBin* arv){
	if(!arv)	return 1;
	if(!(*arv))	return 1;
	return 0;
}

int qtdNo(ArvBin* arv){
	int tEsq, tDir;
	if(isEmpty(arv))	return 0;
	tEsq = qtdNo(&((*arv)->esq));
	tDir = qtdNo(&((*arv)->dir));
	return (tEsq+tDir+1);
}

int altArv(ArvBin* arv){
	int altE, altD;
	if(isEmpty(arv))	return -1;
	if(isEmpty(&((*arv)->esq)) && isEmpty(&((*arv)->dir)))	return 0;
	altE = altArv(&((*arv)->esq));
	altD = altArv(&((*arv)->dir));
	if(altE > altD)	return (altE + 1);
	return (altD + 1);
}

//funcoes de balanceamento
// [-1, 1] arvore balanceada
// ]-2, 2[ nao balanceada
int estaBalanceada(ArvBin *arv){
	return altArv(&((*arv)->esq)) - altArv(&((*arv)->dir));
}

void rotDir(ArvBin *arv){
	No *nod;
	nod = (*arv)->esq;
	(*arv)->esq = nod->dir;
	nod->dir = (*arv);
	(*arv) = nod;
}

void rotEsq(ArvBin *arv){
	No *nod;
	nod = (*arv)->dir;
	(*arv)->dir = nod->esq;
	nod->esq = (*arv);
	(*arv) = nod;
}

void balancear(ArvBin * arv, int n){
	int eb, it;
	
	if(!(*arv))	return;
	
	eb = estaBalanceada(arv);
	if(eb >= -1 && eb <= 1)	return;
	else{
		if(n > (*arv)->num){
			it = estaBalanceada(&((*arv)->dir));
			if(eb <= -2){
				if(it == -1 || !it)	rotEsq(arv);
				else{	rotDir(&((*arv)->dir)); rotEsq(arv);}
			}else{
				if(it == 1 || !it)	rotDir(arv);
				else{	rotEsq(&((*arv)->dir)); rotDir(arv);}
			}
		}else{
			it = estaBalanceada(&((*arv)->esq));
			if(eb <= -2){
				if(it == -1 || !it)	rotEsq(arv);
				else{	rotDir(&((*arv)->esq)); rotEsq(arv);}
			}else{
				if(it == 1 || !it)	rotDir(arv);
				else{	rotEsq(&((*arv)->esq)); rotDir(arv);}
			}
		}
		return;
	}
}

void insArv(ArvBin* arv, int n){
	No *nod;
	if(!arv)	return ;
	if(!(*arv)){
		nod = (No*)malloc(sizeof(No));
		nod->num = n;
		nod->esq = NULL;
		nod->dir = NULL;
		(*arv) = nod;
		return;
	}
	if(n > (*arv)->num)	insArv(&((*arv)->dir), n);
	else	insArv(&((*arv)->esq), n);
	
	balancear(arv, n);
}

//pega o maior da sub-arvore a esquerda
void subArvEsq(ArvBin *arv, ArvBin *prox){
	No *nod;
	if(!((*prox)->dir)){
		(*arv)->num = (*prox)->num;
		nod = (*prox);
		(*prox) = (*prox)->esq;
		free(nod);
	}else{
		subArvEsq(arv, &((*prox)->dir));
	}
}

void rmvNo(ArvBin *arv){
	No *nod;
	if(!((*arv)->esq)){
		nod = (*arv);
		(*arv) = (*arv)->dir;
		free(nod);
	}else{
		if(!((*arv)->dir)){
			nod = (*arv);
			(*arv) = (*arv)->esq;
			free(nod);
		}else{
			subArvEsq(arv, &((*arv)->esq));
		}
	}
}

int rmvArv(ArvBin* arv, int n){
	No *nod;
	if(isEmpty(arv))	return 0;
	if((*arv)->num == n){
		rmvNo(arv);
		balancear(arv, n);
		return 1;
	}
	if((*arv)->num < n)	rmvArv(&((*arv)->dir), n);
	else	rmvArv(&((*arv)->esq), n);
	balancear(arv, n);
	return 1;
}

//------fila-------------

struct elemento{
	No *ele;
	struct elemento *prox;
};

typedef struct elemento Elem;

typedef struct{
	Elem *inicio;
	Elem *final;
	int size;
}Fila;

//aloca uma fila vazia
Fila * newFila(){
	Fila *f;
	f = (Fila*) malloc(sizeof(Fila));
	
	if(f){
		f->inicio = NULL;
		f->final = NULL;
		f->size = 0;
	}
	
	return f;
}

int tamanhoFila(Fila *f){
	if(!f){
		return 0;
	}	
	return f->size;
}

int insFila(Fila *f, No *ele){
	Elem *no;
	
	if(!f){
		return 0;//fila nao alocada	
	} 
	no = (Elem*)malloc(sizeof(Elem));
	
	if(!no){
		return 0;	
	} 
	no->ele = ele;
	no->prox = NULL;
	if(f->final == NULL)	f->inicio = no;
	else	f->final->prox = no;
	f->final = no;
	f->size++;
	return 1;
}

int rmvFila(Fila *f){
	Elem *no;
	if(!f){
		return 0;//fila nao alocada
	}	
	if(!f->inicio){
		return 0;
	}	
	no = f->inicio;
	f->inicio = f->inicio->prox;
	if(!f->inicio){
		f->final = NULL;
	}	
	free(no);
	f->size--;
	return 1;
}

void limpaFila(Fila *f){
	if(!f->inicio){
		free(f);
	}	
	else{
		rmvFila(f);
		limpaFila(f);
	}
}

void larguraArv(ArvBin* arv){
	int i, size;
	Fila *f;
	Elem *no;
	
	f = newFila();
	size = qtdNo(arv);
	no = f->inicio;
	for(i=0; i<size; i++){
		if(!no){
			insFila(f, (*arv));
			no = f->inicio;
			continue;
		}
		if(no->ele->esq)	insFila(f, no->ele->esq);
		if(no->ele->dir)	insFila(f, no->ele->dir);
		no = no->prox;
	}
	
	size = tamanhoFila(f);
	for(i=0; i<size; i++){
		printf("%d ", f->inicio->ele->num);
		rmvFila(f);
	}
	printf("\n");
	limpaFila(f);
}

int main(){
	int n, alt, op, num;
	ArvBin* arv;
	
	arv = newArv();
	scanf("%d", &n);
	while(n--){
		scanf("%d %d", &op, &num);
		if(op == 1)	insArv(arv, num);
		if(op == 2)	rmvArv(arv, num);
	}
	
	larguraArv(arv);
	
	limpaArv(arv);
	return 0;
}
