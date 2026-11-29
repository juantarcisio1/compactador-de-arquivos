
#include <cassert>
#include <iostream>
#include <stdexcept>
#include <functional>
#include <vector>
#include <queue>
#include <random>
#include "MinHeap.h"
#include "HuffmanNode.h"

void testHeapVazia() {
    MinHeap<int> heap;

    assert(heap.isEmpty());
    assert(heap.size() == 0);

    std::cout << "[PASS] Heap inicialmente vazia\n";
}

void testInsercao() {
    MinHeap<int> heap;

    heap.insert(10);
    heap.insert(5);
    heap.insert(2);

    assert(heap.size() == 3);
    assert(heap.getMin() == 2);
    assert(!heap.isEmpty());

    std::cout << "[PASS] Insercao de elementos\n";
}

void testRemocaoOrdenada() {
    MinHeap<int> heap;

    heap.insert(10);
    heap.insert(3);
    heap.insert(7);
    heap.insert(1);
    heap.insert(5);

    std::vector<int> esperado = {1, 3, 5, 7, 10};

    for (int valor : esperado) {
        int removido = heap.extractMin();
        assert(removido == valor);
    }

    assert(heap.isEmpty());

    std::cout << "[PASS] Remocao em ordem crescente\n";
}

void testValoresRepetidos() {
    MinHeap<int> heap;

    heap.insert(3);
    heap.insert(1);
    heap.insert(3);
    heap.insert(1);

    std::vector<int> esperado = {1, 1, 3, 3};

    for (int valor : esperado) {
        int removido = heap.extractMin();
        assert(removido == valor);
    }

    assert(heap.isEmpty());

    std::cout << "[PASS] Valores repetidos\n";
}

void testValoresNegativos() {
    MinHeap<int> heap;

    heap.insert(-3);
    heap.insert(10);
    heap.insert(-8);
    heap.insert(0);

    std::vector<int> esperado = {-8, -3, 0, 10};

    for (int valor : esperado) {
        int removido = heap.extractMin();
        assert(removido == valor);
    }

    std::cout << "[PASS] Valores negativos\n";
}

void testElementoUnico() {
    MinHeap<int> heap;

    heap.insert(42);

    assert(heap.getMin() == 42);

    int removido = heap.extractMin();

    assert(removido == 42);
    assert(heap.isEmpty());
    assert(heap.size() == 0);

    std::cout << "[PASS] Heap com um unico elemento\n";
}

void testOperacoesIntercaladas() {
    MinHeap<int> heap;

    heap.insert(10);
    heap.insert(5);

    int removido = heap.extractMin();
    assert(removido == 5);

    heap.insert(2);
    heap.insert(8);

    removido = heap.extractMin();
    assert(removido == 2);

    heap.insert(1);

    removido = heap.extractMin();
    assert(removido == 1);

    removido = heap.extractMin();
    assert(removido == 8);

    removido = heap.extractMin();
    assert(removido == 10);

    assert(heap.isEmpty());

    std::cout << "[PASS] Insercoes e remocoes intercaladas\n";
}

void testExcecoes() {
    MinHeap<int> heap;

    bool excecaoGet = false;
    bool excecaoExtract = false;

    try {
        heap.getMin();
    } catch (const std::out_of_range&) {
        excecaoGet = true;
    }

    try {
        heap.extractMin();
    } catch (const std::out_of_range&) {
        excecaoExtract = true;
    }

    assert(excecaoGet);
    assert(excecaoExtract);

    std::cout << "[PASS] Excecoes em heap vazia\n";
}

void testClear() {
    MinHeap<int> heap;

    heap.insert(10);
    heap.insert(20);
    heap.insert(30);

    heap.clear();

    assert(heap.isEmpty());
    assert(heap.size() == 0);

    heap.insert(50);

    assert(heap.getMin() == 50);

    std::cout << "[PASS] Clear e reutilizacao\n";
}

void testComparadorPersonalizado() {
    MinHeap<int, std::greater<int>> heap;

    heap.insert(10);
    heap.insert(3);
    heap.insert(20);

    int removido = heap.extractMin();
    assert(removido == 20);

    removido = heap.extractMin();
    assert(removido == 10);

    removido = heap.extractMin();
    assert(removido == 3);

    std::cout << "[PASS] Comparador personalizado\n";
}

struct CompareHuffmanNodes {
    bool operator()(const HuffmanNode* a,
                    const HuffmanNode* b) const {
        return a->freq < b->freq;
    }
};

void testHuffmanNodes() {
    HuffmanNode a('A', 5);
    HuffmanNode b('B', 2);
    HuffmanNode c('C', 3);
    HuffmanNode d('D', 1);

    MinHeap<HuffmanNode*, CompareHuffmanNodes> heap;

    heap.insert(&a);
    heap.insert(&b);
    heap.insert(&c);
    heap.insert(&d);

    assert(heap.getMin() == &d);

    HuffmanNode* removido = heap.extractMin();
    assert(removido == &d);

    removido = heap.extractMin();
    assert(removido == &b);

    removido = heap.extractMin();
    assert(removido == &c);

    removido = heap.extractMin();
    assert(removido == &a);

    assert(heap.isEmpty());

    std::cout << "[PASS] Integracao com HuffmanNode\n";
}

void testOperacoesAleatorias() {
    MinHeap<int> heap;

    std::priority_queue<
        int,
        std::vector<int>,
        std::greater<int>
    > referencia;

    std::mt19937 gerador(42);

    std::uniform_int_distribution<int> valores(-1000, 1000);
    std::uniform_int_distribution<int> operacoes(0, 1);

    for (int i = 0; i < 10000; i++) {
        if (referencia.empty() || operacoes(gerador) == 0) {
            int valor = valores(gerador);

            heap.insert(valor);
            referencia.push(valor);
        } else {
            int removido = heap.extractMin();

            assert(removido == referencia.top());

            referencia.pop();
        }

        assert(heap.size() == referencia.size());
        assert(heap.isEmpty() == referencia.empty());

        if (!referencia.empty()) {
            assert(heap.getMin() == referencia.top());
        }
    }

    while (!referencia.empty()) {
        int removido = heap.extractMin();

        assert(removido == referencia.top());

        referencia.pop();
    }

    assert(heap.isEmpty());

    std::cout << "[PASS] 10000 operacoes aleatorias\n";
}

int main() {
    testHeapVazia();
    testInsercao();
    testRemocaoOrdenada();
    testValoresRepetidos();
    testValoresNegativos();
    testElementoUnico();
    testOperacoesIntercaladas();
    testExcecoes();
    testClear();
    testComparadorPersonalizado();
    testHuffmanNodes();
    testOperacoesAleatorias();

    std::cout << "\nTodos os testes de MinHeap passaram!\n";

    return 0;
}