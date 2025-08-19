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
	if(raiz){
		(*raiz) = NULL;
	}	
	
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
	if(!arv){
		return;
	}	
	limpaNo(*arv);
	free(arv);
}

int isEmpty(ArvBin* arv){
	if(!arv){
		return 1;
	}	
	if(!(*arv)){
		return 1;
	}	
	return 0;
}

int qtdNo(ArvBin* arv){
	int tEsq, tDir;
	if(isEmpty(arv)){
		return 0;
	}	
	tEsq = qtdNo(&((*arv)->esq));
	tDir = qtdNo(&((*arv)->dir));
	return (tEsq+tDir+1);
}

int altArv(ArvBin* arv){
	int altE, altD;
	if(isEmpty(arv)){
		return 0;
	}	
	altE = altArv(&((*arv)->esq));
	altD = altArv(&((*arv)->dir));
	if(altE > altD){
		return (altE + 1);
	}	
	return (altD + 1);
}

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

void insArv(ArvBin* arv, int n){
	No *nod;
	int eb, it;
	if(!arv){
		return ;
	}	
	if(!(*arv)){
		nod = (No*)malloc(sizeof(No));
		nod->num = n;
		nod->esq = NULL;
		nod->dir = NULL;
		(*arv) = nod;
		return;
	}
	if(n > (*arv)->num){
		insArv(&((*arv)->dir), n);
	}	
	else{
		insArv(&((*arv)->esq), n);
	}	
	
	eb = estaBalanceada(arv);
	if(eb >= -1 && eb <= 1){
		return;
	}	
	else{
		if(n > (*arv)->num){
			it = estaBalanceada(&((*arv)->dir));
			if(eb <= -2){
				if(it == -1){
					rotEsq(arv);
				}	
				else {	
					rotDir(&((*arv)->dir)); 
					rotEsq(arv);
				}
			}
			else {
				if(it == 1){
					rotDir(arv);
				}	
				else {	
					rotEsq(&((*arv)->dir));
					rotDir(arv);
				}
			}
		} 
		else { 
			it = estaBalanceada(&((*arv)->esq));
			if(eb <= -2){
				if(it == -1){
					rotEsq(arv);
				}	
				else {	
					rotDir(&((*arv)->esq)); 
					rotEsq(arv);
				}
			}
			else{
				if(it == 1){
					rotDir(arv);
				}	
				else {	
					rotEsq(&((*arv)->esq)); 
					rotDir(arv);
				}
			}
		}
		return;
	}
}

int main(){
	int i, n;
	ArvBin* arv;
	
	arv = newArv();
	scanf("%d", &n);
	while(n--){
		scanf("%d", &i);
		insArv(arv, i);
		printf("%d\n", altArv(arv));		
	}	
	limpaArv(arv);
}