#include "tabuleiro.h"

#include <algorithm>
#include <iostream>
#include <random>
#include <stdexcept>

Tabuleiro::Tabuleiro(int linhas, int colunas)
    : _linhas(linhas), _colunas(colunas)
{
    int n = linhas * colunas;
    if (n % 2 != 0)
        throw std::invalid_argument("Tabuleiro precisa ter numero par de celulas");

    // cria pares: simbolo 0..n/2-1, cada um aparece 2x
    _cartas.reserve(n);
    for (int s = 0; s < n / 2; ++s) {
        _cartas.emplace_back(s);
        _cartas.emplace_back(s);
    }
    embaralhar();
}

void Tabuleiro::embaralhar() {
    std::mt19937 rng(std::random_device{}());
    std::shuffle(_cartas.begin(), _cartas.end(), rng);
    // garante que todas estao ocultas apos embaralhar
    for (auto& c : _cartas) c.estado = Estado::OCULTA;
}

Carta& Tabuleiro::em(int pos) {
    if (pos < 0 || pos >= (int)_cartas.size())
        throw std::out_of_range("Posicao fora do tabuleiro");
    return _cartas[pos];
}

const Carta& Tabuleiro::em(int pos) const {
    if (pos < 0 || pos >= (int)_cartas.size())
        throw std::out_of_range("Posicao fora do tabuleiro");
    return _cartas[pos];
}

int Tabuleiro::idx(int linha, int col) const {
    return linha * _colunas + col;
}

int  Tabuleiro::total()   const { return _linhas * _colunas; }
int  Tabuleiro::linhas()  const { return _linhas; }
int  Tabuleiro::colunas() const { return _colunas; }

bool Tabuleiro::todosPares() const {
    for (const auto& c : _cartas)
        if (c.estado != Estado::ENCONTRADA) return false;
    return true;
}

void Tabuleiro::exibir() const {
    std::cout << "\n   ";
    for (int c = 0; c < _colunas; ++c)
        std::cout << "  " << c << " ";
    std::cout << "\n";

    for (int l = 0; l < _linhas; ++l) {
        std::cout << " " << l << " ";
        for (int c = 0; c < _colunas; ++c) {
            const Carta& carta = _cartas[idx(l, c)];
            if (carta.estado == Estado::ENCONTRADA)
                std::cout << "[ " << carta.simbolo << "]";
            else if (carta.estado == Estado::VIRADA)
                std::cout << "(*" << carta.simbolo << ")";
            else
                std::cout << "[ ?]";
        }
        std::cout << "\n";
    }
    std::cout << "\n";
}
