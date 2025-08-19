#include <stdio.h>
#include <stdlib.h>
 
 
typedef struct NODE {
    char characters;
    struct NODE *next;
 
} node;
 
 
node *create_node(char characters){
    node *tmp;
    tmp = (node*) malloc(sizeof(node));
    tmp->characters = characters;
    tmp->next = NULL;
    return tmp;
 
}
 
 
node *insert_node(node *stack, int number){
    node *tmp = create_node(number);
    tmp->next = stack;
    return tmp;
 
}
  
 
char remove_node(node *stack){
    node *tmp = stack;
   // if(stack->number == number){
        tmp = stack->next;
        free(stack);
        return tmp->characters;
    //}
   // stack->next = remove_node(stack->next);
    return stack->characters;
}
 
 
char top_value(node *stack){
    return stack->characters;
}
 
 
int empty(node *stack){
    if(stack == NULL){
        return 1;
    }
    return 0;
}
 
node *thanos_x_2(node *stack){
    if(stack){
        stack = thanos_x_2(stack->next);
    }
    free(stack);
    return NULL;
}
 
int main(){
    int count = 0;
    node *stack = NULL; 
    char characters;
    while(1){
        characters = getchar();
        if(characters == '\n'){
            break;
        }
        if(characters == '('){
            count++;
        }
        
        if(characters == ')'){
            if(count == 0){
                count++;
            }
            else{
                count--;
            }
        }
 
        stack = insert_node(stack,characters);
    }
    if(count == 0){
        printf("Correta\n");
    }
    else{
        printf("Incorreta\n");
    }
    
   /* {
        node * print = stack;
        while (print) {
            printf("%c", print->characters);
            print = print->next;
        }
        printf("%d\n", count);
    }
    */
    stack = thanos_x_2(stack);
    return 0;
}