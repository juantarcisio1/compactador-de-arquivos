#include "HuffmanTree.h"
#include "FrequencyCounter.h"
#include <array>
#include <cassert>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <unordered_set>

#ifdef NDEBUG
#error Compile sem NDEBUG para habilitar os testes.
#endif

namespace fs = std::filesystem;
using Frequencias = std::array<std::uint64_t, 256>;

const fs::path diretorio = "huffmantree_test_data";

void contar(FrequencyCounter& contador, const std::string& dados) {
    const auto caminho = diretorio / "entrada.bin";
    std::ofstream arquivo(caminho, std::ios::binary);
    if (!arquivo) throw std::runtime_error("Erro ao criar arquivo.");
    arquivo.write(dados.data(), static_cast<std::streamsize>(dados.size()));
    arquivo.close();
    if (arquivo.fail()) throw std::runtime_error("Erro ao gravar arquivo.");
    contador.contar(caminho.string());
}

struct Estatisticas {
    Frequencias frequencias{};
    std::size_t folhas = 0;
    std::size_t internos = 0;
    std::uint64_t custo = 0;
    std::unordered_set<const HuffmanNode*> visitados;
};

// Examina a arvore sem depender do desempate entre frequencias iguais.
void verificarNo(const HuffmanNode* no, std::size_t profundidade,
                 Estatisticas& e) {
    assert(no != nullptr);
    assert(e.visitados.insert(no).second); // Sem ciclos ou nos compartilhados.

    if (no->ehFolha()) {
        assert(no->esquerda == nullptr && no->direita == nullptr);
        assert(no->freq > 0);
        assert(e.frequencias[no->caractere] == 0);
        e.frequencias[no->caractere] = no->freq;
        ++e.folhas;
        e.custo += no->freq * profundidade;
        return;
    }

    assert(no->esquerda != nullptr && no->direita != nullptr);
    assert(no->freq == no->esquerda->freq + no->direita->freq);
    ++e.internos;
    verificarNo(no->esquerda, profundidade + 1, e);
    verificarNo(no->direita, profundidade + 1, e);
}

void verificarArvore(const HuffmanTree& arvore, const std::string& dados,
                     std::uint64_t custoEsperado) {
    Frequencias esperadas{};
    for (unsigned char byte : dados) ++esperadas[byte];

    if (dados.empty()) {
        assert(arvore.isEmpty());
        assert(arvore.getRaiz() == nullptr);
        return;
    }

    assert(!arvore.isEmpty());
    const HuffmanNode* raiz = arvore.getRaiz();
    assert(raiz != nullptr);
    assert(raiz->freq == dados.size());

    Estatisticas e;
    verificarNo(raiz, 0, e);
    assert(e.frequencias == esperadas);

    std::size_t distintos = 0;
    for (auto freq : esperadas) {
        if (freq > 0) ++distintos;
    }

    assert(e.folhas == distintos);
    assert(e.internos == distintos - 1);
    assert(e.visitados.size() == 2 * distintos - 1);
    assert(e.custo == custoEsperado);
}

void testarEntrada(const std::string& dados, std::uint64_t custo,
                   const char* descricao) {
    FrequencyCounter contador;
    contar(contador, dados);
    HuffmanTree arvore;
    arvore.construir(contador);
    verificarArvore(arvore, dados, custo);
    std::cout << "[PASS] " << descricao << '\n';
}

void testReconstrucao() {
    FrequencyCounter contador;
    HuffmanTree arvore;
    contar(contador, "BANANA");
    arvore.construir(contador);
    verificarArvore(arvore, "BANANA", 9);

    contar(contador, "CCCD");
    arvore.construir(contador);
    verificarArvore(arvore, "CCCD", 4);

    contar(contador, "");
    arvore.construir(contador);
    verificarArvore(arvore, "", 0);

    contar(contador, "ZZZ");
    arvore.construir(contador);
    verificarArvore(arvore, "ZZZ", 0);
    std::cout << "[PASS] Reconstrucao da arvore\n";
}

void testClear() {
    FrequencyCounter contador;
    HuffmanTree arvore;
    arvore.clear();
    verificarArvore(arvore, "", 0);

    contar(contador, "ABC");
    arvore.construir(contador);
    verificarArvore(arvore, "ABC", 5);
    arvore.clear();
    verificarArvore(arvore, "", 0);
    arvore.clear();
    verificarArvore(arvore, "", 0);

    arvore.construir(contador);
    verificarArvore(arvore, "ABC", 5);
    std::cout << "[PASS] Clear e reutilizacao\n";
}

int main() {
    // Nunca sobrescreve um diretorio preexistente.
    if (!fs::create_directory(diretorio)) {
        throw std::runtime_error("O diretorio de testes ja existe.");
    }
    HuffmanTree vazia;
    verificarArvore(vazia, "", 0);
    std::cout << "[PASS] Arvore inicialmente vazia\n";

    testarEntrada("", 0, "Arquivo vazio");
    // Custo estrutural: soma de frequencia * profundidade.
    // Para uma unica folha, a profundidade e zero. O codigo '0'
    // sera tratado na etapa de geracao de codigos.
    testarEntrada("AAAAAA", 0, "Um unico byte distinto");
    testarEntrada("ABAB", 4, "Dois bytes distintos");
    testarEntrada("BANANA", 9, "Frequencias de BANANA");
    testarEntrada("AAAAABBCCD", 18, "Frequencias distintas e custo otimo");
    testarEntrada("ABCD", 8, "Frequencias iguais");
    testarEntrada(std::string("\0\0A", 3), 3, "Byte nulo");

    std::string todos;
    for (int i = 0; i < 256; ++i) {
        unsigned char byte = static_cast<unsigned char>(i);
        todos.append(reinterpret_cast<const char*>(&byte), 1);
    }
    testarEntrada(todos, 2048, "Todos os 256 valores de byte");
    testReconstrucao();
    testClear();

    fs::remove(diretorio / "entrada.bin");
    fs::remove(diretorio);
    std::cout << "\nTodos os testes de HuffmanTree passaram!\n";
}