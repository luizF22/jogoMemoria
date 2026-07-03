#pragma once

#include "tabuleiro.h"
#include "historico.h"
#include "memoria.h"
#include "ia.h"

enum class ModoJogo { SOLO, HUMANO_VS_IA };

class Jogo {
public:
    Jogo(int linhas, int colunas, ModoJogo modo);

    void rodar(); // loop principal

private:
    // --- turno humano ---
    bool turnoHumano();          // retorna false se o jogador pediu undo
    int  lerPosicao(const char* prompt) const;

    // --- turno IA ---
    void turnoIA();

    // --- logica comum ---
    bool processarPar(int posA, int posB, int jogador);
    void aplicarUndo();

    // --- exibicao ---
    void exibirPlacar() const;

    // --- estado ---
    Tabuleiro _tab;
    Historico _hist;
    Memoria   _mem;
    ModoJogo  _modo;
    IA        _ia;

    int _pontosHumano;
    int _pontosIA;
    int _turno;         // 0 = humano, 1 = IA
};
