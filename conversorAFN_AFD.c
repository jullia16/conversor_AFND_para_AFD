#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 200
#define MAX_TOKENS 50
#define TOK_LEN 20

typedef struct {
    char origem[TOK_LEN];
    char simbolo;
    char destino[TOK_LEN];
} Transicao;

int tokenPresente(const char *set, const char *token) {
    if (set[0] == '\0') return 0;
    const char *p = set;
    size_t tlen = strlen(token);
    while ((p = strstr(p, token)) != NULL) {
        int okAntes = (p == set) || (*(p - 1) == ',');
        int okDepois = (*(p + tlen) == ',' || *(p + tlen) == '\0');
        if (okAntes && okDepois) return 1;
        p += 1;
    }
    return 0;
}

void adicionarTokenOrdenado(char *set, const char *token) {
    if (tokenPresente(set, token)) return;
    
    char tokens[MAX_TOKENS][TOK_LEN];
    int count = 0;
    if (set[0] != '\0') {
        char aux[MAX];
        strncpy(aux, set, MAX-1); aux[MAX-1]=0;
        char *tok = strtok(aux, ",");
        while (tok && count < MAX_TOKENS) {
            strncpy(tokens[count++], tok, TOK_LEN-1);
            tokens[count-1][TOK_LEN-1] = 0;
            tok = strtok(NULL, ",");
        }
    }

    if (count < MAX_TOKENS) {
        strncpy(tokens[count++], token, TOK_LEN-1);
        tokens[count-1][TOK_LEN-1] = 0;
    }

    qsort(tokens, count, sizeof(tokens[0]), (int(*)(const void*,const void*)) strcmp);

    set[0] = '\0';
    for (int i = 0; i < count; i++) {
        if (i) strncat(set, ",", MAX - strlen(set) - 1);
        strncat(set, tokens[i], MAX - strlen(set) - 1);
    }
}

void imprimirConjunto(const char *set) {
    if (set[0] == '\0') {
        printf("{}");
        return;
    }
    printf("{");
    printf("%s", set);
    printf("}");
}

int main() {
    int numEstados, numSimbolos, numTrans;
    char simbolos[MAX];
    Transicao trans[MAX];
    char estados[MAX][TOK_LEN];
    char estadoInicial[TOK_LEN];
    char estadosFinais[MAX];

    printf("CONVERSOR AFND para AFD\n");

    printf("Quantos estados tem o AFND? ");
    scanf("%d", &numEstados);
    printf("Digite os estados (ex: q0 q1 q2): ");
    for (int i = 0; i < numEstados; i++) scanf("%s", estados[i]);

    printf("Quantos simbolos tem o alfabeto? ");
    scanf("%d", &numSimbolos);
    printf("Digite os simbolos (ex: a b): ");
    for (int i = 0; i < numSimbolos; i++) scanf(" %c", &simbolos[i]);

    printf("Quantas transicoes tem o AFND? ");
    scanf("%d", &numTrans);
    printf("Informe as transicoes no formato de origem, simbolo e destino (Ex: q0 a q1)\n");
    for (int i = 0; i < numTrans; i++) {
        printf("Transicao %d: ", i + 1);
        scanf("%s %c %s", trans[i].origem, &trans[i].simbolo, trans[i].destino);
        printf("→ Leitura: δ(%s, %c) = %s\n", trans[i].origem, trans[i].simbolo, trans[i].destino);
    }

    printf("Digite o estado inicial: ");
    scanf("%s", estadoInicial);

    printf("Digite os estados finais (ex: q1 q2, sem virgula): ");
    getchar();
    fgets(estadosFinais, sizeof(estadosFinais), stdin);
    estadosFinais[strcspn(estadosFinais, "\n")] = 0;

    char estadosAFD[MAX][MAX];
    int qtdAFD = 0;
    char finaisAFD[MAX][MAX];
    int qtdFinaisAFD = 0;

    estadosAFD[qtdAFD][0] = '\0';
    adicionarTokenOrdenado(estadosAFD[qtdAFD], estadoInicial);
    qtdAFD++;

    for (int i = 0; i < qtdAFD; i++) {
        char atual[MAX];
        strncpy(atual, estadosAFD[i], MAX-1);
        atual[MAX-1]=0;

        for (int s = 0; s < numSimbolos; s++) {
            char destino[MAX] = "";
            for (int t = 0; t < numTrans; t++) {
                if (tokenPresente(atual, trans[t].origem) && trans[t].simbolo == simbolos[s]) {
                    adicionarTokenOrdenado(destino, trans[t].destino);
                }
            }

            if (destino[0] == '\0') continue;

            int existe = 0;
            for (int e = 0; e < qtdAFD; e++) if (strcmp(estadosAFD[e], destino) == 0) { existe = 1; break; }
            if (!existe) {
                strncpy(estadosAFD[qtdAFD], destino, MAX-1);
                estadosAFD[qtdAFD][MAX-1]=0;
                qtdAFD++;
            }
        }
    }

    for (int i = 0; i < qtdAFD; i++) {
        char aux[MAX];
        strncpy(aux, estadosFinais, MAX-1); aux[MAX-1]=0;
        char *tok = strtok(aux, " ");
        int isFinal = 0;
        while (tok) {
            if (tokenPresente(estadosAFD[i], tok)) { isFinal = 1; break; }
            tok = strtok(NULL, " ");
        }
        if (isFinal) {
            strncpy(finaisAFD[qtdFinaisAFD++], estadosAFD[i], MAX-1);
        }
    }

    printf("\nQUINTUPLA DO AFD\n");
    printf("Q' = { ");
    for (int i = 0; i < qtdAFD; i++) {
        imprimirConjunto(estadosAFD[i]);
        printf(" ");
    }
    printf("}\n");

    printf("Σ = { ");
    for (int i = 0; i < numSimbolos; i++) printf("%c ", simbolos[i]);
    printf("}\n");

    printf("q0' = ");
    imprimirConjunto(estadosAFD[0]);
    printf("\n");

    printf("F' = { ");
    for (int i = 0; i < qtdFinaisAFD; i++) {
        imprimirConjunto(finaisAFD[i]);
        printf(" ");
    }
    printf("}\n");

    printf("\nTransicoes do AFD (δ'):\n");
    for (int i = 0; i < qtdAFD; i++) {
        for (int s = 0; s < numSimbolos; s++) {
            char destino[MAX] = "";
            for (int t = 0; t < numTrans; t++) {
                if (tokenPresente(estadosAFD[i], trans[t].origem) && trans[t].simbolo == simbolos[s]) {
                    adicionarTokenOrdenado(destino, trans[t].destino);
                }
            }
            if (destino[0] != '\0') {
                printf("δ'(");
                imprimirConjunto(estadosAFD[i]);
                printf(", %c) = ", simbolos[s]);
                imprimirConjunto(destino);
                printf("\n");
            }
        }
    }

    return 0;
}
