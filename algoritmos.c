#include<stdio.h>
#include<stdlib.h>
#include<time.h>

double insertionSort(int array[],int n) {
    int i, key, j;
    clock_t start = clock(); //marca o tempo inicial
    for (i = 1; i < n; i++) { //percorre o valor a partir da segunda posição
        key = array[i]; //pega o valor atual
        j = i - 1;    
        while (j >= 0 && array[j] > key) { //enquanto não achar a posição correta
            array[j + 1] = array[j]; //desloca elementos para frente
            j = j - 1;
        }
        array[j + 1] = key; //insere o valor na posição correta
    }
    clock_t end = clock(); //marca o tempo final
    return ((double)(end - start)) / CLOCKS_PER_SEC;  //calcula o tempo em segundos
}

double selectionSort(int array[], int n) { //n é tamanho do vetor
    int i, j, min, aux; //tempo inicial
    clock_t start = clock();
    for (i = 0; i < n-1; i++) // percorre o vetor ate a ultima posição
    {
        min = i; //menor elemento 
        for (j = i+1; j < n; j++) { //procurando o menor elemento
        if(array[j] < array[min]) //encontrou
            min = j; //atualiza a posição
        }
        if (array[i] != array[min]) { //se o menor não estiver na posiçaõ correta,troca os elementos 
            aux = array[i]; //guarda o valor temporiamente
            array[i] = array[min]; //coloca o menor na posiçaõ correta
            array[min] = aux; //coloca o outro que estava comparando na posição que o menor tava
         }
    }

    clock_t end = clock(); //marca o tempo final
    return ((double)(end - start)) / CLOCKS_PER_SEC;  //calcula o tempo em segundos
}

double bubbleSort(int array[],int n){
    int i, fim, aux;
    clock_t start = clock();
    for (fim = n-1; fim > 0; --fim){ //controla o final da parte ainda não ordenada do vetor
        for (i = 0; i < fim; ++i) { //vetor ate a posição fim
            if (array[i] > array[i+1]) { //compara elementos vizinhos e troca se estiverem fora de ordem
                aux = array[i]; //guarda o valor atual temporariamente
                array[i] = array[i+1]; //menor a esquerda
                array[i+1] = aux; //maior a direita
            }      
        }  
    }

    clock_t end = clock(); //marca o tempo final
    return ((double)(end - start)) / CLOCKS_PER_SEC;  //calcula o tempo em segundos
}

double shellSort(int array[],int n){
    int i, j, value;
    int h = 1; //distancia gap
    clock_t start = clock();
    while(h < n/3) {
        h = 3*h+1; //aumenta o valor do gap
    }
    while (h > 0) { //gap maior que 0
        for(i = h; i < n; i++) { //percorre o valor
            value = array[i]; //armazena o valor atual
            j = i;
            while (j >= h && array[j - h] > value) { //desloca elementos que estao a h posições atras e são maiores que value
                array[j] = array[j - h]; //move elementos para frente
                j -=h; //vai comparando elementos a cada h posições
            }
            array[j] = value; //insere o valor na posição correta
        }
        h = h/3; //reduz o gap para refinar a ordenação
    }
    clock_t end = clock(); //marca o tempo final
    return ((double)(end - start)) / CLOCKS_PER_SEC;  //calcula o tempo em segundos
}


void merge(int array[], int left, int mid, int right) {
    int n1 = mid - left + 1; //calcula o tamanho dos dois subarrys que vai ser juntados
    int n2 = right - mid;

    int *L = (int*) malloc(n1 * sizeof(int)); //aloca esquerda
    int *R = (int*) malloc(n2 * sizeof(int)); //aloca direita

    if(L == NULL || R == NULL){ //verifica se alocação foi feita 
        printf("Erro: memoria insuficiente!\n");
        exit(1);
    }

    for(int i = 0; i < n1; i++) //copia os dados para o array esquerda
        L[i] = array[left + i];
    for(int j = 0; j < n2; j++) //copia os dados para o array direita
        R[j] = array[mid + 1 + j];

    int i = 0, j = 0, k = left; //indices inicias do array principal

    //juntas os subarrays esquerda e direta no array princial em ordem crescente
    while(i < n1 && j < n2){
        if(L[i] <= R[j])
            array[k++] = L[i++];
        else
            array[k++] = R[j++];
    }

    while(i < n1) //copia os elementos restante da esquerda se houver
        array[k++] = L[i++];
    while(j < n2)
        array[k++] = R[j++]; //copia os elementos restante da direita se houver

    //libera a memoria
    free(L);
    free(R);
}


