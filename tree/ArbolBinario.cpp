#ifndef ARBOLBINARIO_CPP
#define ARBOLBINARIO_CPP

#include <iostream>
#include "NodeBin.cpp"
#include <vector>
#include <stdexcept>

template <typename T>
class ArbolBinario
{

protected:
    NodeBin<T> *raiz;
    int peso;

    void preOrdenRec(NodeBin<T> *nodo, std::vector<T> &result);
    void inOrdenRec(NodeBin<T> *nodo, std::vector<T> &result);
    void postOrdenRec(NodeBin<T> *nodo, std::vector<T> &result);
    void porNivelesRec(NodeBin<T> *nodo, std::vector<std::vector<T> > &result, size_t nivel);

    void getHojasRec(NodeBin<T> *nodo, std::vector<T> &result);
    void getPesoRecorrido(NodeBin<T> *nodo, int &peso);
    void vaciarRec(NodeBin<T> *nodo);
    void getAlturaRec(NodeBin<T> *nodo, int &altura, int &max);

    NodeBin<T>* insertPreOrdenRec(std::vector<T>& preOrden, std::vector<T>& inOrden, int& preOrdenIndex, int inOrdenStart, int inOrdenEnd);
    NodeBin<T>* insertPostOrdenRec(std::vector<T>& inOrden, std::vector<T>& postOrden, int& postOrdenIndex, int inOrdenStart, int inOrdenEnd);

    NodeBin<T> *copiarNodoRec(NodeBin<T> *nodo);

    void imprimir(std::ostream &os, NodeBin<T> *nodoN, int stacfunc) const;

public:
    ArbolBinario(NodeBin<T> *raiz = NULL) : raiz(raiz),
                                            peso(0) {};

    ArbolBinario(const T &Info) : raiz(new NodeBin<T>(Info, NULL, NULL)),
                                  peso(1) {};

    ArbolBinario(const T &Info, const ArbolBinario<T> &hijoIzq, const ArbolBinario<T> &hijoDer);

    ArbolBinario(const ArbolBinario<T> &otro);

    ~ArbolBinario();

    inline NodeBin<T> *getRaiz() const { return this->raiz; }

    inline void setRaiz(NodeBin<T> *raiz) { this->raiz = raiz; }

    inline int getPeso() { return this->peso; }

    inline T getRaizInfo() const { return this->raiz->getInfo(); }
    inline void setRaizInfo(const T &info) { this->raiz->setInfo(info); }





    int getAltura();

    bool esVacio() const { return this->peso == 0; }

    void insertPreOrden(std::vector<T> & preOrden, std::vector<T> & inOrden);
    void insertPostOrden(std::vector<T>& inOrden, std::vector<T>& postOrden);
    

    std::vector<std::vector<T> > porNivelesMatriz();

    std::vector<T> preOrden();
    std::vector<T> inOrden();
    std::vector<T> postOrden();
    std::vector<T> porNiveles();
    std::vector<T> getHojas();

    void copiar(ArbolBinario &otro);
    void vaciar();

    template <typename S>
    friend std::ostream &operator<<(std::ostream &os, const ArbolBinario<S> &raiz);
};

template <typename T>
ArbolBinario<T>::ArbolBinario(const T &Info, const ArbolBinario<T> &hijoIzq, const ArbolBinario<T> &hijoDer)
{
    this->peso = 0;
    NodeBin<T> *nuevoHijoIzq = this->copiarNodoRec(hijoIzq.getRaiz());
    NodeBin<T> *nuevoHijoDer = this->copiarNodoRec(hijoDer.getRaiz());
    this->raiz = new NodeBin<T>(Info, nuevoHijoIzq, nuevoHijoDer);
    this->peso++; // Contar el nuevo nodo raíz
};

template <typename T>
ArbolBinario<T>::ArbolBinario(const ArbolBinario<T> &otro)
{
    this->peso = 0;
    this->raiz = this->copiarNodoRec(otro.getRaiz());
};

template <typename T>
ArbolBinario<T>::~ArbolBinario()
{
    this->vaciar();
}

template <typename T>
void ArbolBinario<T>::getPesoRecorrido(NodeBin<T> *nodo, int &peso)
{
    if (nodo)
    {
        peso++;
        getPesoRecorrido(nodo->getHijoIzq(), peso);
        getPesoRecorrido(nodo->getHijoDer(), peso);
    }
}

template <typename T>
std::vector<T> ArbolBinario<T>::preOrden()
{
    std::vector<T> result;
    this->preOrdenRec(this->raiz, result);
    return result;
}

