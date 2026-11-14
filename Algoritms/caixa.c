#include <stdio.h>

#define N 5               // tipos de cedula
#define COLS (N + 1)      // coluna 0 = valor liberado, colunas 1...N = notas
#define MAX_HIST 100      // maximo de saques guardados

// Troca dois inteiros usando ponteiros
void troca(int *a, int *b)
{
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

// Troca duas linhas inteiras da matriz com ponteiros
void troca_linhas(int *a, int *b, int n)
{
    for (int i = 0; i < n; i++)
        troca(&a[i], &b[i]);
}

// ordena as cedulas da maior para a menor com bublsort, levando a quantidade junto
void bubble_sort_desc(int *valor, int *qtd, int n)
{
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (valor[j] < valor[j + 1]) {
                troca(&valor[j], &valor[j + 1]);
                troca(&qtd[j], &qtd[j + 1]);
            }
        }
    }
}

// Bubble sort na matriz: ordena os saques pelo valor liberado (coluna 0), do maior pro menor
void bubble_sort_hist(int hist[][COLS], int total)
{
    for (int i = 0; i < total - 1; i++) {
        for (int j = 0; j < total - 1 - i; j++) {
            if (hist[j][0] < hist[j + 1][0])
                troca_linhas(hist[j], hist[j + 1], COLS);
        }
    }
}

// Le as quantidades de notas do arquivo, vai retornar 1 se dar certo
int ler_notas(const char *nome, int *qtd, int n)
{
    FILE *arq = fopen(nome, "r");

    if (arq == NULL)
        return 0;

    for (int i = 0; i < n; i++) {
        if (fscanf(arq, "%d", &qtd[i]) != 1) {
            fclose(arq);
            return 0;
        }
    }

    fclose(arq);
    return 1;
}

// Grava as quantidades de notas no arquivo, vai retornar 1 se dar certo
int gravar_notas(const char *nome, const int *qtd, int n)
{
    FILE *arq = fopen(nome, "w");

    if (arq == NULL)
        return 0;

    for (int i = 0; i < n; i++)
        fprintf(arq, "%d ", qtd[i]);
    fprintf(arq, "\n");

    fclose(arq);
    return 1;
}

// Carrega o historico de saques para a matriz e retorna quantos saques foram lidos

int carregar_historico(const char *nome, int hist[][COLS], int max)
{
    FILE *arq = fopen(nome, "r");
    int total = 0;

    if (arq == NULL)
        return 0;

    while (total < max) {
        int ok = 1;

        for (int c = 0; c < COLS; c++) {
            if (fscanf(arq, "%d", &hist[total][c]) != 1) {
                ok = 0;
                break;
            }
        }

        if (!ok)
            break;

        total++;
    }

    fclose(arq);
    return total;
}

// Grava o historico de saques (linha)
int gravar_historico(const char *nome, int hist[][COLS], int total)
{
    FILE *arq = fopen(nome, "w");

    if (arq == NULL)
        return 0;

    for (int i = 0; i < total; i++) {
        for (int c = 0; c < COLS; c++)
            fprintf(arq, "%d ", hist[i][c]);
        fprintf(arq, "\n");
    }

    fclose(arq);
    return 1;
}

// Mostra a matriz de saques com cabecalho
void imprimir_historico(int hist[][COLS], int total, const int *valor)
{
    printf("\n  #  Liberado");
    for (int i = 0; i < N; i++)
        printf("  R$%-3d", valor[i]);
    printf("\n");

    for (int l = 0; l < total; l++) {
        printf("%3d  %8d", l + 1, hist[l][0]);
        for (int c = 1; c < COLS; c++)
            printf("  %5d", hist[l][c]);
        printf("\n");
    }
}

// Calcula quantas notas de cada tipo serao liberadas.
// O resultado vai pro vetor saque e o que sobra vai pra *resto
void calcular_saque(int val, const int *valor, const int *qtd,
                    int *saque, int n, int *resto)
{
    *resto = val;

    for (int i = 0; i < n; i++) {
        saque[i] = *resto / valor[i];

        if (saque[i] > qtd[i])
            saque[i] = qtd[i];

        *resto -= saque[i] * valor[i];
    }
}

int main()
{
    // registra a ordem dos numeros do arquivo (cem cinquenta vinte dez cinco)
    int valor[N] = {100, 50, 20, 10, 5};
    int qtd[N];
    int saque[N];
    int hist[MAX_HIST][COLS];
    int total_hist;
    int val, resto, saldo = 0;

    if (!ler_notas("notas.txt", qtd, N)) {
        printf("Erro ao ler o arquivo de notas.");
        return 1;
    }

    total_hist = carregar_historico("historico.txt", hist, MAX_HIST);

    // Garante a ordem decrescente pro calculo nao dar pau
    bubble_sort_desc(valor, qtd, N);

    for (int i = 0; i < N; i++)
        saldo += valor[i] * qtd[i];

    printf("Saldo disponivel: %d\n", saldo);
    printf("Saques anteriores: %d\n", total_hist);
    printf("\nQual valor deseja sacar?\n");
    scanf("%d", &val);

    if (val > saldo) {
        printf("Valor digitado maior que o saldo atual.");
        return 0;
    }

    if (val <= 0) {
        printf("Valor invalido.");
        return 0;
    }

    calcular_saque(val, valor, qtd, saque, N, &resto);

    for (int i = 0; i < N; i++)
        qtd[i] -= saque[i];

    if (!gravar_notas("notas.txt", qtd, N)) {
        printf("Erro ao atualizar o arquivo de notas.");
        return 1;
    }

    saldo -= (val - resto);

    printf("\nNotas a receber:");
    for (int i = 0; i < N; i++)
        printf("\nNotas de %d: %d", valor[i], saque[i]);

    printf("\nNao foi possivel processar %d reais.", resto);
    printf("\nSaldo final: %d\n", saldo);

    // Registra o saque
    if (val - resto > 0 && total_hist < MAX_HIST) {
        hist[total_hist][0] = val - resto;
        for (int i = 0; i < N; i++)
            hist[total_hist][i + 1] = saque[i];
        total_hist++;

        if (!gravar_historico("historico.txt", hist, total_hist))
            printf("Erro ao gravar o historico.\n");
    }

    printf("\n=== Historico de saques ===");
    imprimir_historico(hist, total_hist, valor);

    // Copia a matriz e ordena a copia por valor
    int copia[MAX_HIST][COLS];

    for (int l = 0; l < total_hist; l++)
        for (int c = 0; c < COLS; c++)
            copia[l][c] = hist[l][c];

    bubble_sort_hist(copia, total_hist);

    printf("\n=== Saques do maior para o menor valor ===");
    imprimir_historico(copia, total_hist, valor);

    return 0;
}