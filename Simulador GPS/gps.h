#include <stdbool.h>

typedef struct aresta {
    int destino;
    float distancia;
    struct aresta *prox;
} Aresta;

typedef struct vertice {
    char endereco[100];
    Aresta *lista;
    bool cadastrado;
} Vertice;

typedef struct grafo {
    int numVertices;
    Vertice *vertices;
} Grafo;

void limparBuffer();
int lerInteiro(const char *mensagem);
void lerString(const char *mensagem, char *destino, int tamanho);
void converterMaiusculo(char *texto);

Grafo *criarGrafo();
void cadastrarEndereco(Grafo *g, int id, char endereco[]);
void inserirAresta(Grafo *g, int origem, int destino);
void criarConexao(Grafo *g, int origem, int destino);
void encontrarCaminho(Grafo *g, int origem, int destino);
void liberarGrafo(Grafo **g);