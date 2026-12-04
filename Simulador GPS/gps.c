#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#include "gps.h"

#define NUM_VERTICES 5

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int lerInteiro(const char *mensagem) {
    printf("%s", mensagem);
    int n;
    while (scanf("%d", &n) != 1) {
        printf("Entrada invalida!\n%s", mensagem);
        limparBuffer();
    }
    limparBuffer();
    return n;
}

void lerString(const char *mensagem, char *destino, int tamanho) {
    printf("%s", mensagem);
    fgets(destino, tamanho, stdin);
    int pos = strcspn(destino, "\n");
    (pos != -1) ? destino[pos] = '\0' : printf("Erro ao ler texto!\n");
}

void converterMaiusculo(char *texto) {
    for (int i = 0; texto[i] != '\0'; i++) {
        if (texto[i] >= 'a' && texto[i] <= 'z') texto[i] -= 32;
    }
}

Grafo *criarGrafo() {
    Grafo *g = malloc(sizeof(Grafo));
    if (!g) return NULL;
    g->numVertices = NUM_VERTICES;
    g->vertices = malloc(NUM_VERTICES*sizeof(Vertice));
    if (!(g->vertices)) {
        free(g);
        return NULL;
    }
    for (int i = 0; i < NUM_VERTICES; i++) {
        g->vertices[i].lista = NULL;
        g->vertices[i].cadastrado = false;
    }
    return g;
}

void cadastrarEndereco(Grafo *g, int id, char endereco[]) {
    if (id < 0 || id >= g->numVertices) {
        printf("Ponto invalido!\n");
        return;
    }
    if (g->vertices[id].cadastrado) {
        printf("Ponto ja cadastrado!\n");
        return;
    }
    strcpy(g->vertices[id].endereco, endereco);
    g->vertices[id].cadastrado = true;
    printf("Endereco cadastrado com sucesso!\n#%d. %s\n", id, endereco);
}

void inserirAresta(Grafo *g, int origem, int destino) {
    Aresta *nova = malloc(sizeof(Aresta));
    nova->destino = destino;
    nova->prox = g->vertices[origem].lista;
    g->vertices[origem].lista = nova;
}

void criarConexao(Grafo *g, int origem, int destino) {
    inserirAresta(g, origem, destino);
    inserirAresta(g, destino, origem);
    printf("Conexao %d <-> %d criada com sucesso!\n", origem, destino);
}

void encontrarCaminho(Grafo *g, int origem, int destino) {
    bool visitado[g->numVertices];
    int anterior[g->numVertices];
    int fila[g->numVertices];
    for (int i = 0; i < g->numVertices; i++) {
        visitado[i] = false;
        anterior[i] = -1;
    }
    int inicio = 0, fim = 0;
    fila[fim++] = origem;
    visitado[origem] = 1;
    while (inicio < fim) {
        int atual = fila[inicio++];
        if (atual == destino) break;
        Aresta *aux = g->vertices[atual].lista;
        while (aux) {
            int vizinho = aux->destino;
            if (!visitado[vizinho]) {
                visitado[vizinho] = true;
                anterior[vizinho] = atual;
                fila[fim++] = vizinho;
            }
            aux = aux->prox;
        }
    }
    if (!visitado[destino]) {
        printf("Caminho inexistente!\n");
        return;
    }
    int caminho[g->numVertices];
    int tamanho = 0;
    int atual = destino;
    while (atual != -1) {
        caminho[tamanho++] = atual;
        atual = anterior[atual];
    }
    printf("Caminho encontrado!\n");
    for (int i = tamanho - 1; i >= 0; i--) {
        printf("%s", g->vertices[caminho[i]].endereco);
        if (i > 0) printf(" -> ");
    }
    printf("\n");
}

void liberarGrafo(Grafo **g) {
    for (int i = 0; i < (*g)->numVertices; i++) {
        Aresta *p = (*g)->vertices[i].lista;
        while (p) {
            Aresta *temp = p;
            p = p->prox;
            free(temp);
        }
    }
    free((*g)->vertices);
    free(*g);
    *g = NULL;
}