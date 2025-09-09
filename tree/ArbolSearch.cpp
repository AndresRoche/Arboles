#ifndef BINARY_SEARCH_TREE
#define BINARY_SEARCH_TREE
#include "ArbolBinario.cpp"

template <typename T>
class ArbolSearch : public ArbolBinario<T> {

    private:
        NodeBin<T>* removeRec(NodeBin<T>* current, T value);
        NodeBin<T>* findMin(NodeBin<T>* node);

    public:

        ArbolSearch(NodeBin<T> *raiz) : ArbolBinario<T>(raiz) {}
        ArbolSearch(const T &Info) : ArbolBinario<T>(Info) {}
        ArbolSearch(const ArbolBinario<T> &hijoIzq, const ArbolBinario<T> &hijoDer) : ArbolBinario<T>(hijoIzq, hijoDer) {}

        ArbolSearch() : ArbolBinario<T>() {}

        void insert(T value);

        bool contains(T value);

        void remove(T value);
};

template <typename T>
void ArbolSearch<T>::insert(T value) {

    NodeBin<T>* newNode = new NodeBin<T>(value);
    if (this->raiz == NULL) {
        this->raiz = newNode;
        this->peso++;
        return;
    }

    NodeBin<T>* current = this->raiz;
 

    while (true) {

        if (value < current->getInfo()) {
            if (current->getHijoIzq() != NULL) {
                current = current->getHijoIzq();
            } else {
                current->setHijoIzq(newNode);
                this->peso++;
                break;
            }
        } else {
            if (current->getHijoDer() != NULL) {
                current = current->getHijoDer();
            } else {
                current->setHijoDer(newNode);
                this->peso++;
                break;
            }
        }
    }
}

template <typename T>
bool ArbolSearch<T>::contains(T value) {

    NodeBin<T>* current = this->raiz;

    while (current != NULL) {
        if (value == current->getInfo()) {
            return true;
        } else if (value < current->getInfo()) {
            current = current->getHijoIzq();
        } else {
            current = current->getHijoDer();
        }
    }
    return false;
}

template <typename T>
NodeBin<T>* ArbolSearch<T>::findMin(NodeBin<T>* node) {
    NodeBin<T>* current = node;
    // El nodo más a la izquierda es el mínimo
    while (current && current->getHijoIzq() != NULL) {
        current = current->getHijoIzq();
    }
    return current;
}

template <typename T>
void ArbolSearch<T>::remove(T value) {
    this->raiz = removeRec(this->raiz, value);
}

template <typename T>
NodeBin<T>* ArbolSearch<T>::removeRec(NodeBin<T>* current, T value) {
    // Caso base: si el árbol está vacío o no se encuentra el nodo
    if (current == NULL) {
        return current;
    }

    // Buscar el nodo a eliminar
    if (value < current->getInfo()) {
        current->setHijoIzq(removeRec(current->getHijoIzq(), value));
    } else if (value > current->getInfo()) {
        current->setHijoDer(removeRec(current->getHijoDer(), value));
    } else {
        // Nodo encontrado. Ahora a eliminarlo.

        // Caso 1: Nodo con un hijo o sin hijos
        if (current->getHijoIzq() == NULL) {
            NodeBin<T>* temp = current->getHijoDer();
            delete current;
            this->peso--;
            return temp;
        } else if (current->getHijoDer() == NULL) {
            NodeBin<T>* temp = current->getHijoIzq();
            delete current;
            this->peso--;
            return temp;
        }

        // Caso 2: Nodo con dos hijos
        NodeBin<T>* temp = findMin(current->getHijoDer()); // Encontrar el sucesor in-orden
        current->setInfo(temp->getInfo()); // Copiar el valor del sucesor
        current->setHijoDer(removeRec(current->getHijoDer(), temp->getInfo())); // Eliminar el sucesor
    }
    return current;
}

#endif