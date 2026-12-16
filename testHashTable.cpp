#include <iostream>
#include <stdexcept>
#include "HashTable.h"

int main() {
    HashTable<int> dict(3);
    dict.insert("One", 1);
    dict.insert("Two", 2);
    dict.insert("Three", 3);
    dict.insert("Four", 4);
    dict.insert("Five", 5);
    dict.insert("Six", 6);

    std::cout << dict << std::endl;
    std::cout << "entries=" << dict.entries() << " capacity=" << dict.capacity() << std::endl;
    std::cout << "search(One)=" << dict.search("One") << " dict[Four]=" << dict["Four"] << std::endl;
    std::cout << "remove(Three)=" << dict.remove("Three") << " -> entries=" << dict.entries() << std::endl;

    try {
        dict.insert("One", 99);
    } catch (std::runtime_error &e) {
        std::cout << "Excepcion duplicado OK: " << e.what() << std::endl;
    }
    try {
        dict.search("Ten");
    } catch (std::runtime_error &e) {
        std::cout << "Excepcion no encontrado OK: " << e.what() << std::endl;
    }
    return 0;
}
