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

int flag = 0;
void anda_na_arvore(ArvBin arv, int x){
	if(isEmpty(&arv)){
		return;
	}
	if(arv->num == x){
		flag = 1;
		return;
	}
	anda_na_arvore(arv->esq,x);
	anda_na_arvore(arv->dir,x);
}

int anda_na_arvore_lim_infer(ArvBin arv, int x){
	if(isEmpty(&arv)){
		return 0;
	}
	int ans = 0;
	if(arv->num < x){
		ans = arv->num;
		int aux = anda_na_arvore_lim_infer(arv->dir,x);
		if(aux > ans){
			ans = aux;
		}
		
	}else
		ans =anda_na_arvore_lim_infer(arv->esq,x);
	return ans;
}

int anda_na_arvore_lim_sup(ArvBin arv, int x){
	if(isEmpty(&arv)){
		return 9999999;
	}
	int ans = 9999999;
	if(arv->num > x){
		ans = arv->num;
		int aux = anda_na_arvore_lim_sup(arv->esq,x);
		if(aux < ans){
			ans = aux;
		}
	}else
		ans = anda_na_arvore_lim_sup(arv->dir,x);
	return ans;
}


int main(){
	int n, alt, num,x;
	int limsup,liminf;
//	int quantnos = 0;
	ArvBin *arv;
	
	arv = newArv();
	printf("Insira o numero de operasoes que deseja fazer: \n");
	scanf("%d", &n);
	printf("Qual o numero que deseja procurar na arvore?\n");
	scanf("%d",&x);
	while(n--){			
		printf("Qual numero deseja inserir?\n");	
		scanf("%d",&num);
		insArv(arv, num);
	}
	
	anda_na_arvore(*arv,x);
	if(flag == 1){
		printf("O valor de x encontra-se na AVL\n");
		liminf = anda_na_arvore_lim_infer(*arv,x);
		limsup = anda_na_arvore_lim_sup(*arv, x);
		printf("Limite inferior de x encontrado na AVL: %d\n",liminf);
		printf("Limite superior de x encontrado na AVL: %d\n",limsup);

	}
	if(flag == 0){
		printf("O valor de x nao encontra-se na AVL\n");
	}

	limpaArv(arv);
	return 0;
}

