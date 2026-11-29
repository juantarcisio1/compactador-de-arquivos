
#include <cassert>
#include <iostream>
#include <cstdint>
#include <limits>
#include "HuffmanNode.h"

void testNoFolha() {
    HuffmanNode no('A', 5);

    assert(no.caractere == 'A');
    assert(no.freq == 5);
    assert(no.esquerda == nullptr);
    assert(no.direita == nullptr);
    assert(no.ehFolha());

    std::cout << "[PASS] Construcao de no folha\n";
}

void testNoInterno() {
    HuffmanNode esquerda('A', 5);
    HuffmanNode direita('B', 3);

    HuffmanNode pai(&esquerda, &direita);

    assert(pai.freq == 8);
    assert(pai.esquerda == &esquerda);
    assert(pai.direita == &direita);
    assert(!pai.ehFolha());

    std::cout << "[PASS] Construcao de no interno\n";
}

void testByteNulo() {
    HuffmanNode no('\0', 10);

    assert(no.caractere == 0);
    assert(no.freq == 10);
    assert(no.ehFolha());

    std::cout << "[PASS] Representacao do byte nulo\n";
}

void testTodosOsBytes() {
    for (int i = 0; i < 256; i++) {
        HuffmanNode no(static_cast<unsigned char>(i), 1);

        assert(no.caractere == i);
        assert(no.freq == 1);
        assert(no.ehFolha());
    }

    std::cout << "[PASS] Todos os 256 valores de byte\n";
}

void testArvoreComVariosNiveis() {
    HuffmanNode a('A', 5);
    HuffmanNode b('B', 2);
    HuffmanNode c('C', 3);

    HuffmanNode interno(&b, &c);
    HuffmanNode raiz(&a, &interno);

    assert(interno.freq == 5);
    assert(raiz.freq == 10);
    assert(raiz.direita->esquerda == &b);
    assert(raiz.direita->direita == &c);
    assert(!raiz.ehFolha());

    std::cout << "[PASS] Arvore com varios niveis\n";
}

void testFrequenciaGrande() {
    std::uint64_t freq =
        std::numeric_limits<std::uint32_t>::max();

    HuffmanNode a('A', freq);
    HuffmanNode b('B', freq);
    HuffmanNode pai(&a, &b);

    assert(pai.freq == freq * 2);

    std::cout << "[PASS] Frequencias de 64 bits\n";
}

int main() {
    testNoFolha();
    testNoInterno();
    testByteNulo();
    testTodosOsBytes();
    testArvoreComVariosNiveis();
    testFrequenciaGrande();

    std::cout << "\nTodos os testes de HuffmanNode passaram!\n";

    return 0;
}
