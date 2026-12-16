#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include <string>
#include "Dict.h"
#include "TableEntry.h"
#include "ListLinked.h"

template <typename V>
class HashTable : public Dict<V> {
    private:
        int n;                               // cuantos pares hay guardados
        int max;                             // numero total de cubetas
        ListLinked<TableEntry<V>>* table;    // array dinamico de listas enlazadas

        // funcion hash: suma los codigos ASCII de la clave y hace modulo max
        int h(std::string key) {
            int suma = 0;
            for (size_t i = 0; i < key.size(); i++) {
                suma += int(key.at(i));
            }
            return suma % max;
        }

    public:
        HashTable(int size) {
            table = new ListLinked<TableEntry<V>>[size];
            n = 0;
            max = size;
        }

        ~HashTable() override {
            delete[] table;
        }

        int capacity() {
            return max;
        }

        void insert(std::string key, V value) override {
            int idx = h(key);
            if (table[idx].search(TableEntry<V>(key)) != -1) {
                throw std::runtime_error("Key '" + key + "' already exists!");
            }
            // inserto al principio de la cubeta (O(1) en lista enlazada)
            table[idx].prepend(TableEntry<V>(key, value));
            n++;
        }

        V search(std::string key) override {
            int idx = h(key);
            int pos = table[idx].search(TableEntry<V>(key));
            if (pos == -1) {
                throw std::runtime_error("Key '" + key + "' not found!");
            }
            return table[idx].get(pos).value;
        }

        V remove(std::string key) override {
            int idx = h(key);
            int pos = table[idx].search(TableEntry<V>(key));
            if (pos == -1) {
                throw std::runtime_error("Key '" + key + "' not found!");
            }
            TableEntry<V> te = table[idx].remove(pos);
            n--;
            return te.value;
        }

        int entries() override {
            return n;
        }

        V operator[](std::string key) {
            return search(key);
        }

        friend std::ostream& operator<<(std::ostream &out, const HashTable<V> &th) {
            out << "HashTable [entries: " << th.n << ", capacity: " << th.max << "]\n";
            out << "==============\n\n";
            for (int i = 0; i < th.max; i++) {
                out << "== Cubeta " << i << " ==\n\n";
                out << th.table[i] << "\n\n";
            }
            out << "==============\n";
            return out;
        }
};

#endif
