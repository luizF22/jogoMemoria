#pragma once

#include <vector>
#include "carta.h"

class Tabuleiro {
public:
    Tabuleiro(int linhas, int colunas);

    Carta&       em(int pos);
    const Carta& em(int pos) const;

    // converte (linha, col) -> indice 1D
    int idx(int linha, int col) const;

    int  total()      const; // linhas * colunas
    int  linhas()     const;
    int  colunas()    const;
    bool todosPares() const;

    void embaralhar();
    void exibir()     const;

private:
    int _linhas, _colunas;
    std::vector<Carta> _cartas;
};
