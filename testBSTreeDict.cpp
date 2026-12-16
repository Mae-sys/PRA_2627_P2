#include <iostream>
#include <stdexcept>
#include "BSTreeDict.h"

int main() {
    BSTreeDict<int> dict;
    dict.insert("c", 3);
    dict.insert("f", 6);
    dict.insert("a", 1);
    dict.insert("b", 2);
    dict.insert("d", 4);
    dict.insert("e", 5);

    std::cout << "dict (" << dict.entries() << "): " << dict << std::endl;
    std::cout << "search(c)=" << dict.search("c") << " dict[e]=" << dict["e"] << std::endl;
    std::cout << "remove(c)=" << dict.remove("c") << " -> (" << dict.entries() << "): " << dict << std::endl;

    try {
        dict.search("z");
    } catch (std::runtime_error &e) {
        std::cout << "Excepcion no encontrado OK: " << e.what() << std::endl;
    }
    return 0;
}
