#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hashingfunctions.h"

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
	int quant_colisoes;
}Registro;


Registro * criarregistro(Pessoa *pessoa){
	/* Essa função é responsavel por inicializar um Registro contendo uma Pessoa e retorna o Registro da pessoa criado */
	Registro * novo = (Registro*)malloc(sizeof(Registro));
	novo->per=pessoa;
	novo->quant_colisoes = 0;
	novo->status='O';
	return novo;
}

int quant_total_de_colisoes=0;
int quant_total_de_1sRegistro=0;

//O vetor tabela é do tipo Registro e será responsavel por amarzenar os registros com os dados da pessoa
Registro *tabela[M];

Registro * inserirregistro(Registro * registro, Pessoa *pessoa){
	/* Essa função é responsavel por verificar a situação do Registro e contabilizar a quantidade de colições e de Primeiros Registros,
	caso o registro ainda não exista na tabela ele retorna com um novo registro criado*/
	if(!registro){
		quant_total_de_1sRegistro++;
		return criarregistro(pessoa);
	}
	if(registro->status == 'O'){
		registro->quant_colisoes++;
		quant_total_de_colisoes++;
	}
	return registro;
}

void printPessoa(Pessoa *p){
	printf("----------------------------------\n");
	//printf("linha %d\n",p->linha );
	printf("Endereço: %s\n",p->endereco );
	printf("ID: %d\n",p->id );
	printf("Data de nascimento: %s\n",p->datanasci );
	printf("Nome: %s\n",p->nome );
	printf("Email: %s\n",p->email );
	printf("Celular: %s\n",p->celular );
	printf("----------------------------------\n");
}

Pessoa * separar_dados(char*linha){
	/*Essa função é responsavel por separar os dados atravez de uma String vinda do paramentro LINHA,
	retornando uma estrutura Pessoa com seus dados*/
	char * token;
	Pessoa *current = (Pessoa*)malloc(sizeof(Pessoa));
	
	token = strtok(linha,",");
	current->linha = atoi(token);

	token = strtok(NULL,",");
	strncpy(current->endereco, token,50);

	token = strtok(NULL,",");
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
void freetabela(){
	/* Função responsavel por liberar a memória ocupada pela tabela */
	int i;
	for (i = 0; i < M; i++){
		if(!tabela[i])continue;
		else{
			free(tabela[i]->per);
			free(tabela[i]);
		}
	}
}

void processar_arquivo(){
	/* A função Processar_arquivo é responsavel por abrir o arquivo de dados, 
	ler os dados linha por linha, receber uma Estrutura Pessoa, receber o Hash e adicionar na tabela */
	char * enderfile = "dados-500000-lin.csv";
	FILE * arq = fopen(enderfile,"r");
	if(arq == NULL){
		printf("Erro ao carregar o arquivo\n");
		return;
	}

	char linha[MAX];
	Pessoa * pessoa = NULL;
	int hash,i = 0;
	
	fgets(linha, sizeof linha, arq);
	while((i<M) &&(fgets(linha, sizeof linha, arq) != NULL)){
		pessoa = separar_dados(linha);
		hash = hashDobra(pessoa->id,8,4);
		tabela[hash] = inserirregistro(tabela[hash],pessoa);
		i++;
	}

	fclose(arq);
	return;
}
void procurar_registro(int id){
	/* Dado o ID pelo usuario, a função irá recriar o Hash do id e assim mostrar os dados do ID caso exista*/
	int hash = hashDobra(id,8,4);
	if(!tabela[hash] || tabela[hash]->status == 'D' )
		printf("Registro com o id %d não foi encontrado.",id);
	else
		printPessoa(tabela[hash]->per);
}
void remover(int id){
	/* Dado o ID pelo usuario, a função irá recriar o Hash do id e assim atualizar os status para deletado caso exista*/
	int hash = hashDobra(id,8,4);
	if(!tabela[hash] || tabela[hash]->status == 'D' )
		printf("Registro com o id %d não foi encontrado.\n",id);
	else{
		tabela[hash]->status = 'D';
		printf("\nRegistro com ID %d deletado.\n",id);
	}
}


int main(int argc, char const *argv[]){

	int op;

	while(1){
		printf("(1) Processar Arquivo\n(2) ler Registro\n(3) Remover registro\n(0) Para sair\n");
		scanf("%d",&op);
		if(op==1){
			processar_arquivo();
			printf("\nFoi processado %d Registros sendo %d Registrados e %d colisoes\n\n",M,quant_total_de_1sRegistro,quant_total_de_colisoes);
		}
		else if(op==2){
			printf("\nDigite o id \n");
			scanf("%d",&op);
			procurar_registro(op);
		}
		else if(op==3){
			printf("\nDigite o id \n");
			scanf("%d",&op);
			remover(op);
		}
		else break;
	}
	
	freetabela();
	return 0;
}

