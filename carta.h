#pragma once

enum class Estado { OCULTA, VIRADA, ENCONTRADA };

struct Carta {
    int simbolo;
    Estado estado;

    Carta() : simbolo(-1), estado(Estado::OCULTA) {}
    Carta(int s) : simbolo(s), estado(Estado::OCULTA) {}
};
