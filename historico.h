#pragma once

#include <list>

struct Jogada {
    int posA, posB;       // indices no tabuleiro
    int simA, simB;       // simbolos das cartas
    bool acerto;          // par encontrado?
    int jogador;          // 0 = humano, 1 = IA
};

class Historico {
public:
    Historico();

    void registrar(const Jogada& j);
    bool desfazer(Jogada& removida);   // undo: remove ultima jogada

    // replay bidirecional via cursor
    void   resetCursor();
    bool   proxima(Jogada& j);         // avanca cursor ->
    bool   anterior(Jogada& j);        // recua cursor <-

    int    tamanho() const;
    bool   vazio()   const;

private:
    std::list<Jogada> _lista;
    std::list<Jogada>::iterator _cursor;
};