template <typename T>
void ArbolBinario<T>::preOrdenRec(NodeBin<T> *nodo, std::vector<T> &result)
{
    if (nodo)
    {
        result.push_back(nodo->getInfo());
        this->preOrdenRec(nodo->getHijoIzq(), result);
        this->preOrdenRec(nodo->getHijoDer(), result);
    }
}

template <typename T>
std::vector<T> ArbolBinario<T>::inOrden()
{
    std::vector<T> result;
    this->inOrdenRec(this->raiz, result);
    return result;
}

template <typename T>
void ArbolBinario<T>::inOrdenRec(NodeBin<T> *nodo, std::vector<T> &result)
{
    if (nodo)
    {
        this->inOrdenRec(nodo->getHijoIzq(), result);
        result.push_back(nodo->getInfo());
        this->inOrdenRec(nodo->getHijoDer(), result);
    }
}

template <typename T>
std::vector<T> ArbolBinario<T>::postOrden()
{
    std::vector<T> result;
    this->postOrdenRec(this->raiz, result);
    return result;
}

template <typename T>
void ArbolBinario<T>::postOrdenRec(NodeBin<T> *nodo, std::vector<T> &result)
{
    if (nodo)
    {
        this->postOrdenRec(nodo->getHijoIzq(), result);
        this->postOrdenRec(nodo->getHijoDer(), result);
        result.push_back(nodo->getInfo());
    }
}

template <typename T>
int ArbolBinario<T>::getAltura()
{
    if (this->esVacio())
        return 0;
    int altura = 0;
    int max = 0;
    this->getAlturaRec(this->raiz, altura, max);
    return max;
}

template <typename T>
void ArbolBinario<T>::getAlturaRec(NodeBin<T> *nodo, int &altura, int &max)
{
    if (nodo)
    {
        altura++;
        if (altura > max)
            max = altura;
        getAlturaRec(nodo->getHijoIzq(), altura, max);
        getAlturaRec(nodo->getHijoDer(), altura, max);
        altura--;
    }
}

template <typename T>
std::vector<T> ArbolBinario<T>::getHojas()
{
    std::vector<T> result;
    this->getHojasRec(this->raiz, result);
    return result;
}

template <typename T>
void ArbolBinario<T>::getHojasRec(NodeBin<T> *nodo, std::vector<T> &result)
{
    if (nodo != NULL)
    {
        if (nodo->getHijoIzq() == NULL && nodo->getHijoDer() == NULL)
            result.push_back(nodo->getInfo());
        this->getHojasRec(nodo->getHijoIzq(), result);
        this->getHojasRec(nodo->getHijoDer(), result);
    }
}

template <typename T>
NodeBin<T> *ArbolBinario<T>::copiarNodoRec(NodeBin<T> *nodo)
{
    if (nodo != NULL)
    {
        this->peso++;
        NodeBin<T> *nuevo = new NodeBin<T>(nodo->getInfo());

        nuevo->setHijoIzq(this->copiarNodoRec(nodo->getHijoIzq()));
        nuevo->setHijoDer(this->copiarNodoRec(nodo->getHijoDer()));

        return nuevo;
    }
    else
        return NULL;
}



template <typename T>
void ArbolBinario<T>::porNivelesRec(NodeBin<T> *nodo, std::vector<std::vector<T> > &result, size_t nivel)
{
    if (nodo)
    {
        if(result.size() < nivel)
            result.push_back(std::vector<T> ());

        result[nivel-1].push_back(nodo->getInfo());

        porNivelesRec(nodo->getHijoIzq(), result, nivel+1);
        porNivelesRec(nodo->getHijoDer(), result, nivel+1);
    }
}

template <typename T>
std::vector<std::vector<T> > ArbolBinario<T>::porNivelesMatriz()
{
    std::vector<std::vector<T> > result;

    this->porNivelesRec(this->raiz, result, 1);

    return result;
    
}

template <typename T>
std::vector<T> ArbolBinario<T>::porNiveles()
{
    std::vector<std::vector<T> > result = this->porNivelesMatriz();

    typename std::vector<std::vector<T> >::iterator it;
    typename std::vector<T>::iterator it2;

    std::vector<T> result2;

    for(it = result.begin(); it != result.end(); ++it){
        for(it2 = it->begin(); it2 != it->end(); ++it2){
            result2.push_back(*it2);
        }
    }

    return result2;
}



template <typename T>
void ArbolBinario<T>::copiar(ArbolBinario<T> &otro)
{
    this->vaciar();
    this->peso = 0;
    this->raiz = this->copiarNodoRec(otro.getRaiz());
}

