#include <stdio.h>
#include <stdbool.h>

#include "gps.h"

#define NUM_VERTICES 5

int main() {
    printf("====== SIMULADOR DE GPS ======\n");
    printf("======= RENATO BRESSAN =======\n");
    Grafo *mapa = criarGrafo();
    char endereco[100];
    int id, origem, destino;
    while (true) {
        printf("1. Cadastrar endereco\n");
        printf("2. Criar conexao entre pontos\n");
        printf("3. Buscar rota entre pontos\n");
        printf("0. Encerrar programa\n");
        int opcao = lerInteiro("Insira uma das opcoes acima: ");
        switch (opcao) {
            case 1:
                lerString("Insira o nome do endereco: ", endereco, 100);
                converterMaiusculo(endereco);
                id = lerInteiro("Insira o ID do endereco: ");
                cadastrarEndereco(mapa, id, endereco);
                break;
            case 2:
                origem = lerInteiro("Insira o ID do ponto de origem: ");
                while (origem < 0 || origem >= NUM_VERTICES) {
                    printf("Valor invalido!\n");
                    origem = lerInteiro("Insira o ID do ponto de origem: ");
                }
                destino = lerInteiro("Insira o ID do ponto de destino: ");
                while (destino < 0 || destino >= NUM_VERTICES) {
                    printf("Valor invalido!\n");
                    destino = lerInteiro("Insira o ID do ponto de destino: ");
                }
                criarConexao(mapa, origem, destino);
                break;
            case 3:
                origem = lerInteiro("Insira o ID do ponto de origem: ");
                while (origem < 0 || origem >= NUM_VERTICES) {
                    printf("Valor invalido!\n");
                    origem = lerInteiro("Insira o ID do ponto de origem: ");
                }
                destino = lerInteiro("Insira o ID do ponto de destino: ");
                while (destino < 0 || destino >= NUM_VERTICES) {
                    printf("Valor invalido!\n");
                    destino = lerInteiro("Insira o ID do ponto de destino: ");
                }
                encontrarCaminho(mapa, origem, destino);
                break;
            case 0: break;
            default: printf("Opcao invalida!\n");
        }
        if (opcao == 0) {
            printf("Encerrando o programa...\n");
            break;
        }
    }
    liberarGrafo(&mapa);
    return 0;
}