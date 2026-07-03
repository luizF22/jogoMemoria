#include "jogo.h"

#include <iostream>
#include <limits>
#include <chrono>
#include <thread>

// delay visual pra IA nao parecer instantanea
static void pausa(int ms) {
    std::this_thread::sleep_for(std::chrono::milliseconds(ms));
}

Jogo::Jogo(int linhas, int colunas, ModoJogo modo)
    : _tab(linhas, colunas)
    , _modo(modo)
    , _ia(_tab, _mem)
    , _pontosHumano(0)
    , _pontosIA(0)
    , _turno(0)
{}

// -----------------------------------------------------------------------
// loop principal
// -----------------------------------------------------------------------
void Jogo::rodar() {
    std::cout << "\n=== JOGO DA MEMORIA ===\n";
    if (_modo == ModoJogo::SOLO)
        std::cout << "Modo: Solo\n";
    else
        std::cout << "Modo: Humano x IA\n";

    while (!_tab.todosPares()) {
        _tab.exibir();
        exibirPlacar();

        if (_turno == 0) {
            bool fezJogada = turnoHumano();
            if (!fezJogada) continue; // undo: nao troca turno
        } else {
            turnoIA();
        }

        // no modo solo sempre e turno 0; no vs IA alterna so se nao acertou
        // (acerto mantem o turno — tratado dentro de processarPar)
    }

    _tab.exibir();
    std::cout << "\n=== FIM DE JOGO ===\n";
    exibirPlacar();

    if (_modo == ModoJogo::HUMANO_VS_IA) {
        if (_pontosHumano > _pontosIA)
            std::cout << "Voce venceu!\n";
        else if (_pontosIA > _pontosHumano)
            std::cout << "A IA venceu!\n";
        else
            std::cout << "Empate!\n";
    } else {
        std::cout << "Jogadas totais: " << _hist.tamanho() << "\n";
    }
}

// -----------------------------------------------------------------------
// turno humano
// -----------------------------------------------------------------------
bool Jogo::turnoHumano() {
    std::cout << "[Seu turno] Digite 'u' para desfazer, ou escolha as cartas:\n";

    // primeira carta
    int posA = lerPosicao("Primeira carta (posicao): ");
    if (posA == -1) {              // pediu undo
        aplicarUndo();
        return false;
    }

    // revela temporariamente pra jogador ver
    _tab.em(posA).estado = Estado::VIRADA;
    _tab.exibir();

    // segunda carta
    int posB = lerPosicao("Segunda carta (posicao): ");
    if (posB == -1) {
        _tab.em(posA).estado = Estado::OCULTA; // cancela
        return false;
    }

    // registra na memoria da IA o que o humano revelou
    _mem.registrar(_tab.em(posA).simbolo, posA);
    _mem.registrar(_tab.em(posB).simbolo, posB);

    bool acertou = processarPar(posA, posB, 0);
    if (!acertou && _modo == ModoJogo::HUMANO_VS_IA)
        _turno = 1; // passa pra IA

    return true;
}

// -----------------------------------------------------------------------
// leitura de posicao com validacao
// -----------------------------------------------------------------------
int Jogo::lerPosicao(const char* prompt) const {
    while (true) {
        std::cout << prompt;
        std::string entrada;
        std::cin >> entrada;

        if (entrada == "u" || entrada == "U") return -1;

        // EOF: encerra o programa graciosamente (ex: testes automatizados)
        if (std::cin.eof()) {
            std::cout << "\n[EOF detectado, encerrando.]\n";
            std::exit(0);
        }

        try {
            int pos = std::stoi(entrada);
            if (pos < 0 || pos >= _tab.total()) {
                std::cout << "Posicao invalida. Tente de novo.\n";
                continue;
            }
            if (_tab.em(pos).estado == Estado::ENCONTRADA) {
                std::cout << "Carta ja encontrada. Escolha outra.\n";
                continue;
            }
            if (_tab.em(pos).estado == Estado::VIRADA) {
                std::cout << "Carta ja virada neste turno. Escolha outra.\n";
                continue;
            }
            return pos;
        } catch (...) {
            if (std::cin.fail()) std::cin.clear();
            if (!entrada.empty())
                std::cout << "Entrada invalida. Digite um numero ou 'u'.\n";
        }
    }
}

