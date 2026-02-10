#include<stdio.h>
#include<stdlib.h>
#include<time.h>

int* entrada_crescente(int n){ //vetor 0,1,2
    int i;
    int *array = (int*)malloc(n* (sizeof(int))); //aloca
    if(array==NULL){
        printf("ERRO");
        return NULL;
    }
    for (i=0;i<n;i++){
        array[i]=i; //preenche crescentes
    }
    return array;
}

int* entrada_decrescente(int n){ //veotr n-1,n-2
    int i;
    int *array = (int*)malloc(n* (sizeof(int)));
    if(array == NULL){
        printf("ERRO");
        return NULL;
    }
    for(i=0;i<n;i++){
       array[i]=n-i-1;
    }
    return array;
}

int* entrada_random(int n){ //vetor aleatorio entre 0 e 99
    int i;
    int *array = (int*)malloc(n* (sizeof(int)));
    if(array==NULL){
        printf("ERRO");
        return NULL;
    }
    for(i=0;i<n;i++){
        array[i]=rand()%100; //numero aleatorio
    }
    return array;

}
