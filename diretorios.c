#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/types.h>
#include <direct.h> 
void criar_diretorio(const char* caminho){
    _mkdir(caminho); //cria diretorio
}

void criar_arquivos(const char* arquivocriado){
    FILE *arquivo = fopen(arquivocriado, "w"); //criar arquivo 
    if (arquivo == NULL) {
        printf("ERRO ao abrir o arquivo\n");
        return;
    }
    fprintf(arquivo, "Este arquivo foi criado\n"); //escreve dentro
    fclose(arquivo);//fecha
    printf("Arquivo criado e fechado com sucesso\n");
}
//salvar vetor de entrada em arquivo
void salvar_entrada(int vetor[], int n, int tipo){ //salva o vetor antes da ordenação 
    char caminho[100]; //nome das pasrtas
    //decide as pastas
    if (tipo == 1) {
        snprintf(caminho, sizeof(caminho), "Random");
    }    
    else if (tipo == 2) {
        snprintf(caminho, sizeof(caminho), "Crescente");
    }    
    else if (tipo == 3){
        snprintf(caminho, sizeof(caminho), "Decrescente");
    }
    //pastas necessarias
    criar_diretorio("arquivo_entrada");
    criar_diretorio("arquivo_entrada\\Crescente");
    criar_diretorio("arquivo_entrada\\Decrescente");
    criar_diretorio("arquivo_entrada\\Random");

    //monta o nome do arquivo
    char nome_arquivo[200];
    snprintf(nome_arquivo, sizeof(nome_arquivo),"arquivo_entrada\\%s\\entrada_%s_%d.txt",caminho, caminho, n);
     FILE *arquivo = fopen(nome_arquivo, "w"); //abre o arquivo para escrita
    if (arquivo == NULL) {
        printf("Erro");
        return ;
    } 

    fprintf(arquivo,"%d:\n",n);//escreve primeiro o tamanho do vetor 
    for (int i = 0; i < n; i++) { //escreve os elementos do vetor um por linha
        fprintf(arquivo, "%d\n", vetor[i]);
    }

    fclose(arquivo);
}

void salvar_saida(int vetor[], int n, int tipo){
    char caminho[100];
    if (tipo == 1) { //decide a pasta
        snprintf(caminho, sizeof(caminho), "Random");
    }    
    else if (tipo == 2) {
        snprintf(caminho, sizeof(caminho), "Crescente");
    }    
    else if(tipo==3){
        snprintf(caminho, sizeof(caminho), "Decrescente");
    }

    //garantem que as pastas existem
    criar_diretorio("arquivo_saida");
    criar_diretorio("arquivo_saida\\Crescente");
    criar_diretorio("arquivo_saida\\Decrescente");
    criar_diretorio("arquivo_saida\\Random");

    //monta nome do arquivo
    char nome_arquivo[200];
    snprintf(nome_arquivo, sizeof(nome_arquivo),"arquivo_saida\\%s\\saida_%s_%d.txt", caminho, caminho, n);
    FILE *arquivo = fopen(nome_arquivo, "w"); //abre o arquivo
    if (arquivo == NULL) {
        printf("Erro");
        return ;
    }  
    fprintf(arquivo,"%d:\n",n); //tamanho e valores ja ordenados
        for(int i=0; i<n; i++){
        fprintf(arquivo, "%d\n", vetor[i]);
    }    
        fclose(arquivo);
}

void salvar_tempo(int n, double tempo, int tipo){
    char caminho[100]; //decide a pasta
    if (tipo == 1) {
        snprintf(caminho, sizeof(caminho), "Random");
    }    
    else if (tipo == 2) {
        snprintf(caminho, sizeof(caminho), "Crescente");
    }    
    else if(tipo==3){
        snprintf(caminho, sizeof(caminho), "Decrescente");
    }
    //garantem que as pastas existem
    criar_diretorio("arquivo_tempo");
    criar_diretorio("arquivo_tempo\\Crescente");
    criar_diretorio("arquivo_tempo\\Decrescente");
    criar_diretorio("arquivo_tempo\\Random");

    char nome_arquivo[200]; //nome do arquivo
    snprintf(nome_arquivo, sizeof(nome_arquivo),"arquivo_tempo\\%s\\tempo_%s_%d.txt",caminho, caminho, n);
    FILE *arquivo = fopen(nome_arquivo, "w"); //abre o arquivo
    if (arquivo == NULL) {
        printf("Erro");
        return;
    }  
    //escreve o numero de elementos e o tempo gasto
    fprintf(arquivo,"%d:\n",n);
    fprintf(arquivo, "Tempo de execucao: %.6f segundos", tempo);

        fclose(arquivo);
    
}
