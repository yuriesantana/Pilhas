/*
 * Programa: Pilhas de Números Pares e Ímpares
 * Implementação: Lista Encadeada + Vetor
 *
 * - Lê 30 inteiros em ordem estritamente crescente
 * - Separa pares e ímpares em pilhas distintas
 * - Desempilha e exibe em ordem decrescente
 */

#include <iostream>
#include <stdexcept>
using namespace std;

struct No {
    int valor;
    No* proximo;
    No(int v) : valor(v), proximo(nullptr) {}
};

class PilhaLista {
private:
    No*  topo;
    int  tamanho;
    const string nome;

public:
    PilhaLista(const string& n) : topo(nullptr), tamanho(0), nome(n) {}

    ~PilhaLista() {
        while (!vazia()) desempilhar();
    }

    void empilhar(int v) {
        No* novo = new No(v);
        novo->proximo = topo;
        topo = novo;
        ++tamanho;
    }

    int desempilhar() {
        if (vazia()) throw runtime_error("Pilha '" + nome + "' vazia!");
        int v = topo->valor;
        No* aux = topo;
        topo = topo->proximo;
        delete aux;
        --tamanho;
        return v;
    }

    bool vazia()    const { return topo == nullptr; }
    int  getTamanho() const { return tamanho; }
    const string& getNome() const { return nome; }
};

class PilhaVetor {
private:
    int*  dados;
    int   topo;
    int   capacidade;
    const string nome;

    void redimensionar() {
        capacidade *= 2;
        int* novo = new int[capacidade];
        for (int i = 0; i <= topo; ++i) novo[i] = dados[i];
        delete[] dados;
        dados = novo;
    }

public:
    PilhaVetor(const string& n, int cap = 30)
        : topo(-1), capacidade(cap), nome(n)
    {
        dados = new int[capacidade];
    }

    ~PilhaVetor() { delete[] dados; }

    void empilhar(int v) {
        if (topo + 1 == capacidade) redimensionar();
        dados[++topo] = v;
    }

    int desempilhar() {
        if (vazia()) throw runtime_error("Pilha '" + nome + "' vazia!");
        return dados[topo--];
    }

    bool vazia()    const { return topo == -1; }
    int  getTamanho() const { return topo + 1; }
    const string& getNome() const { return nome; }
};

template<typename Pilha>
void exibirEDesempilhar(Pilha& p) {
    if (p.vazia()) {
        cout << "  (vazia)\n";
        return;
    }
    while (!p.vazia()) {
        cout << "  " << p.desempilhar() << "\n";
    }
}

void imprimirSeparador(char c = '-', int n = 50) {
    for (int i = 0; i < n; ++i) cout << c;
    cout << "\n";
}

void lerNumeros(int numeros[], int qtd) {
    cout << "\nDigite " << qtd << " números inteiros em ordem CRESCENTE:\n\n";
    for (int i = 0; i < qtd; ++i) {
        while (true) {
            cout << "  Número [" << (i + 1) << "]: ";
            if (!(cin >> numeros[i])) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "  Entrada inválida. Tente novamente.\n";
                continue;
            }
            if (i > 0 && numeros[i] <= numeros[i - 1]) {
                cout << "  Erro: deve ser MAIOR que " << numeros[i - 1]
                     << ". Tente novamente.\n";
                continue;
            }
            break;
        }
    }
}

void demoLista(int numeros[], int qtd) {
    imprimirSeparador('=');
    cout << "  PILHAS – LISTA ENCADEADA\n";
    imprimirSeparador('=');

    PilhaLista paresList("Pares-Lista");
    PilhaLista imparesList("Ímpares-Lista");

    for (int i = 0; i < qtd; ++i) {
        if (numeros[i] % 2 == 0)
            paresList.empilhar(numeros[i]);
        else
            imparesList.empilhar(numeros[i]);
    }

    cout << "\n[Lista] Pares empilhados   : " << paresList.getTamanho()  << "\n";
    cout << "[Lista] Ímpares empilhados : " << imparesList.getTamanho() << "\n";

    cout << "\n-- Desempilhando PARES (decrescente) --\n";
    exibirEDesempilhar(paresList);

    cout << "\n-- Desempilhando ÍMPARES (decrescente) --\n";
    exibirEDesempilhar(imparesList);
}

void demoVetor(int numeros[], int qtd) {
    imprimirSeparador('=');
    cout << "  PILHAS – VETOR\n";
    imprimirSeparador('=');

    PilhaVetor paresVet("Pares-Vetor");
    PilhaVetor imparesVet("Ímpares-Vetor");

    for (int i = 0; i < qtd; ++i) {
        if (numeros[i] % 2 == 0)
            paresVet.empilhar(numeros[i]);
        else
            imparesVet.empilhar(numeros[i]);
    }

    cout << "\n[Vetor] Pares empilhados   : " << paresVet.getTamanho()  << "\n";
    cout << "[Vetor] Ímpares empilhados : " << imparesVet.getTamanho() << "\n";

    cout << "\n-- Desempilhando PARES (decrescente) --\n";
    exibirEDesempilhar(paresVet);

    cout << "\n-- Desempilhando ÍMPARES (decrescente) --\n";
    exibirEDesempilhar(imparesVet);
}

// =====================================================================
//  MAIN
// =====================================================================

int main() {
    const int QTD = 30;
    int numeros[QTD];

    imprimirSeparador('*');
    cout << "  PILHAS DE PARES E ÍMPARES  –  C++\n";
    imprimirSeparador('*');

    lerNumeros(numeros, QTD);

    cout << "\nNúmeros digitados:\n  ";
    for (int i = 0; i < QTD; ++i) {
        cout << numeros[i];
        if (i < QTD - 1) cout << ", ";
    }
    cout << "\n\n";

    demoLista(numeros, QTD);
    cout << "\n";
    demoVetor(numeros, QTD);

    imprimirSeparador('*');
    cout << "  FIM DO PROGRAMA\n";
    imprimirSeparador('*');

    return 0;
}