#ifndef LISTLINKED_H
#define LISTLINKED_H

#include <ostream>
#include <stdexcept>
#include "List.h"
#include "Node.h"

template <typename T>
class ListLinked : public List<T> {
    private:
        Node<T>* first; // puntero al primer nodo
        int n;

    public:
        ListLinked() {
            first = nullptr;
            n = 0;
        }

        // voy guardando el siguiente antes de borrar el actual
        ~ListLinked() override {
            while (first != nullptr) {
                Node<T>* aux = first->next;
                delete first;
                first = aux;
            }
        }

        void insert(int pos, T e) override {
            if (pos < 0 || pos > n) {
                throw std::out_of_range("Posicion invalida");
            }
            if (pos == 0) {
                first = new Node<T>(e, first);
            } else {
                // me paro en el nodo anterior a pos
                Node<T>* aux = first;
                for (int i = 0; i < pos - 1; i++) {
                    aux = aux->next;
                }
                aux->next = new Node<T>(e, aux->next);
            }
            n++;
        }

        void append(T e) override {
            insert(n, e);
        }

        void prepend(T e) override {
            insert(0, e);
        }

        T remove(int pos) override {
            if (pos < 0 || pos >= n) {
                throw std::out_of_range("Posicion invalida");
            }
            Node<T>* borrar;
            if (pos == 0) {
                borrar = first;
                first = first->next;
            } else {
                Node<T>* aux = first;
                for (int i = 0; i < pos - 1; i++) {
                    aux = aux->next;
                }
                borrar = aux->next;
                aux->next = borrar->next;
            }
            T val = borrar->data;
            delete borrar;
            n--;
            return val;
        }

        T get(int pos) override {
            if (pos < 0 || pos >= n) {
                throw std::out_of_range("Posicion invalida");
            }
            Node<T>* aux = first;
            for (int i = 0; i < pos; i++) {
                aux = aux->next;
            }
            return aux->data;
        }

        int search(T e) override {
            Node<T>* aux = first;
            int i = 0;
            while (aux != nullptr) {
                if (aux->data == e) {
                    return i;
                }
                aux = aux->next;
                i++;
            }
            return -1;
        }

        bool empty() override {
            return n == 0;
        }

        int size() override {
            return n;
        }

        T operator[](int pos) {
            return get(pos);
        }

        friend std::ostream& operator<<(std::ostream &out, const ListLinked<T> &list) {
            out << "List => [";
            Node<T>* aux = list.first;
            while (aux != nullptr) {
                out << aux->data;
                if (aux->next != nullptr) out << ", ";
                aux = aux->next;
            }
            out << "]";
            return out;
        }
};

#endif
