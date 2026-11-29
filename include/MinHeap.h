#ifndef MIN_HEAP_H
#define MIN_HEAP_H

#include <vector>
#include <cstddef>
#include <functional>
#include <stdexcept>
#include <utility>

template<typename T, typename Compare = std::less<T>>
class MinHeap {
    private:
        std::vector<T> elementos;
        Compare comparar{};

        void siftUp(std::size_t i) {
            while (i > 0) {
                std::size_t pai = (i-1)/2;

                if (comparar(elementos[i], elementos[pai])) {
                    std::swap(elementos[i], elementos[pai]);
                    i = pai;
                } else {
                    break;
                }
            }
        }

        void siftDown(std::size_t i) {
            while (true) {
                std::size_t menor = i;
                std::size_t esquerda = 2*i + 1;
                std::size_t direita = 2*i + 2;

                if ((esquerda < elementos.size()) && (comparar(elementos[esquerda], elementos[menor]))) {
                    menor = esquerda;
                }

                if ((direita < elementos.size()) && (comparar(elementos[direita], elementos[menor]))) {
                    menor = direita;
                }

                if (menor == i) {
                    break;
                }

                std::swap(elementos[i], elementos[menor]);
                i = menor;
            }
        }

    public:
        void insert(const T& elemento) {
            elementos.push_back(elemento);
            siftUp(elementos.size() - 1);
        }

        T extractMin() {
            if (isEmpty()) {
                throw std::out_of_range("A heap esta vazia.");
            }

            T menor = elementos[0];
            elementos[0] = elementos.back();
            elementos.pop_back();

            if (!isEmpty()) {
                siftDown(0);
            }

            return menor;
        }

        const T& getMin() const {
            if (isEmpty()) {
                throw std::out_of_range("A heap esta vazia.");
            }

            return elementos[0];
        }

        bool isEmpty() const {
            return elementos.empty();
        }

        std::size_t size() const {
            return elementos.size();
        }

        void clear() {
            elementos.clear();
        }
};

#endif