#include <cassert>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include "FrequencyCounter.h"

#ifdef NDEBUG
#error Compile sem NDEBUG para habilitar os testes.
#endif

namespace fs = std::filesystem;
const fs::path diretorio = "frequency_test_data";

void criarArquivo(const std::string& nome, const std::string& conteudo) {
    std::ofstream arquivo(diretorio / nome, std::ios::binary);
    if (!arquivo) {
        throw std::runtime_error("Nao foi possivel criar arquivo de teste.");
    }
    arquivo.write(conteudo.data(),
                  static_cast<std::streamsize>(conteudo.size()));
    arquivo.close();
    if (arquivo.fail()) {
        throw std::runtime_error("Erro ao gravar arquivo de teste.");
    }
}

void testArquivoSimples() {
    criarArquivo("simples.txt", "BANANA");
    FrequencyCounter contador;
    contador.contar((diretorio / "simples.txt").string());
    assert(contador.getFrequencia('A') == 3);
    assert(contador.getFrequencia('B') == 1);
    assert(contador.getFrequencia('N') == 2);
    assert(contador.getFrequencia('C') == 0);
    assert(contador.getTotalBytes() == 6);
    std::cout << "[PASS] Arquivo de texto simples\n";
}

void testCaracteresRepetidos() {
    criarArquivo("repetidos.txt", "AAAAAA");
    FrequencyCounter contador;
    contador.contar((diretorio / "repetidos.txt").string());
    assert(contador.getFrequencia('A') == 6);
    assert(contador.getTotalBytes() == 6);
    std::cout << "[PASS] Caracteres repetidos\n";
}

void testEspacosEQuebrasDeLinha() {
    criarArquivo("espacos.txt", "A B\nA\tB\r\n");
    FrequencyCounter contador;
    contador.contar((diretorio / "espacos.txt").string());
    assert(contador.getFrequencia('A') == 2);
    assert(contador.getFrequencia('B') == 2);
    assert(contador.getFrequencia(' ') == 1);
    assert(contador.getFrequencia('\n') == 2);
    assert(contador.getFrequencia('\t') == 1);
    assert(contador.getFrequencia('\r') == 1);
    assert(contador.getTotalBytes() == 9);
    std::cout << "[PASS] Espacos e quebras de linha\n";
}

void testArquivoVazio() {
    criarArquivo("vazio.txt", "");
    FrequencyCounter contador;
    contador.contar((diretorio / "vazio.txt").string());
    assert(contador.getTotalBytes() == 0);
    for (int i = 0; i < 256; i++) {
        assert(contador.getFrequencia(static_cast<unsigned char>(i)) == 0);
    }
    std::cout << "[PASS] Arquivo vazio\n";
}

void testTodosOsBytes() {
    std::string conteudo;
    for (int i = 0; i < 256; i++) {
        unsigned char byte = static_cast<unsigned char>(i);
        conteudo.append(reinterpret_cast<const char*>(&byte), 1);
    }
    criarArquivo("binario.bin", conteudo);
    FrequencyCounter contador;
    contador.contar((diretorio / "binario.bin").string());
    assert(contador.getTotalBytes() == 256);
    for (int i = 0; i < 256; i++) {
        assert(contador.getFrequencia(static_cast<unsigned char>(i)) == 1);
    }
    std::cout << "[PASS] Todos os 256 valores de byte\n";
}

void testReutilizacao() {
    criarArquivo("primeiro.txt", "BANANA");
    criarArquivo("segundo.txt", "ABACATE");
    FrequencyCounter contador;
    contador.contar((diretorio / "primeiro.txt").string());
    contador.contar((diretorio / "segundo.txt").string());
    assert(contador.getFrequencia('A') == 3);
    assert(contador.getFrequencia('B') == 1);
    assert(contador.getFrequencia('N') == 0);
    assert(contador.getFrequencia('C') == 1);
    assert(contador.getFrequencia('T') == 1);
    assert(contador.getFrequencia('E') == 1);
    assert(contador.getTotalBytes() == 7);
    std::cout << "[PASS] Reutilizacao do contador\n";
}

void testTabelaFrequencias() {
    criarArquivo("tabela.txt", "BANANA");
    FrequencyCounter contador;
    contador.contar((diretorio / "tabela.txt").string());
    std::uint64_t soma = 0;
    for (int i = 0; i < 256; i++) {
        const auto byte = static_cast<unsigned char>(i);
        const auto freq = contador.getFrequencia(byte);
        const std::uint64_t esperada =
            byte == 'A' ? 3 : byte == 'B' ? 1 : byte == 'N' ? 2 : 0;
        assert(freq == esperada);
        soma += freq;
    }
    assert(soma == contador.getTotalBytes());
    std::cout << "[PASS] Consistencia da tabela de frequencias\n";
}

void testArquivoInexistente() {
    FrequencyCounter contador;
    bool excecao = false;
    try {
        contador.contar((diretorio / "inexistente.txt").string());
    } catch (const std::runtime_error&) {
        excecao = true;
    }
    assert(excecao);
    std::cout << "[PASS] Tratamento de arquivo inexistente\n";
}

int main() {
    if (!fs::create_directory(diretorio)) {
        throw std::runtime_error("O diretorio de testes ja existe.");
    }

    testArquivoSimples();
    testCaracteresRepetidos();
    testEspacosEQuebrasDeLinha();
    testArquivoVazio();
    testTodosOsBytes();
    testReutilizacao();
    testTabelaFrequencias();
    testArquivoInexistente();

    fs::remove_all(diretorio);
    std::cout << "\nTodos os testes de FrequencyCounter passaram!\n";
    return 0;
}