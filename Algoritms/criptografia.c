/*
 * CRIPTOGRAFIA EM DUAS CAMADAS
 * Integrante: Lucas Fortes de Melo - RGM 46761977
 *
 * Camada 1: Cifra de Cesar (deslocamento fixo SHIFT, circular no alfabeto)
 * Camada 2: deslocamento dinamico por posicao, usando uma sequencia
 *           numerica (PA, PG, Fibonacci ou Primos): letra i anda seq[i]
 *
 * Arquivos gerados:
 *  log_execucao.txt           - um registro por letra processada
 *  resultado_criptografia.txt - palavra codificada e parametros usados
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LETRAS 15   /* tamanho maximo da palavra */
#define TAM_LINHA 64    /* tamanho do buffer de leitura */
#define ALFABETO 26     /* letras de 'a' a 'z' */
#define SHIFT_MIN 0     /* menor SHIFT aceito */
#define SHIFT_MAX 25    /* maior SHIFT aceito (26 daria a volta completa) */
#define SEQ_PA 1
#define SEQ_PG 2
#define SEQ_FIBONACCI 3
#define SEQ_PRIMOS 4
#define ARQ_LOG "log_execucao.txt"
#define ARQ_RESULTADO "resultado_criptografia.txt"

/* Prototipos */
int ehPrimo(int n);
int ler_linha(char *linha, int tam);
int ler_palavra(char *palavra);
int ler_inteiro_faixa(const char *pergunta, int min, int max, int *valor);
void gerar_sequencia(int tipo, int *seq, int n);
int camada_cesar(int letra, int shift);
int camada_sequencia(int letra, int termo);
int gravar_arquivos(const char *palavra, const char *cifra, const int *seq,
                    int shift, int tipo, int n);

/* Verifica se n e primo */
int ehPrimo(int n)
{
    if (n < 2)
        return 0;
    for (int d = 2; d * d <= n; d++)
        if (n % d == 0)
            return 0;
    return 1;
}

/* Le uma linha do teclado sem o '\n' final e descarta o excesso, se houver.
   Retorna 0 no fim da entrada. */
int ler_linha(char *linha, int tam)
{
    if (fgets(linha, tam, stdin) == NULL)
        return 0;
    if (strchr(linha, '\n') == NULL) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
            ; /* descarta o resto da linha */
    }
    linha[strcspn(linha, "\n")] = '\0';
    return 1;
}

/* Le e valida a palavra: de 1 a MAX_LETRAS letras, sem acentos, numeros
   ou simbolos. Converte para minusculas. Retorna 0 no fim da entrada. */
int ler_palavra(char *palavra)
{
    char linha[TAM_LINHA];

    while (1) {
        printf("Palavra secreta (ate %d letras, sem acentos): ", MAX_LETRAS);
        if (!ler_linha(linha, TAM_LINHA))
            return 0;

        int n = (int)strlen(linha);
        if (n == 0) {
            printf("Erro: a palavra nao pode ser vazia.\n");
            continue;
        }
        if (n > MAX_LETRAS) {
            printf("Erro: a palavra tem %d letras, o maximo e %d.\n", n, MAX_LETRAS);
            continue;
        }
        int valida = 1;
        for (int i = 0; i < n; i++) {
            if (!isalpha((unsigned char)linha[i])) {
                valida = 0;
                break;
            }
        }
        if (!valida) {
            printf("Erro: use somente letras de A a Z, sem acentos, numeros ou simbolos.\n");
            continue;
        }
        for (int i = 0; i < n; i++)
            palavra[i] = (char)tolower((unsigned char)linha[i]);
        palavra[n] = '\0';
        return 1;
    }
}

/* Le um inteiro entre min e max, repetindo a pergunta ate ser valido.
   Retorna 0 no fim da entrada. */
