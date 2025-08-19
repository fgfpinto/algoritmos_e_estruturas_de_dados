#include <stdio.h>
#include <stdlib.h>
 
typedef struct File {
    int hour;
    int minute;
    int critic;
    int die; // 0 if false, 1 if true
    struct File *next;
} file;
 
file *create_node(int hour, int minute, int critic){
    file *tmp;
    tmp = (file*) malloc(sizeof(file));
    tmp->hour = hour;
    tmp->minute = minute;
    tmp->critic = critic;
    tmp->die = 0;
    tmp->next = NULL;
    
    return tmp;
}
 
file *insert(file *fila, int hour, int minute, int critic){
    if(fila == NULL){
        return create_node(hour,minute,critic);
    }
    fila->next = insert(fila->next,hour,minute,critic);
 
    return fila;
}
 
file *remove_node(file *fila){
    file *tmp;
    tmp = fila->next;
    free(fila);
    return tmp;
}
 
int empty(file *fila){
    if(fila == NULL){
        return 1;
    }
    return 0;
}
 
int top_hour(file *fila){
    return fila->hour;
}
 
int top_minute(file *fila){
    return fila->minute;
}
 
int top_critic(file *fila){
    return fila->critic;
}
 
 
int hours_switch(int hours){
    int minute;
    minute = hours * 60;
    return minute;
}
 
void crit_calculate(int hour,int minute, int critic, int *crithour, int *critminute){
    *critminute = minute + critic;
    *crithour = hour;
    while(*critminute >= 60){
        (*crithour)++;
        *critminute = *critminute - 60;
    }
}
 
int main(){
    int hour,minute,critic;
    int count,diescount = 0;
    int numberofpacients;
    int actualhour,actualminute;
    int crithour,critminute;
    file *fila = NULL;
    scanf("%d",&numberofpacients);
    for(count = 0; count < numberofpacients; count++){
        scanf("%d",&hour);
        scanf("%d",&minute);
        scanf("%d",&critic);
        fila = insert(fila,hour,minute,critic);
    }
    
    actualhour = top_hour(fila);
    actualminute = top_minute(fila);
    if(actualminute >= 0 && actualminute < 30 ){
        actualminute = 30;
    }
    else{
        actualhour++;
        actualminute = 0;
    }
    fila = remove_node(fila);
    
 
 
    while(empty(fila) == 0){
        if(actualminute == 60){
            actualhour++;
            actualminute = 0;
        }
        
        if(top_hour(fila) == actualhour && top_minute(fila) > actualminute){
            actualminute = actualminute + 30;
            continue;
        }
        if(top_hour(fila) > actualhour){
            actualminute = actualminute + 30;
            continue;
        }
        // printf("Atual:%d %d %d\n", actualhour, actualminute, diescount);
        crit_calculate(top_hour(fila),top_minute(fila),top_critic(fila),&crithour,&critminute);
        // printf("Critico:%d %d\n", crithour, critminute);
        if(actualhour > crithour){
            diescount++;
        }
        else if(actualhour == crithour && actualminute > critminute){
            diescount++;
        }
 
        actualminute = actualminute + 30;
        fila = remove_node(fila);
    }
 
    printf("%d\n",diescount);
    return 0;
}