// -----------------------------------------------------------------------
// turno da IA
// -----------------------------------------------------------------------
void Jogo::turnoIA() {
    std::cout << "\n[Turno da IA]...\n";
    pausa(700);

    int posA = _ia.escolherPrimeira();
    int simA = _tab.em(posA).simbolo;

    _tab.em(posA).estado = Estado::VIRADA;
    _mem.registrar(simA, posA);
    std::cout << "IA escolheu posicao " << posA << "\n";
    _tab.exibir();
    pausa(600);

    int posB = _ia.escolherSegunda(posA, simA);
    _mem.registrar(_tab.em(posB).simbolo, posB);
    std::cout << "IA escolheu posicao " << posB << "\n";

    bool acertou = processarPar(posA, posB, 1);
    if (!acertou)
        _turno = 0;
}

// -----------------------------------------------------------------------
// processa o par virado — comum a humano e IA
// -----------------------------------------------------------------------
bool Jogo::processarPar(int posA, int posB, int jogador) {
    Carta& a = _tab.em(posA);
    Carta& b = _tab.em(posB);

    a.estado = Estado::VIRADA;
    b.estado = Estado::VIRADA;
    _tab.exibir();
    pausa(800);

    bool acerto = (a.simbolo == b.simbolo);

    Jogada j;
    j.posA    = posA;
    j.posB    = posB;
    j.simA    = a.simbolo;
    j.simB    = b.simbolo;
    j.acerto  = acerto;
    j.jogador = jogador;
    _hist.registrar(j);

    if (acerto) {
        a.estado = Estado::ENCONTRADA;
        b.estado = Estado::ENCONTRADA;
        _mem.remover(a.simbolo); // par achado, limpa da memoria
        if (jogador == 0) {
            ++_pontosHumano;
            std::cout << "Acertou! (+1 ponto)\n";
        } else {
            ++_pontosIA;
            std::cout << "IA acertou! (+1 ponto)\n";
        }
    } else {
        pausa(400);
        a.estado = Estado::OCULTA;
        b.estado = Estado::OCULTA;
        if (jogador == 0)
            std::cout << "Errou. As cartas voltam.\n";
        else
            std::cout << "IA errou. As cartas voltam.\n";
    }

    return acerto;
}

// -----------------------------------------------------------------------
// undo — desfaz a ultima jogada do historico
// -----------------------------------------------------------------------
void Jogo::aplicarUndo() {
    Jogada removida;
    if (!_hist.desfazer(removida)) {
        std::cout << "Nada para desfazer.\n";
        return;
    }

    // restaura estado das cartas
    Carta& a = _tab.em(removida.posA);
    Carta& b = _tab.em(removida.posB);

    // se era acerto, volta pra oculta e remove pontos
    if (removida.acerto) {
        a.estado = Estado::OCULTA;
        b.estado = Estado::OCULTA;
        if (removida.jogador == 0 && _pontosHumano > 0) --_pontosHumano;
        // registra de volta na memoria (a IA precisa saber onde estava)
        _mem.registrar(removida.simA, removida.posA);
        _mem.registrar(removida.simB, removida.posB);
    } else {
        a.estado = Estado::OCULTA;
        b.estado = Estado::OCULTA;
    }

    std::cout << "Jogada desfeita.\n";
}

// -----------------------------------------------------------------------
// placar
// -----------------------------------------------------------------------
void Jogo::exibirPlacar() const {
    int total = _tab.total() / 2;
    if (_modo == ModoJogo::SOLO) {
        std::cout << "Pares: " << _pontosHumano << "/" << total
                  << "  |  Jogadas: " << _hist.tamanho() << "\n";
    } else {
        std::cout << "Voce: " << _pontosHumano
                  << "  |  IA: " << _pontosIA
                  << "  |  Pares restantes: "
                  << (total - _pontosHumano - _pontosIA) << "\n";
    }
}
