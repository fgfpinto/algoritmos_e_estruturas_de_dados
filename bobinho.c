#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct NODE {
	char name[30];
	struct NODE *next;
	int circle; //position of player in "bobinho" game, 1 if he playing or 0 if he are a "bobinho"

} node;


node *create_node(char *name){
    node *new;
    new = (node*) malloc(sizeof(node));
    strcpy(new->name,name);
    new->circle = 1;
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

void start_game(node **list){
	char actual[30];
	char next[30];
	char bobinho[30]; 
	int rounds;
	node *l;
	
	scanf("%s ",bobinho);
	scanf("%d",&rounds);

	while(1){
		if(rounds == 0){
			break;
		}
		scanf("%s ",next);
		scanf("%s ",actual);
		
		for(l = *list; l != NULL; l = l->next){
			if(l->next == NULL){
				if(strcmp(next,l->name) == 0){
					l->circle = 0;
				}
			}

			if(strcmp(actual,l->name) == 0){
				l->circle = 0;
			}
		}
	
	}

	return;
}


void print_winners(node **list){
	node *l;
	for(l = *list; l != NULL; l = l->next){
		if(l->circle == 1){
			printf("%s\n",l->name);
		}
	}
	return;
}

int main(){
	char players[30];
	node *list = NULL;

	while(1){
        scanf("%s ",players);
        if(strcmp(players,"Fim") == 0){
            break;
        }
        insert_people(&list,players);
    	memset(players,0,players);
    }
   
	void start_game(&list);
	
	void print_winners(&list);

    return 0;
}