// Função recursiva do Merge Sort divide no meio e o merge uni as partes 
void mergeSortRecursiva(int array[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2; //calcula o ponto medio
        mergeSortRecursiva(array, left, mid); //ordena a metade esquerda
        mergeSortRecursiva(array, mid + 1, right); //ordena a metade direita
        merge(array, left, mid, right); // Une as duas metades ordenadas
    }
}

//marca o tempo
double mergeSort(int array[], int n) {
    clock_t start = clock(); //marca o inicio
    mergeSortRecursiva(array, 0, n - 1); //chama a recursão para ordenar todo o array
    clock_t end = clock(); //marca o fim di temoi
    return ((double)(end - start)) / CLOCKS_PER_SEC; //calcula o tempo em segundos
}

// Quick Sort
void troca(int* a, int* b) {//função auxiliar para trocar dois elementos de lugar
    int temp = *a;
    *a = *b;
    *b = temp;
}

//pivô = primeiro elemento
int particiona_V1(int array[], int inicio, int fim) {
    int pivo = array[inicio]; //define o pivo como primeiro elemento
    int i = inicio + 1; //ponteiro que anda da esquerda para direita
    int j = fim; //ponteiro que anda da direita para esquerda
    int aux;

    while (1) {
        while (i <= fim && array[i] <= pivo) i++; //avança ate encontrar um elemento maior que o pivo
        while (array[j] > pivo) j--; //volta ate enntrar um elmeneto menor que o pivo
        if (i >= j) break;
        //troca os elementos fora do lugae
        aux = array[i];
        array[i] = array[j];
        array[j] = aux;
    }
    //coloca o pivo na posição correta
    array[inicio] = array[j];
    array[j] = pivo;
    return j;
}


void quickSortV1(int array[], int inicio, int fim) {
    while (inicio < fim) {
        int p = particiona_V1(array, inicio, fim); //encontra a posiçaõ do pivo
        //calcula o tamanho das partições
        int left_size = p - inicio;
        int right_size = fim - p;

        if (left_size < right_size) { //ordena primeiro a posição menor
            if (left_size > 0) quickSortV1(array, inicio, p - 1);
            inicio = p + 1;
        } else {
            if (right_size > 0) quickSortV1(array, p + 1, fim);
            fim = p - 1;
        }
    }
}

//Pivô = elemento do meio
int particiona_V2(int array[], int inicio, int fim) {
    int meio = (inicio + fim) / 2; //pivo com eldemento do meio
    int pivo = array[meio];
    int i = inicio, j = fim, aux;

    while (i <= j) {
        while (array[i] < pivo) i++; //avança ate achar elemento maior que o pivo
        while (array[j] > pivo) j--; //volta ate achar elemento menor que o pivo
        if (i <= j) { //se ainda n se cruzarem troca os elementos
            aux = array[i];
            array[i] = array[j];
            array[j] = aux;
            i++;
            j--;
        }
    }
    return i;//retorna aonde as partições se dividem
}

void quickSortV2(int array[], int inicio, int fim) {
    if (inicio < fim) {
        int p = particiona_V2(array, inicio, fim); //particiona o vetor
        quickSortV2(array, inicio, p - 1); //ordenada lado esquerdo
        quickSortV2(array, p, fim); //ordenada lado direito
    }
}

//Pivô = aleatório

int particiona_V3(int array[], int inicio, int fim) {
    int aleatorio = inicio + rand() % (fim - inicio + 1); //escolhe entre o inicio e o fim
    //move o pivo para o fim para ajudar na partiçõa
    int aux = array[aleatorio];
    array[aleatorio] = array[fim];
    array[fim] = aux;

    int pivo = array[fim];
    int i = inicio - 1;
    //percorre o vetor movendo os menores para esquerda
    for (int j = inicio; j < fim; j++) {
        if (array[j] <= pivo) {
            i++;
            aux = array[i];
            array[i] = array[j];
            array[j] = aux;
        }
    }
    //pivo na posição correta
    aux = array[i + 1];
    array[i + 1] = array[fim];
    array[fim] = aux;

    return i + 1; //retorna a posição final do pivo
}

