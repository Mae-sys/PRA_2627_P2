#ifndef TABLEENTRY_H
#define TABLEENTRY_H

#include <string>
#include <ostream>

// un par clave->valor; ==, !=, < y > comparan SOLO la clave
template <typename V>
class TableEntry {
    public:
        std::string key;
        V value;

        TableEntry(std::string key, V value) : key(key), value(value) {}
        TableEntry(std::string key) : key(key), value{} {}
        TableEntry() : key(""), value{} {}

        friend bool operator==(const TableEntry<V> &te1, const TableEntry<V> &te2) {
            return te1.key == te2.key;
        }

        friend bool operator!=(const TableEntry<V> &te1, const TableEntry<V> &te2) {
            return te1.key != te2.key;
        }

        // estos dos se usan en la parte 2 para ordenar en el arbol (ABB)
        friend bool operator<(const TableEntry<V> &te1, const TableEntry<V> &te2) {
            return te1.key < te2.key;
        }

        friend bool operator>(const TableEntry<V> &te1, const TableEntry<V> &te2) {
            return te1.key > te2.key;
        }

        friend std::ostream& operator<<(std::ostream &out, const TableEntry<V> &te) {
            out << "('" << te.key << "' => " << te.value << ")";
            return out;
        }
};

#endif
