#ifndef HUFFMAN_TREE_H
#define HUFFMAN_TREE_H

#include "HuffmanNode.h"
#include "FrequencyCounter.h"

class HuffmanTree {
    private:
        HuffmanNode* raiz = nullptr;

        void destruir(HuffmanNode* no);
    
    public:
        HuffmanTree() = default;
        ~HuffmanTree();

        HuffmanTree(const HuffmanTree&) = delete;
        HuffmanTree& operator=(const HuffmanTree&) = delete;

        void construir(const FrequencyCounter& contador);
        const HuffmanNode* getRaiz() const;
        bool isEmpty() const;
        void clear();
};

#endif