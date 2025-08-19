#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
 
 
node *insert_node(node *stack, char number){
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
    int j,count1 = 0,count2 = 0,count3 = 0;
    int sizeoftest, i;
    node *stack = NULL; 
    char string[1010];
    
    scanf("%d",&sizeoftest);
    
    for(j = 0; j < sizeoftest;j++){
        count1 = 0;
        count2 = 0;
        count3 = 0;
        scanf(" %s", string);
        
        for(i = 0;i < strlen(string);i++){
           
            if(string[i] == '('){
                count1++;
            } 
            if(string[i] == '['){
                count2++;
            }
            if(string[i] == '{'){
                count3++;
            }
            
            /* ------------------------------------------
            LINHA DE SEPARAÃ‡ÃƒO
            --------------------------------------------
            */
            
            if(string[i] == ')'){
                if(count1 == 0){
                    count1++;
                }
                else{
                    count1--;
                }
            }
        
           else if(string[i] == ']'){
                if(count2 == 0){
                    count2++;
                }
                else{
                    count2--;
                }
            }
                
           else if(string[i] == '}'){
                if(count3 == 0){
                    count3++;
                }
                else{
                    count3--;
                }
            }
            stack = insert_node(stack,string[i]);
        
        }
        
    
        if(count1 == 0 && count2 == 0 && count3 == 0){
            printf("S\n");
        }
        else{
            printf("N\n");
        }
        
        stack = thanos_x_2(stack);             
    }

    return 0;
}