#pragma once

#include <unordered_map>
#include <vector>

// Memoria da IA: registra simbolo -> posicoes ja reveladas
// Permite buscar em O(1) se a IA ja sabe onde esta o par de um simbolo
class Memoria {
public:
    Memoria();

    void registrar(int simbolo, int pos);

    // retorna true e preenche `par` se a IA ja conhece a segunda posicao
    // exclui `posExcluir` para nao retornar a carta que ja esta virada
    bool buscarPar(int simbolo, int posExcluir, int& par) const;

    // remove simbolo da memoria (par foi encontrado, nao precisa mais)
    void remover(int simbolo);

    void limpar();

private:
    // chave: simbolo | valor: lista de posicoes ja vistas
    std::unordered_map<int, std::vector<int>> _mem;
};
