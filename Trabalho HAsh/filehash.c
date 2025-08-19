#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hashingfunctions.h"

//https://computer.howstuffworks.com/c39.htm

#define MAX  180
#define M  10000

typedef struct pessoa{
	int linha;
	char endereco[50];
	int id;	
	char datanasci[30];
	char nome[40];
	char email[40];
	char celular[13];
}Pessoa;

typedef struct registro{
	struct pessoa * per;
	char status ;
	int prox ;
}Registro;

int coli = 0;

Registro * criarregistro(Pessoa *pessoa){
	Registro * novo = (Registro*)malloc(sizeof(Registro));
	novo->per=pessoa;
	novo->prox = -1; //-1 indica NULL
	novo->status = 'O';
	return novo;
}

Registro *tabela[M];

void inicializar_tabela(FILE*datahash){
	//Ao preenhcer, incialmente ele está livre para armazenamento e o Prox não existe(-1)
	Registro aux ;
	aux.status = 'L';
	aux.prox = -1;
	int i;
	for(i=0; i<M; i++){
		fwrite(&aux,sizeof(Registro),1,datahash);
	}
}
Registro * inserirregistro(Registro * registro, Pessoa *pessoa){
}

void printPessoa(Pessoa *p){
	printf("----------------------------------\n");
	printf("linha %d\n",p->linha );
	printf("ende %s\n",p->endereco );
	printf("id %d\n",p->id );
	printf("data %s\n",p->datanasci );
	printf("nome %s\n",p->nome );
	printf("email %s\n",p->email );
	printf("celular %s\n",p->celular );
	printf("----------------------------------\n");
}

Pessoa * registro(char*linha){
	char * token;
	Pessoa *current = (Pessoa*)malloc(sizeof(Pessoa));
	
	token = strtok(linha,",");// pegar a linha
	current->linha = atoi(token);

	token = strtok(NULL,",");
	strncpy(current->endereco, token,50);

	token = strtok(NULL,",");// pegar a linha
	current->id = atoi(token);
	
	token = strtok(NULL,",");
	strncpy(current->datanasci, token,30);

	token = strtok(NULL,",");
	strncpy(current->nome, token,40);

	token = strtok(NULL,",");
	strncpy(current->email, token,40);

	token = strtok(NULL,"\n");
	strncpy(current->celular ,token,13);
	
	return current;

}

void lerArquivoHash(int hash){
	FILE * datahash = fopen("datahash.bin","rb+");
	if(datahash==NULL){
		printf("erro ao abrir o arquivo binario \n");
		return;
	}
	Pessoa aux;
	Registro auxR;

	fseek(datahash,sizeof(Registro)*hash,SEEK_SET);
	fread(&aux,sizeof(Pessoa),1,datahash);

	fseek(datahash,sizeof(auxR.status),SEEK_CUR);
	fread(&auxR.status,sizeof(auxR.status),1,datahash);

	fseek(datahash,sizeof(auxR.prox),SEEK_CUR);
	fread(&auxR.prox,sizeof(auxR.prox),1,datahash);

	if(auxR.status=='O')
		printPessoa(&aux);
	else{
		printf("HASH (%d) SEM REGISTRO\nStatus(%c)\n",hash,auxR.status);
	}
	fclose(datahash);
}

void copiar_dados(Registro *Raux, Pessoa *Paux){
	/* A função copia_dados faz a copia dos dados da Pessoa para o Auxiliar que irá ser adicionado no arquivo*/
	Paux->linha = Raux->per->linha;
	strcpy(Paux->endereco,Raux->per->endereco);
	Paux->id = Raux->per->id;
	strcpy(Paux->datanasci,Raux->per->datanasci);
	strcpy(Paux->nome,Raux->per->nome);
	strcpy(Paux->email,Raux->per->email);
	strcpy(Paux->celular,Raux->per->celular);
}
char verificar_status(int hash,FILE*arq){
	Registro aux;
	fseek(arq,sizeof(Registro)*hash,SEEK_SET);
	fread(&aux,sizeof(Registro),1,arq);
	printf("--%c--",aux.status);
	return aux.status;
}

void gravar_registro(int hash,FILE*arq,Registro * Raux){
	/* A função grava_registro faz a verificação se o local de inserção desejada está Livre ou Ocupado,
	estando livre ele insere o Registro, caso contrario ele inseri na "Lista encadeado" de colições*/

	Registro aux;
	Pessoa Paux;

	//Pula para o inicio do local indicado pelo HASH 
	fseek(arq,sizeof(Registro)*hash,SEEK_SET);
	fread(&aux,sizeof(Registro),1,arq);

	if(aux.status == 'L'){
		aux.status = Raux->status;
		aux.prox = Raux->prox;
		copiar_dados(Raux,&Paux);

		//Muda o ponteiro para o começo do Registro indicado
		fseek(arq,sizeof(Registro)*hash,SEEK_SET);
		fwrite(&Paux,sizeof(Pessoa),1,arq);

		//Em relação ao ponteiro indicado no fseek anterior, aqui ele pula para o tamanho do aux.status (Char)
		fseek(arq,sizeof(aux.status),SEEK_CUR);
		fwrite(&aux.status,sizeof(aux.status),1,arq);

		//Em relação ao ponteiro indicado no fseek anterior, aqui ele pula para o tamanho do aux.prox (int)
		fseek(arq,sizeof(aux.prox),SEEK_CUR);
		fwrite(&aux.prox,sizeof(aux.prox),1,arq);
	}else{
		coli++;
	}
}
void processar_arquivo(){
	char * enderfile = "dados-500000-lin.csv";
	FILE * arq = fopen(enderfile,"r");
	if(arq == NULL){
		printf("Erro ao carregar o arquivo\n");
		return;
	}
	char linha[MAX];
	Pessoa * pessoa;
	Registro  * Raux;
	int hash,i = 0;


	FILE* datahash = fopen("datahash.bin","rb+");
	if(datahash==NULL){
		printf("erro ao abrir o arq binario\n" );
		return;
	}

	inicializar_tabela(datahash);
	
	// ignorando a primeira linhda
	fgets(linha, sizeof linha, arq);

	// pegar linha por linha
	while((i<M) &&(fgets(linha, sizeof linha, arq) != NULL)){
		pessoa = registro(linha); // manda o vetor de string para o registro pra separar as colunas.
		hash = hashDobra(pessoa->id,8,4);
		if(verificar_status(hash,datahash) == 76){//se ainda não existe registro no local, basta adicionar
			Raux = criarregistro(pessoa);
			gravar_registro(hash,datahash,Raux);
		}
		
		i++;
	}

	free(Raux);
	fclose(datahash);
	fclose(arq);

	return;
}

int main(int argc, char const *argv[]){

	int op;

	while(1){
		printf("(1) Processar Arquivo\n(2)ler\n");
		scanf("%d",&op);
		if(op==1)
			processar_arquivo();
		else if(op==2){
			int hash;
			printf("Digite o HASH desejado\n"); //Exemplo de HASH 1527
			scanf("%d",&hash);
			lerArquivoHash(hash);
		}
		else if(op!=1 && op!=2 )
			break;
		printf("%d\n",coli);
	}
	
	return 0;
}

