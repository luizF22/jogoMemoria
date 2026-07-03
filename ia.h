#pragma once

#include "tabuleiro.h"
#include "memoria.h"

// Encapsula a logica de decisao da IA.
// Recebe referencias ao tabuleiro e a memoria — nao possui estado proprio.
class IA {
public:
    IA(Tabuleiro& tab, Memoria& mem);

    // escolhe a primeira carta do turno (usa memoria se possivel, senao random)
    int escolherPrimeira();

    // escolhe a segunda carta dado que a primeira foi posA com simbolo simA
    int escolherSegunda(int posA, int simA);

private:
    Tabuleiro& _tab;
    Memoria&   _mem;
};
