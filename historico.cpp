#include "historico.h"

Historico::Historico()
    : _cursor(_lista.end())
{}

void Historico::registrar(const Jogada& j) {
    _lista.push_back(j);
    _cursor = _lista.end(); // cursor sempre vai pro fim apos nova jogada
}

bool Historico::desfazer(Jogada& removida) {
    if (_lista.empty()) return false;
    removida = _lista.back();
    _lista.pop_back();
    _cursor = _lista.end();
    return true;
}

void Historico::resetCursor() {
    _cursor = _lista.begin();
}

bool Historico::proxima(Jogada& j) {
    if (_cursor == _lista.end()) return false;
    j = *_cursor;
    ++_cursor;
    return true;
}

bool Historico::anterior(Jogada& j) {
    if (_cursor == _lista.begin()) return false;
    --_cursor;
    j = *_cursor;
    return true;
}

int  Historico::tamanho() const { return (int)_lista.size(); }
bool Historico::vazio()   const { return _lista.empty(); }
