#include <stdio.h>
#include <conio.h>

int main() {
    int num;
    int resto;
    scanf("%d",&num);
    while (num > 0){
        resto = num%4;
        printf("%d", resto);
        num = num/4;
    }
    getch();



    return 0;
}
