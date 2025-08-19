#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdio_ext.h>
 
typedef struct NODE {
    char name[30];
    char number[18];
    int quant;
    struct NODE *next;
} node;
 
node *create_node(char *name,char *number,int quant){
    node *new;
    new = (node*) malloc(sizeof(node));
    strcpy(new->name,name);
    strcpy(new->number,number);
    new->quant = quant;
    new->next = NULL;
    return new;
}
 
void insert_people(node **list, char *name, char *number, int quant){
    node *tmp = *list;
    if(tmp == NULL){
        *list = create_node(name,number,quant);
        return;
    }
    while(tmp->next != NULL){
        tmp = tmp->next;
    }
    tmp->next = create_node(name,number,quant);
    return;
}
 
void delete_people(node **list, char *name){
    node *tmp = *list;
    if(strcmp(tmp->name,name) == 0){
        tmp = tmp->next;
        free(*list);
        *list = tmp;
        return;
    }
    while(strcmp(tmp->next->name,name) != 0){
        tmp = tmp->next;
    }
    node *aux = tmp->next;
    free(aux);
    tmp->next = tmp->next->next;
    return;
}
 
void plus_calls(node **list, char *name){
    int quantity = 0;
    node *tmp = *list;
    while(strcmp(tmp->name,name) != 0){
        tmp = tmp->next;
    }
    tmp->quant ++;
}

int listSize(node **list){
    node *temp = *list;
    int i;
    for(i = 0, temp = *list; temp != NULL; i++, temp = temp->next);
    return i;
}

 
void bubble_sort(node **list){
   node *p1,*p2;
   int i,j;
   for(i = 0; i < listSize(list); i++){
       p1 = *list;
       p2 = p1->next;
       for(j = 0; j < listSize(list)-1; j++){
           if(p1->quant < p2->quant){
               node temp = *p1;
               strcpy(p1->name,p2->name);
               strcpy(p1->number,p2->number);
               p1->quant = p2->quant;

               strcpy(p2->name,temp.name);
               strcpy(p2->number, temp.number);
               p2->quant = temp.quant;
           }
           if(p1 == NULL || p2 == NULL){
               break;
           }
           p1 = p1->next;
           p2 = p2->next;
       }
   }
}

void print_list(node **list){
    node *l;
    for(l = *list; l != NULL; l = l->next){
        printf("%s - %s\n",l->name, l->number);
    }
    return;
}
 
int main(){
    char operation;
    char name[30];
    char number[18];
    int quant;
    node *list = NULL;
    insert_people(&list,"Hermanoteu","4523-2248",300);
    insert_people(&list,"Oolonéia","4523-4887",299);
    while(1){
        scanf("%c ",&operation);
        if(operation == 'F'){
            break;
        }
        else if(operation == 'I'){
            scanf("%s",name);
            scanf("%s",number);
            scanf("%d",&quant);
            insert_people(&list,name,number,quant);
            bubble_sort(&list);
        }
        else if(operation == 'R'){
            scanf("%s",name);
            delete_people(&list,name);
        }
        else if(operation == 'L'){
            scanf("%s",name);
            plus_calls(&list,name);
            bubble_sort(&list);
        }
    }
    bubble_sort(&list);
    print_list(&list);
    return 0;
}