int ler_inteiro_faixa(const char *pergunta, int min, int max, int *valor)
{
    char linha[TAM_LINHA];
    char *fim;

    while (1) {
        printf("%s", pergunta);
        if (!ler_linha(linha, TAM_LINHA))
            return 0;
        long v = strtol(linha, &fim, 10);
        if (fim == linha || *fim != '\0') {
            printf("Erro: digite apenas um numero inteiro.\n");
        } else if (v < min || v > max) {
            printf("Erro: o valor deve estar entre %d e %d.\n", min, max);
        } else {
            *valor = (int)v;
            return 1;
        }
    }
}

/* Gera n termos da sequencia escolhida (um termo por letra) */
void gerar_sequencia(int tipo, int *seq, int n)
{
    int p = 2; /* candidato a primo, usado so na sequencia de primos */

    for (int i = 0; i < n; i++) {
        if (tipo == SEQ_PA) {
            seq[i] = 1 + 2 * i;                          /* a1=1, r=2 */
        } else if (tipo == SEQ_PG) {
            seq[i] = 1 << i;                             /* a1=1, q=2 */
        } else if (tipo == SEQ_FIBONACCI) {
            seq[i] = (i < 2) ? 1 : seq[i - 1] + seq[i - 2];
        } else {                                         /* primos */
            while (!ehPrimo(p))
                p++;
            seq[i] = p++;
        }
    }
}

/* Camada 1: Cesar. Desloca a letra (0 a 25) em shift posicoes, com volta */
int camada_cesar(int letra, int shift)
{
    return (letra + shift) % ALFABETO;
}

/* Camada 2: desloca a letra (0 a 25) pelo termo da sequencia, com volta */
int camada_sequencia(int letra, int termo)
{
    return (letra + termo) % ALFABETO;
}

/* Grava o log por letra e o resultado final. Retorna 1 se deu certo. */
int gravar_arquivos(const char *palavra, const char *cifra, const int *seq,
                    int shift, int tipo, int n)
{
    FILE *log = fopen(ARQ_LOG, "w");
    if (log == NULL) {
        printf("Erro: nao foi possivel criar %s.\n", ARQ_LOG);
        return 0;
    }
    for (int i = 0; i < n; i++)
        fprintf(log, "Letra %c | seq=%d | deslocamento=%d -> %c\n",
                palavra[i], seq[i], shift + seq[i], cifra[i]);
    fclose(log);

    FILE *saida = fopen(ARQ_RESULTADO, "w");
    if (saida == NULL) {
        printf("Erro: nao foi possivel criar %s.\n", ARQ_RESULTADO);
        return 0;
    }
    fprintf(saida, "Palavra codificada: %s | SHIFT: %d | Tipo: %d | Letras: %d\n",
            cifra, shift, tipo, n);
    fclose(saida);
    return 1;
}

int main(void)
{
    char palavra[MAX_LETRAS + 1], cifra[MAX_LETRAS + 1];
    int seq[MAX_LETRAS];
    int shift, tipo;

    /* Entradas */
    if (!ler_palavra(palavra))
        return 1;
    if (!ler_inteiro_faixa("SHIFT (Cifra de Cesar, 0 a 25): ",
                           SHIFT_MIN, SHIFT_MAX, &shift))
        return 1;
    if (!ler_inteiro_faixa("Sequencia (1-PA 2-PG 3-Fibonacci 4-Primos): ",
                           SEQ_PA, SEQ_PRIMOS, &tipo))
        return 1;

    int n = (int)strlen(palavra);
    gerar_sequencia(tipo, seq, n);

    /* Camada 1 (Cesar) e depois Camada 2 (sequencia), letra por letra */
    for (int i = 0; i < n; i++) {
        int letra = palavra[i] - 'a';                    /* 'a'=0 ... 'z'=25 */
        letra = camada_cesar(letra, shift);
        letra = camada_sequencia(letra, seq[i]);
        cifra[i] = (char)(letra + 'a');
    }
    cifra[n] = '\0';

    printf("Palavra criptografada: %s\n", cifra);

    if (!gravar_arquivos(palavra, cifra, seq, shift, tipo, n))
        return 1;
    return 0;
}
