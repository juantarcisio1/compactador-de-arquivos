#include "HuffmanTree.h"
#include "MinHeap.h"
#include <cstdint>

struct CompareHuffmanNodes {
    bool operator()(const HuffmanNode* a, const HuffmanNode* b) const {
        return ((a->freq) < (b->freq));
    }
};

void HuffmanTree::construir(const FrequencyCounter& contador) {
    clear();
    MinHeap<HuffmanNode*, CompareHuffmanNodes> heap;

    for(int i = 0; i < 256; i++) {
        unsigned char byte = static_cast<unsigned char>(i);
        std::uint64_t frequencia = contador.getFrequencia(byte);
        if (frequencia > 0) {
            HuffmanNode* no = new HuffmanNode(byte, frequencia);
            heap.insert(no);
        }
    }

    if (heap.isEmpty()) {
        raiz = nullptr;
        return;
    }

    while (heap.size() > 1) {
        HuffmanNode* esquerda = heap.extractMin();
        HuffmanNode* direita = heap.extractMin();

        HuffmanNode* pai = new HuffmanNode(esquerda, direita);
        heap.insert(pai);
    }
    raiz = heap.extractMin();
}

const HuffmanNode* HuffmanTree::getRaiz() const {
    return raiz;
}

bool HuffmanTree::isEmpty() const {
    return (raiz == nullptr);
}

void HuffmanTree::clear() {
    destruir(raiz);
    raiz = nullptr;
}

void HuffmanTree::destruir(HuffmanNode* no) {
    if (no == nullptr) {
        return;
    }

    destruir(no->esquerda);
    destruir(no->direita);
    
    delete no;
}

HuffmanTree::~HuffmanTree() {
    clear();
}