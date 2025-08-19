#include <stdio.h>
#include <stdlib.h>
#include <string.h>

type def struct NODE{
    char name[30];
    struct NODE *next;
} node;

node *create_node(char *name){
    node *new;
    new = (*node) malloc(sizeof(node));
    strcpy(new->name,name);
    new->next = NULL;
    return new;
}

void insert_people(node **list, char *name){
    node *temp = *list;
    if(temp == NULL){
        *list = create_node(name);
        return;
    }
    while(temp->next != NULL){
        temp = temp->next;
    }
    temp->next = create_node(name);
    return;
}

void tree_cuts(int roundnumber){
    int j, k = 0;
    int cont;
    char rounds[1000],temp[1000],meio[100][100];
    for(j = 0; j < roundnumber; j++){
       for(int i = 0; i < 4; i++){
            scanf("%s ",rounds)
            
            if(strcmp(rounds,"Errou") == 0){
                break;
            }
            else if(i != 0 && strcmp(rounds,temp) == 0){
                strcpy(meio[k],rounds);
                k++;
                break;
            }
            else if(i == 3){
                if(strcmp())
                strcpy(meio[k],rounds);
                break;
            }
        
            if(i == 0){
                strcpy(temp,rounds);
            }
        }
    }
}


int main(){
    char jogadores[300];
    int roundnumber,cont;
    while(1){
        scanf("%s ",jogadores);
        if(strcmp(jogadores,"Fim") == 0){
            break;
        }
        insert_people(jogadores);
    }
    scanf("%d",&roundnumber);
    for(cont = 0; cont < roundnumber; cont++){
        tree_cuts(roundnumber);
    }


    return 0;
}