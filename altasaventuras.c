#include <stdio.h>
#include <stdlib.h>

int pior_caso(int n);

int main() {

    int n, k;

    scanf("%d%d", &n, &k);

    if(n%2 == 0)
        n = n/2;

    else
        n = n/2 +1;

    if(n%2 == 0)
        n = n/2;

    else
        n = n/2 +1;

    k = testes(n);

    printf("%d\n", k+1);

    return 0;
}

int testes(int n){

    if(n == 1)
        return 1;

    else
        return(testes(n-1) + 1);

}
