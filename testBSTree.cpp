#include <iostream>
#include <stdexcept>
#include "BSTree.h"

int main() {
    BSTree<int> bst;
    int vals[] = {15, 7, 18, 3, 11, 21, 9};
    for (int v : vals) {
        bst.insert(v);
    }
    std::cout << "Inorden (" << bst.size() << "): " << bst << std::endl;
    std::cout << "search(11)=" << bst.search(11) << " bst[9]=" << bst[9] << std::endl;

    bst.remove(3);  // hoja
    bst.remove(18); // 1 hijo
    bst.remove(7);  // 2 hijos
    bst.remove(15); // raiz con 2 hijos
    std::cout << "Tras borrar 3,18,7,15 (" << bst.size() << "): " << bst << std::endl;

    try {
        bst.insert(11);
    } catch (std::runtime_error &e) {
        std::cout << "Excepcion duplicado OK: " << e.what() << std::endl;
    }
    try {
        bst.remove(99);
    } catch (std::runtime_error &e) {
        std::cout << "Excepcion no encontrado OK: " << e.what() << std::endl;
    }
    return 0;
}
