#include <iostream>
#include <stdexcept>
#include "jogo.h"

static int lerInt(const char* prompt, int minVal, int maxVal) {
    while (true) {
        std::cout << prompt;
        std::string s;
        std::cin >> s;
        try {
            int v = std::stoi(s);
            if (v >= minVal && v <= maxVal) return v;
            std::cout << "Digite um valor entre " << minVal << " e " << maxVal << ".\n";
        } catch (...) {
            std::cout << "Entrada invalida.\n";
        }
    }
}

int main() {
    std::cout << "=== JOGO DA MEMORIA ===\n\n";

    std::cout << "Modo de jogo:\n";
    std::cout << "  1 - Solo\n";
    std::cout << "  2 - Humano x IA\n";
    int modo = lerInt("Escolha: ", 1, 2);

    std::cout << "\nTamanho do tabuleiro:\n";
    std::cout << "  1 - 4x4  (8 pares)\n";
    std::cout << "  2 - 4x6  (12 pares)\n";
    std::cout << "  3 - 6x6  (18 pares)\n";
    int tam = lerInt("Escolha: ", 1, 3);

    int linhas, colunas;
    if      (tam == 1) { linhas = 4; colunas = 4; }
    else if (tam == 2) { linhas = 4; colunas = 6; }
    else               { linhas = 6; colunas = 6; }

    try {
        Jogo jogo(linhas, colunas, modo == 1 ? ModoJogo::SOLO : ModoJogo::HUMANO_VS_IA);
        jogo.rodar();
    } catch (const std::exception& e) {
        std::cerr << "Erro: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
