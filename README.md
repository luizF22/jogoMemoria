# Jogo da Memória — DIM0119

Jogo da memória em terminal, implementado em C++17 com três estruturas de dados obrigatórias: vetor (`std::vector`), lista duplamente encadeada (`std::list`) e tabela hash (`std::unordered_map`).

---

## Compilação

Requisitos: g++ (MinGW/UCRT64 ou Linux), CMake 3.16+, Ninja.

```bash
cmake -B build -G Ninja
cmake --build build
```

No Windows (MSYS2 UCRT64):
```bash
./build/memoria.exe
```

No Linux:
```bash
./build/memoria
```

---

## Como jogar

Ao iniciar, escolha:
- **Modo:** Solo (1 jogador) ou Humano × IA
- **Tamanho:** 4×4 (8 pares), 4×6 (12 pares) ou 6×6 (18 pares)

O tabuleiro é exibido com índices lineares. Num tabuleiro 4×4:

```
     0   1   2   3
 0 [ ?][ ?][ ?][ ?]    <- posições 0, 1, 2, 3
 1 [ ?][ ?][ ?][ ?]    <- posições 4, 5, 6, 7
 2 [ ?][ ?][ ?][ ?]    <- posições 8, 9, 10, 11
 3 [ ?][ ?][ ?][ ?]    <- posições 12, 13, 14, 15
```

A cada turno, digite dois índices para virar duas cartas:
- Par correto → cartas ficam reveladas `[ N]`, ponto para o jogador
- Par errado → cartas voltam ocultas `[ ?]`
- `u` → desfaz a última jogada completa (undo)

O jogo termina quando todos os pares forem encontrados.

---

## Estrutura do projeto

```
├── CMakeLists.txt
├── README.md
├── carta.h          — struct Carta + enum Estado
├── tabuleiro.h/cpp  — vetor dinâmico (tabuleiro)
├── historico.h/cpp  — lista duplamente encadeada (histórico + undo)
├── memoria.h/cpp    — tabela hash (memória da IA)
├── ia.h/cpp         — lógica de decisão da IA
├── jogo.h/cpp       — loop principal, turnos, processamento
└── main.cpp         — menu e entrada inicial
```

---

## Estruturas de dados

### Vetor — Tabuleiro (`std::vector<Carta>`)
Grade R×C mapeada em 1D: `índice = linha × colunas + coluna`. Acesso a qualquer célula em O(1). Embaralhamento via Fisher-Yates no início de cada partida.

### Lista duplamente encadeada — Histórico (`std::list<Jogada>`)
Cada jogada (posições, símbolos, resultado, jogador) é inserida no fim da lista. O undo remove o último nó e restaura o estado das cartas no tabuleiro. O cursor interno permite percurso bidirecional para replay.

### Tabela hash — Memória da IA (`std::unordered_map<int, vector<int>>`)
Mapeia símbolo → posições já reveladas. Toda carta virada (pelo humano ou pela IA) é registrada. Na sua vez, a IA consulta em O(1) se já conhece o par de um símbolo e, se sim, joga certeiro. Quando um par é encontrado, o símbolo é removido da memória.

---

## Complexidade das operações principais

| Operação              | Estrutura   | Complexidade |
|-----------------------|-------------|--------------|
| Acessar carta         | Vetor       | O(1)         |
| Registrar jogada      | Lista       | O(1)         |
| Desfazer jogada       | Lista       | O(1)         |
| Consultar par (IA)    | Hash        | O(1) médio   |
| Registrar na memória  | Hash        | O(1) médio   |
| Detectar fim de jogo  | Vetor       | O(n)         |
| Embaralhar            | Vetor       | O(n)         |

---

## Autor

Luiz — DIM0119, UFRN, 2026.1
