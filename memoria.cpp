#include "memoria.h"

#include <algorithm>

Memoria::Memoria() {}

void Memoria::registrar(int simbolo, int pos) {
    auto& vec = _mem[simbolo];
    // nao duplica a mesma posicao
    if (std::find(vec.begin(), vec.end(), pos) == vec.end())
        vec.push_back(pos);
}

bool Memoria::buscarPar(int simbolo, int posExcluir, int& par) const {
    auto it = _mem.find(simbolo);
    if (it == _mem.end()) return false;

    for (int p : it->second) {
        if (p != posExcluir) {
            par = p;
            return true;
        }
    }
    return false;
}

void Memoria::remover(int simbolo) {
    _mem.erase(simbolo);
}

void Memoria::limpar() {
    _mem.clear();
}