template <typename T>
void ArbolBinario<T>::vaciarRec(NodeBin<T> *nodo)
{
    if (nodo != NULL)
    {
        this->vaciarRec(nodo->getHijoIzq());
        this->vaciarRec(nodo->getHijoDer());
        delete nodo;
    }
}

template <typename T>
void ArbolBinario<T>::vaciar()
{
    this->vaciarRec(this->raiz);
    this->raiz = NULL;
    this->peso = 0;
}





template <typename T>
void ArbolBinario<T>::insertPreOrden(std::vector<T>& preOrden, std::vector<T>& inOrden) {
    this->vaciar();
    int preOrdenIndex = 0;
    this->raiz = this->insertPreOrdenRec(preOrden, inOrden, preOrdenIndex, 0, inOrden.size() - 1);
    this->peso = inOrden.size();
}


template <typename T>
NodeBin<T>* ArbolBinario<T>::insertPreOrdenRec(std::vector<T>& preOrden, std::vector<T>& inOrden, int& preOrdenIndex, int inOrdenStart, int inOrdenEnd) {
    if (inOrdenStart > inOrdenEnd) {
        return NULL;
    }

    T rootValue = preOrden[preOrdenIndex++];
    NodeBin<T>* newNode = new NodeBin<T>(rootValue);

    int inOrdenIndex = -1;
    for (int i = inOrdenStart; i <= inOrdenEnd; ++i) {
        if (inOrden[i] == rootValue) {
            inOrdenIndex = i;
            break;
        }
    }
    if (inOrdenIndex == -1) {
        throw std::runtime_error("Invalid tree traversals provided.");
    }

    newNode->setHijoIzq(insertPreOrdenRec(preOrden, inOrden, preOrdenIndex, inOrdenStart, inOrdenIndex - 1));
    newNode->setHijoDer(insertPreOrdenRec(preOrden, inOrden, preOrdenIndex, inOrdenIndex + 1, inOrdenEnd));

    return newNode;
}

template <typename T>
void ArbolBinario<T>::insertPostOrden(std::vector<T>& inOrden, std::vector<T>& postOrden) {
    this->vaciar();
    int postOrdenIndex = postOrden.size() - 1;
    this->raiz = this->insertPostOrdenRec(inOrden, postOrden, postOrdenIndex, 0, inOrden.size() - 1);
    this->peso = inOrden.size();
}

template <typename T>
NodeBin<T>* ArbolBinario<T>::insertPostOrdenRec(std::vector<T>& inOrden, std::vector<T>& postOrden, int& postOrdenIndex, int inOrdenStart, int inOrdenEnd) {
    if (inOrdenStart > inOrdenEnd) {
        return NULL;
    }

    T rootValue = postOrden[postOrdenIndex--];
    NodeBin<T>* newNode = new NodeBin<T>(rootValue);

    int inOrdenIndex = -1;
    for (int i = inOrdenStart; i <= inOrdenEnd; ++i) {
        if (inOrden[i] == rootValue) {
            inOrdenIndex = i;
            break;
        }
    }
    if (inOrdenIndex == -1) {
        throw std::runtime_error("Invalid tree traversals provided.");
    }

    newNode->setHijoDer(insertPostOrdenRec(inOrden, postOrden, postOrdenIndex, inOrdenIndex + 1, inOrdenEnd));
    newNode->setHijoIzq(insertPostOrdenRec(inOrden, postOrden, postOrdenIndex, inOrdenStart, inOrdenIndex - 1));

    return newNode;
}




template <typename S>
std::ostream &operator<<(std::ostream &os, const ArbolBinario<S> &raiz)
{
    int stackfunc = 1;
    if (raiz.esVacio())
    {
        os << "Arbol vacio" << std::endl;
        return os;
    }
    os << " " << raiz.getRaizInfo() << "\n ";

    raiz.imprimir(os, raiz.getRaiz()->getHijoIzq(), stackfunc);
    raiz.imprimir(os, raiz.getRaiz()->getHijoDer(), stackfunc);

    return os;
}

template <typename T>
void ArbolBinario<T>::imprimir(std::ostream &os, NodeBin<T> *nodoN, int stackfunc) const
{
    if (nodoN != NULL)
    {
        for (int i = 0; i < stackfunc; i++)
        {
            if (i == stackfunc - 1)
                os << "└";
            else
                os << "| ";
        }

        os << "─" << nodoN->getInfo() << "\n ";

        imprimir(os, nodoN->getHijoIzq(), stackfunc + 1);
        imprimir(os, nodoN->getHijoDer(), stackfunc + 1);
    }
}

#endif // ARBOLBINARIO_CPP