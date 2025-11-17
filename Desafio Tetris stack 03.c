#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FILA 5
#define MAX_PILHA 3

/* ============================================================
   STRUCTS
   Aqui estou usando structs para definir a peça do Tetris e 
   as estruturas da Fila e da Pilha. Structs permitem criar 
   tipos personalizados com vários atributos.
   ============================================================ */
typedef struct {
    char nome; // Tipo da peça ('I','O','T','L')
    int id;    // Identificador único
} Peca;

typedef struct {
    Peca itens[MAX_FILA];
    int inicio, fim, total;
} Fila;

typedef struct {
    Peca itens[MAX_PILHA];
    int topo;
} Pilha;

/* ============================================================
   VARIÁVEIS GLOBAIS DE CONTROLE
   Aqui uso uma variável global para gerar IDs únicos para as peças.
   ============================================================ */
int contadorID = 0;

/* ============================================================
   FUNÇÃO: gerarPeca()
   Aqui aplico função (funções de entrada/saída e operadores),
   criando automaticamente uma peça nova.
   ============================================================ */
Peca gerarPeca() {
    char tipos[4] = {'I','O','T','L'}; // array de tipos possíveis
    Peca p;
    p.nome = tipos[rand() % 4]; // operador % para gerar aleatório
    p.id = contadorID++;        // operador ++ incrementa o ID
    return p;
}

/* ============================================================
   FUNÇÕES DA FILA - FIFO
   Uso lógica circular, operadores %, condicionais IF, e structs.
   ============================================================ */
void inicializarFila(Fila *f) {
    f->inicio = 0;
    f->fim = 0;
    f->total = 0;
}

int filaVazia(Fila *f) {
    return f->total == 0;
}

int filaCheia(Fila *f) {
    return f->total == MAX_FILA;
}

void enfileirar(Fila *f, Peca p) {
    if (filaCheia(f)) return; // condicional
    f->itens[f->fim] = p;
    f->fim = (f->fim + 1) % MAX_FILA; // operador %, lógica circular
    f->total++;
}

Peca desenfileirar(Fila *f) {
    Peca vazio = {'-', -1};
    if (filaVazia(f)) return vazio;
    Peca p = f->itens[f->inicio];
    f->inicio = (f->inicio + 1) % MAX_FILA;
    f->total--;
    return p;
}

/* ============================================================
   FUNÇÕES DA PILHA - LIFO
   Uso estruturas aninhadas, operadores, condicionais e structs.
   ============================================================ */
void inicializarPilha(Pilha *p) {
    p->topo = -1;
}

int pilhaVazia(Pilha *p) {
    return p->topo == -1;
}

int pilhaCheia(Pilha *p) {
    return p->topo == MAX_PILHA - 1;
}

void push(Pilha *p, Peca elem) {
    if (pilhaCheia(p)) return;
    p->itens[++p->topo] = elem;
}

Peca pop(Pilha *p) {
    Peca vazio = {'-', -1};
    if (pilhaVazia(p)) return vazio;
    return p->itens[p->topo--];
}

/* ============================================================
   EXIBIÇÃO – Funções de saída (printf)
   ============================================================ */
void mostrarFila(Fila *f) {
    printf("Fila de peças: ");
    int idx = f->inicio;
    for (int i = 0; i < f->total; i++) {
        printf("[%c %d] ", f->itens[idx].nome, f->itens[idx].id);
        idx = (idx + 1) % MAX_FILA;
    }
    printf("\n");
}

void mostrarPilha(Pilha *p) {
    printf("Pilha (Topo -> Base): ");
    for (int i = p->topo; i >= 0; i--) {
        printf("[%c %d] ", p->itens[i].nome, p->itens[i].id);
    }
    printf("\n");
}

/* ============================================================
   MAIN – AQUI USO:
   - Variáveis
   - Structs
   - Condicionais
   - Operadores
   - Funções de entrada/saída
   - Estruturas aninhadas (fila dentro do jogo + pilha reserva)
   ============================================================ */
int main() {
    srand(time(NULL));

    Fila fila;
    Pilha pilha;

    inicializarFila(&fila);
    inicializarPilha(&pilha);

    // Preenchendo a fila inicial automaticamente
    for (int i = 0; i < MAX_FILA; i++) {
        enfileirar(&fila, gerarPeca());
    }

    int opcao;
    do {
        printf("\n=== ESTADO ATUAL ===\n");
        mostrarFila(&fila);
        mostrarPilha(&pilha);

        printf("\nAções Disponíveis:\n");
        printf("1 - Jogar peça (dequeue)\n");
        printf("2 - Reservar peça (fila -> pilha)\n");
        printf("3 - Usar peça reservada (pop)\n");
        printf("0 - Sair\n");
        printf("Opção: ");
        scanf("%d", &opcao); // entrada do usuário

        // CONDICIONAIS: controle do fluxo
        if (opcao == 1) {
            Peca jogada = desenfileirar(&fila);
            if (jogada.id != -1)
                printf("Jogou peça [%c %d]\n", jogada.nome, jogada.id);

            enfileirar(&fila, gerarPeca()); // fila sempre cheia
        }
        else if (opcao == 2) {
            if (!pilhaCheia(&pilha)) {
                Peca p = desenfileirar(&fila);
                push(&pilha, p);
                printf("Reservou peça [%c %d]\n", p.nome, p.id);

                enfileirar(&fila, gerarPeca());
            } else {
                printf("Pilha cheia! Não é possível reservar.\n");
            }
        }
        else if (opcao == 3) {
            if (!pilhaVazia(&pilha)) {
                Peca usada = pop(&pilha);
                printf("Usou peça reservada [%c %d]\n", usada.nome, usada.id);
            } else {
                printf("Pilha vazia! Nada para usar.\n");
            }
        }
    } while (opcao != 0);

    return 0;
}