void quickSortV3(int array[], int inicio, int fim) {
    if (inicio < fim) {
        int p = particiona_V3(array, inicio, fim); //particiona o pivo aleatorio
        quickSortV3(array, inicio, p - 1); //ordenada lado esquerdo
        quickSortV3(array, p + 1, fim); //ordenada lado direito
    }
}


double quickSort_V1(int array[], int n) {
    clock_t start = clock(); //tempo inicial
    quickSortV1(array, 0, n - 1); //executa o v1
    clock_t end = clock(); //marca tempo final
    return ((double)(end - start)) / CLOCKS_PER_SEC; //tempo em segundos
}

double quickSort_V2(int array[], int n) {
    clock_t start = clock(); //tempo inicial
    quickSortV2(array, 0, n - 1); //executa o v2
    clock_t end = clock(); //marca o tempo final
    return ((double)(end - start)) / CLOCKS_PER_SEC; //tempo em segundos
}

double quickSort_V3(int array[], int n) {
    srand(time(NULL)); //inicializa numeros aleatorios
    clock_t start = clock(); //tempo inicial
    quickSortV3(array, 0, n - 1); //executa o v3
    clock_t end = clock(); //marca o tempo final
    return ((double)(end - start)) / CLOCKS_PER_SEC; //tempo em segundos 
}

void heapifyMin(int v[], int n, int i){
    int menor = i;
    int esquerda = 2*i+1;
    int direita = 2*i+2;

    if(esquerda < n && v[esquerda] < v[menor]){
        menor = esquerda;
    }

    if(direita < n && v[direita] < v[menor]){
        menor = direita;
    }

    if(menor!=i){
        int aux = v[i];
        v[i] = v[menor];
        v[menor] = aux;

        heapifyMin(v,n,menor);
    }
}

void contruirMinHeap(int v[],int n){
    for (int i = n/2-1; i>=0; i--){
        heapifyMin(v,n,i);
    }
}

void heapSortMin(int v[],int n){
    contruirMinHeap(v,n);
    int i;
    for ( i = n-1; i > 0; i--) {
        int aux = v[0];
        v[0] = v[i];
        v[i] = aux;
        heapifyMin(v, i, 0);
    }
}

double heapSort(int array[], int n) {
    clock_t start = clock();  // marca o início
    heapSortMin(array, n);    // chama sua função de heap sort min
    clock_t end = clock();    // marca o fim
    return ((double)(end - start)) / CLOCKS_PER_SEC;  // tempo em segundos
}


// Retorna o menor elemento do heap (posição 0)
int heapMinimum(int v[], int n) {
    if (n <= 0) {
        printf("Heap vazio!\n");
        return -1;
    }
    return v[0];
}

int heapExtractMin(int v[], int *n) {
    if (*n <= 0) {
        printf("Heap vazio!\n");
        return -1;
    }

    int min = v[0];          // menor elemento
    v[0] = v[*n - 1];        // move o último para a raiz
    (*n)--;                  // reduz tamanho lógico
    heapifyMin(v, *n, 0);    // restaura heap

    return min;
}

void heapIncreaseKey(int v[], int n, int indice, int novoValor) {
    if (indice < 0 || indice >= n) {
        printf("Índice inválido!\n");
        return;
    }
    if (novoValor < v[indice]) {
        printf("Erro: novo valor é menor que o atual!\n");
        return;
    }

    v[indice] = novoValor;
    heapifyMin(v, n, indice);        // reequilibra heap
}

void maxHeapInsert(int v[], int *n, int valor) {
    (*n)++;
    v[*n - 1] = valor;

    // Sobe o elemento corrigindo heap
    int i = (*n) - 1;
    int pai = (i - 1) / 2;

    while (i > 0 && v[i] < v[pai]) {
        int aux = v[i];
        v[i] = v[pai];
        v[pai] = aux;

        i = pai;
        pai = (i - 1) / 2;
    }
}
