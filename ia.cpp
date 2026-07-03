#include "ia.h"

#include <vector>
#include <cstdlib>

IA::IA(Tabuleiro& tab, Memoria& mem)
    : _tab(tab), _mem(mem)
{}

int IA::escolherPrimeira() {
    // se ja conhece algum par completo, vai direto
    for (int i = 0; i < _tab.total(); ++i) {
        if (_tab.em(i).estado == Estado::ENCONTRADA) continue;
        int sim = _tab.em(i).simbolo;
        int par = -1;
        if (_mem.buscarPar(sim, i, par) && _tab.em(par).estado != Estado::ENCONTRADA)
            return i;
    }

    // nao conhece nenhum par: escolhe aleatoriamente
    std::vector<int> disponiveis;
    for (int i = 0; i < _tab.total(); ++i)
        if (_tab.em(i).estado != Estado::ENCONTRADA)
            disponiveis.push_back(i);

    return disponiveis[rand() % disponiveis.size()];
}

int IA::escolherSegunda(int posA, int simA) {
    int par = -1;
    if (_mem.buscarPar(simA, posA, par) && _tab.em(par).estado != Estado::ENCONTRADA)
        return par;

    // nao conhece o par: random entre as restantes
    std::vector<int> disponiveis;
    for (int i = 0; i < _tab.total(); ++i) {
        if (i == posA) continue;
        if (_tab.em(i).estado != Estado::ENCONTRADA)
            disponiveis.push_back(i);
    }
    return disponiveis[rand() % disponiveis.size()];
}
