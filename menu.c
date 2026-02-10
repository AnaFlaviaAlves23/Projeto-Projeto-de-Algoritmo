#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<math.h>
#include"arrays.c"
#include"algoritmos.c"
#include"diretorios.c"

void menu(){
    int opcao,tipoordenacao,tipoentrada;
    int *array;
    double tempo;

    printf("Menu\n");
    printf("1-INSERT SORT\n");
    printf("2-SELECTION SORT\n");
    printf("3-BUBBLE SORT\n");
    printf("4-SHELL SORT\n");
    printf("5-MERGE SORT\n");
    printf("6-QUICK SORT V1\n");
    printf("7-QUICK SORT V2\n");
    printf("8-QUICK SORT V3\n");
    printf("9-HEAP SORT\n");
    printf("10-Sair\n");
    printf("Escolha uma opcao:");
    scanf("%d",&opcao);
    
    if(opcao==10){ //caso vc quer sair
        printf("VC SAIU");
        exit(0);
    }
    switch(opcao){
        case 1:
            printf("\nVc escolheu INSERT SORT\n\n");
            printf("1- Random\n");
            printf("2- Crescente\n");
            printf("3- Descrescente\n");
            break;

        case 2:
            printf("\nVc escolheu SELECTION SORT\n\n");
            printf("1- Random\n");
            printf("2- Crescente\n");
            printf("3- Descrescente\n");
            break;

        case 3:
            printf("\nVc escolheu BUBBLE SORT\n\n");
            printf("1- Random\n");
            printf("2- Crescente\n");
            printf("3- Descrescente\n");
            break;

        case 4:
            printf("\nVc escolheu SHELL SORT\n\n");
            printf("1- Random\n");
            printf("2- Crescente\n");
            printf("3- Descrescente\n");
            break;

        case 5:
            printf("\nVc escolheu MERGE SORT\n\n");
            printf("1- Random\n");
            printf("2- Crescente\n");
            printf("3- Desscrescente\n");
            break;
        
        case 6:
            printf("\nVc escolheu QUICK SORT V1\n\n");
            printf("1- Random\n");
            printf("2- Crescente\n");
            printf("3- Descrescente\n");
            break; 

        case 7:
            printf("\nVc escolheu QUICK SORT V2\n\n");
            printf("1- Random\n");
            printf("2- Crescente\n");
            printf("3- Descrescente\n");
            break;    
        
        case 8:
            printf("\nVc escolheu QUICK SORT V3\n\n");
            printf("1- Random\n");
            printf("2- Crescente\n");
            printf("3- Descrescente\n");
            break; 

        case 9:
            printf("\nVc escolheu HEAP SORT\n\n");
            printf("1- Random\n");
            printf("2- Crescente\n");
            printf("3- Descrescente\n");
            break; 

        default:
            printf("ERRO");
    }
    //random,crescente,decrescente
    printf("Escolha o tipo de ordenacao:");
    scanf("%d", &tipoordenacao);

    //tamanho
    printf("\nEscolha o tipo de entrada: 10,100,1000,10000,100000,1000000: ");
    scanf("%d", &tipoentrada);
    

    switch(tipoordenacao){
        case 1:
            array = entrada_random(tipoentrada);
            break;
         case 2:
            array = entrada_crescente(tipoentrada);
            break;
        case 3:
            array = entrada_decrescente(tipoentrada);
            break;
    }
    //salva vetor antes da ordenação
    salvar_entrada(array, tipoentrada, tipoordenacao);

    switch(opcao){ //executa algoritmo
        case 1:tempo = insertionSort(array, tipoentrada);
        break;
        case 2:tempo = selectionSort(array, tipoentrada);
        break;
        case 3:tempo = bubbleSort(array, tipoentrada);
        break;
        case 4:tempo = shellSort(array, tipoentrada);
        break;
        case 5:tempo = mergeSort(array, tipoentrada);
        break;
        case 6:tempo = quickSort_V1(array, tipoentrada);
        break;
        case 7:tempo = quickSort_V2(array, tipoentrada);
        break;
        case 8:tempo = quickSort_V3(array, tipoentrada);
        break;
        case 9:tempo = heapSort(array, tipoentrada);
    }
    
    // salva saida e tempo
    salvar_saida(array,tipoentrada,tipoordenacao);
    salvar_tempo(tipoentrada,tempo,tipoordenacao);

    free(array);
    printf("\nOrdenacao concluida e arquivos salvos\n");
}

void menu_fila_prioridade() {
    int n, escolha, indice, valor, min;
    int *heap;

    printf("\nDigite o tamanho inicial do vetor: ");
    scanf("%d", &n);

    heap = entrada_random(n);
    printf("\nHeap antes da construcao:\n");
    for (int i = 0; i < n; i++) printf("%d ", heap[i]);

    contruirMinHeap(heap, n);
    printf("\n\nHeap Min construido:\n");
    for (int i = 0; i < n; i++) printf("%d ", heap[i]);

    do {
        printf("\n\n===== MENU FILA DE PRIORIDADE =====\n");
        printf("1 - Mostrar menor elemento (HEAP_MINIMUM)\n");
        printf("2 - Extrair menor elemento (HEAP_EXTRACT_MIN)\n");
        printf("3 - Aumentar chave (HEAP_INCREASE_KEY)\n");
        printf("4 - Inserir novo elemento (MAX_HEAP_INSERT)\n");
        printf("0 - Voltar ao menu principal\n");
        printf("Escolha: ");
        scanf("%d", &escolha);

        switch(escolha) {
            case 1:
                min = heapMinimum(heap, n);
                printf("Menor elemento: %d\n", min);
                break;
            
            case 2:
                min = heapExtractMin(heap, &n);
                printf("Elemento extraido: %d\n", min);
                break;

            case 3:
                printf("Informe o indice: ");
                scanf("%d", &indice);
                printf("Informe o novo valor: ");
                scanf("%d", &valor);
                heapIncreaseKey(heap, n, indice, valor);
                break;

            case 4:
                printf("Informe o valor para inserir: ");
                scanf("%d", &valor);
                maxHeapInsert(heap, &n, valor);
                break;

            case 0:
                printf("Retornando...\n");
                break;

            default:
                printf("Opção invalida!\n");
        }

        printf("\nHeap Atual:\n");
        for (int i = 0; i < n; i++) printf("%d ", heap[i]);

    } while (escolha != 0);

    free(heap);
}


int main() {
    int escolha;
    srand(time(NULL));

    do {
        printf("\nSISTEMA DE ORDENACAO\n");
        printf("1 - Menu de Ordenacoes\n");
        printf("2 - Menu Filas de Prioridade (Min-Heap)\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &escolha);

        switch(escolha) {
            case 1: menu(); break;
            case 2: menu_fila_prioridade(); break;
            case 0: printf("Saindo...\n"); break;
            default: printf("Opção invalida!\n");
        }
    } while (escolha != 0);

    return 0;
}



