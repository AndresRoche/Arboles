#ifndef ARBOLN_CPP
#define ARBOLN_CPP

#include <iostream>
#include "NodeArbolN.cpp"
#include <vector>
#include <algorithm>
#include <stdexcept>

template <typename T>
class ArbolN
{

private:
    NodeArbolN<T> *raiz;
    int peso;

    void preOrdenRec(NodeArbolN<T> *nodo, std::vector<T> &result);
    void inOrdenRec(NodeArbolN<T> *nodo, std::vector<T> &result);
    void postOrdenRec(NodeArbolN<T> *nodo, std::vector<T> &result);
    void porNivelesRec(NodeArbolN<T> *nodo, std::vector<std::vector<T> > &result, size_t nivel);

    void getHojasRec(NodeArbolN<T> *nodo, std::vector<T> &result);
    void getPesoRecorrido(NodeArbolN<T> *nodo, int &peso);
    void vaciarRec(NodeArbolN<T> *nodo);
    void getAlturaRec(NodeArbolN<T> *nodo, int &altura, int& max);
    
    NodeArbolN<T> * find(const T& info, NodeArbolN<T> * nodo, bool& band);

    NodeArbolN<T> * copiarNodoRec(NodeArbolN<T> *nodo);

    void imprimir(std::ostream& os, NodeArbolN<T> * nodoN, int stacfunc) const;

public:
    ArbolN();
    ArbolN(NodeArbolN<T> * raiz);
    ArbolN(const ArbolN<T> & otro);
    ArbolN(const T &info, const std::vector<ArbolN<T> > &hijos = std::vector<ArbolN<T> >());
    

    ~ArbolN();

    inline NodeArbolN<T> *getRaiz() const { return this->raiz; }

    inline void setRaiz(NodeArbolN<T> *raiz) { this->raiz = raiz; }

    inline int getRaizInfo() const { return this->raiz->getInfo(); }

    inline void setRaizInfo(const T &info) { this->raiz->setInfo(info); }

    int getPeso();

    std::vector<T> preOrden();
    std::vector<T> inOrden();
    std::vector<T> postOrden();
    std::vector<T> porNiveles();
    std::vector<T> getHojas();
    int getAltura();
    bool esVacio() { return this->peso == 0; }
    std::vector<ArbolN<T> > getHijos();
    std::vector<std::vector<T> > porNivelesMatriz();
    void insertarSubArbol(ArbolN<T> &subArbol);
    void eliminarSubArbol(const int pos);
    ArbolN<T> getSubArbol(const int pos);
    ArbolN<T> operator[](const int &index);

    NodeArbolN<T> * find(const T& info);

    void copiar(ArbolN<T> &otro);
    void vaciar();

    template <typename S>
    friend std::ostream& operator<<(std::ostream& os, const ArbolN<S> & raiz);
};

template <typename T>
ArbolN<T>::ArbolN()
{
    this->raiz = NULL;
    this->peso = 0;
}

template <typename T>
ArbolN<T>::~ArbolN()
{
    this->vaciar();
}

template <typename T>
void ArbolN<T>::vaciar()
{
    this->vaciarRec(this->raiz);
    this->raiz = NULL;
    this->peso = 0;
}


template <typename T>
void ArbolN<T>::vaciarRec(NodeArbolN<T> *nodo)
{
    if (nodo != NULL)
    {
        vaciarRec(nodo->getHijoIzq());
        vaciarRec(nodo->getHermanoDer());
        delete nodo;
    }
}


template <typename T>
ArbolN<T>::ArbolN(NodeArbolN<T> * raiz)
{
    this->peso = 0;
    this->raiz = this->copiarNodoRec(raiz);
}


template <typename T>
ArbolN<T>::ArbolN(const ArbolN<T> & otro)
{
    this->peso = 0;
    this->raiz = this->copiarNodoRec(otro.getRaiz());
}





template <typename T>
ArbolN<T>::ArbolN(const T &info, const std::vector<ArbolN<T> > &hijos)
{
    this->peso = 1;
    this->raiz = new NodeArbolN<T>(info);

    if(hijos.size() > 0)
    {
        this->raiz->setHijoIzq(this->copiarNodoRec((hijos[0].getRaiz())));

        NodeArbolN<T> * mio = this->raiz->getHijoIzq();

        for(size_t i = 1; i < hijos.size(); i++)
        {
            NodeArbolN<T> * hijo = hijos[i].getRaiz();

            mio->setHermanoDer(this->copiarNodoRec(hijo));
            mio = mio->getHermanoDer();
        
        }
    }

}


template <typename T>
void ArbolN<T>::getPesoRecorrido(NodeArbolN<T> *nodo, int &peso)
{
    if (nodo)
    {
        peso++;
        getPesoRecorrido(nodo->getHijoIzq(), peso);
        getPesoRecorrido(nodo->getHermanoDer(), peso);
    }
}


template <typename T>
std::vector<T> ArbolN<T>::preOrden()
{
    std::vector<T> result;

    this->preOrdenRec(this->raiz, result);

    return result;
}

template <typename T>
void ArbolN<T>::preOrdenRec(NodeArbolN<T> *nodo, std::vector<T> &result)
{
    if (nodo)
    {
        result.push_back(nodo->getInfo());

        this->preOrdenRec(nodo->getHijoIzq(), result);
        
        NodeArbolN<T> * hijos = nodo->getHijoIzq();

        while (hijos != NULL)
        {
            hijos= hijos->getHermanoDer();
            this->preOrdenRec(hijos, result);
        }


    }
}



template <typename T>
std::vector<T> ArbolN<T>::inOrden()
{
    std::vector<T> result;

    this->inOrdenRec(this->raiz, result);

    return result;
}

template <typename T>
void ArbolN<T>::inOrdenRec(NodeArbolN<T> *nodo, std::vector<T> &result)
{
    if (nodo != NULL)
    {

        this->inOrdenRec(nodo->getHijoIzq(), result);
        
        result.push_back(nodo->getInfo());

        NodeArbolN<T> * hijos = nodo->getHijoIzq();

        while (hijos != NULL)
        {
            hijos= hijos->getHermanoDer();
            this->inOrdenRec(hijos, result);
        }
        
    }
}



template <typename T>
std::vector<T> ArbolN<T>::postOrden()
{
    std::vector<T> result;

    this->postOrdenRec(this->raiz, result);

    return result;
}

template <typename T>
void ArbolN<T>::postOrdenRec(NodeArbolN<T> *nodo, std::vector<T> &result)
{
    if (nodo != NULL)
    {

        this->postOrdenRec(nodo->getHijoIzq(), result);
        
        NodeArbolN<T> * hijos = nodo->getHijoIzq();

        while (hijos != NULL)
        {
            hijos= hijos->getHermanoDer();
            this->postOrdenRec(hijos, result);
        }
        
        result.push_back(nodo->getInfo());
    }
}

template <typename T>
int ArbolN<T>::getPeso()
{
    if(this->raiz == NULL) this->peso = 0;
    else if(this->peso == 0)
        this->getPesoRecorrido(this->raiz,this->peso);

    return this->peso;
}



template <typename T>
int ArbolN<T>::getAltura()
{
    int altura = 1;
    int max = -1;

    this->getAlturaRec(this->raiz, altura, max);

    return max;
}

template <typename T>
void ArbolN<T>::getAlturaRec(NodeArbolN<T> *nodo, int &altura, int& max)
{
    if (nodo)
    {
        if(altura > max)
            max = altura;
        altura += 1; 
        getAlturaRec(nodo->getHijoIzq(), altura, max);
        altura -= 1;
        getAlturaRec(nodo->getHermanoDer(), altura, max);
    }
}


template <typename T>
void ArbolN<T>::porNivelesRec(NodeArbolN<T> *nodo, std::vector<std::vector<T> > &result, size_t nivel)
{
    if (nodo)
    {
        if(result.size() < nivel)
            result.push_back(std::vector<T> ());

        result[nivel-1].push_back(nodo->getInfo());

        porNivelesRec(nodo->getHijoIzq(), result, nivel+1);
        porNivelesRec(nodo->getHermanoDer(), result, nivel);
    }
}

template <typename T>
std::vector<std::vector<T> > ArbolN<T>::porNivelesMatriz()
{
    std::vector<std::vector<T> > result;

    this->porNivelesRec(this->raiz, result, 1);

    return result;
    
}

template <typename T>
std::vector<T> ArbolN<T>::porNiveles()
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
std::vector<T> ArbolN<T>::getHojas()
{
    std::vector<T> result;

    this->getHojasRec(this->raiz, result);

    return result;

}

template <typename T>
void ArbolN<T>::insertarSubArbol(ArbolN<T> &subArbol)
{
    this->peso += subArbol.getPeso();

    NodeArbolN<T> * hijos = this->raiz->getHijoIzq();

    if(hijos == NULL)
    {
        this->raiz->setHijoIzq(this->copiarNodoRec(subArbol.getRaiz()));
    }
    else
    {
        while (hijos->getHermanoDer() != NULL)
            hijos = hijos->getHermanoDer();
        
        hijos->setHermanoDer(this->copiarNodoRec(subArbol.getRaiz()));
    }
    
}

template <typename T>
void ArbolN<T>::eliminarSubArbol(const int pos)
{
    if (pos < 0 || this->raiz == NULL || this->raiz->getHijoIzq() == NULL) {
        throw std::runtime_error("Posicion no valida o arbol sin hijos.");
    }

    NodeArbolN<T> * borrar = NULL;
    int pesoBorrado = 0;

    if (pos == 0) {
        borrar = this->raiz->getHijoIzq();
        this->raiz->setHijoIzq(borrar->getHermanoDer());
    }
    else
    {
        NodeArbolN<T> * anterior = this->raiz->getHijoIzq();
        for (int i = 1; i < pos; ++i) { // 'pos' is int, so 'i' as int is fine here.
            if (anterior != NULL) {
                anterior = anterior->getHermanoDer();
            }
        }

        if (anterior == NULL || anterior->getHermanoDer() == NULL) {
            throw std::runtime_error("Posicion no valida.");
        }

        borrar = anterior->getHermanoDer();
        anterior->setHermanoDer(borrar->getHermanoDer());
    }

    if (borrar != NULL) {
        getPesoRecorrido(borrar, pesoBorrado);
        this->peso -= pesoBorrado;
        borrar->setHermanoDer(NULL); // ¡Importante! Evita borrar los hermanos.
        this->vaciarRec(borrar);
    }
}


template <typename T>
ArbolN<T> ArbolN<T>::getSubArbol(const int pos)
{
    if (pos < 0 || this->raiz == NULL || this->raiz->getHijoIzq() == NULL) {
        throw std::runtime_error("Posicion no valida o arbol sin hijos.");
    }

    if(pos == 0 ){
        return ArbolN<T>(this->raiz->getHijoIzq());
    } else {
        NodeArbolN<T> * anterior = this->raiz->getHijoIzq();

        for (int i = 1; i < pos; ++i) { // 'pos' is int, so 'i' as int is fine here.
            if (anterior != NULL) {
                anterior = anterior->getHermanoDer();
            }
        }

        if (anterior == NULL || anterior->getHermanoDer() == NULL) {
            throw std::runtime_error("Posicion no valida.");
        }

        return ArbolN<T>(anterior->getHermanoDer());
    }

}


template <typename T>
ArbolN<T> ArbolN<T>::operator[](const int &index)
{
    return this->getSubArbol(index);  
}

template <typename T>
std::vector<ArbolN<T> > ArbolN<T>::getHijos()
{
    std::vector<ArbolN<T> > result;

    NodeArbolN<T> * hijos = this->raiz->getHijoIzq();

    while (hijos != NULL)
    {
        result.push_back(ArbolN<T>(hijos));
        hijos= hijos->getHermanoDer();
    }

    return result;
}


template <typename T>
NodeArbolN<T>* ArbolN<T>::find(const T& info, NodeArbolN<T>* nodo, bool& band)
{
    if (nodo == NULL || band)
    {
        return NULL;
    }
    if (nodo->getInfo() == info) {
        band = true;
        return nodo;
    }
    NodeArbolN<T>* encontrado = this->find(info, nodo->getHijoIzq(), band);
    if (band) return encontrado;
    encontrado = this->find(info, nodo->getHermanoDer(), band);
    if (band) return encontrado;
    return NULL;
}

template <typename T>
NodeArbolN<T> * ArbolN<T>::find(const T& info)
{
    bool band = false;
    NodeArbolN<T> * encontrado = this->find(info, this->raiz, band);

    if(encontrado) return encontrado;
    else return NULL;
}

template <typename T>
void ArbolN<T>::getHojasRec(NodeArbolN<T> *nodo, std::vector<T> &result)
{
    if (nodo != NULL)
    {
        NodeArbolN<T> * hijos = nodo->getHijoIzq();

        while (hijos != NULL)
        {
            this->getHojasRec(hijos, result);

            if(hijos->getHijoIzq() == NULL)
                result.push_back(hijos->getInfo());

            hijos= hijos->getHermanoDer();
        }
        
    }
}

template <typename T>
NodeArbolN<T> * ArbolN<T>::copiarNodoRec(NodeArbolN<T> *nodo)
{
    if (nodo != NULL)
    {
        this->peso++;
        NodeArbolN<T> * nuevo = new NodeArbolN<T>(nodo->getInfo());

        nuevo->setHijoIzq(this->copiarNodoRec(nodo->getHijoIzq()));
        nuevo->setHermanoDer(this->copiarNodoRec(nodo->getHermanoDer()));

        return nuevo;
    }
    else
    {
        return NULL;

    }
}


template <typename T>
void ArbolN<T>::copiar(ArbolN<T> &otro)
{
    this->vaciar();
    this->peso = 0;
    this->raiz = this->copiarNodoRec(otro.getRaiz());   
}



template <typename S>
std::ostream& operator<<(std::ostream& os, const ArbolN<S> & raiz)
{
    int stackfunc = 1;

    os << " " << raiz.getRaiz()->getInfo() << "\n ";


    raiz.imprimir(os, raiz.getRaiz()->getHijoIzq(), stackfunc);

    return os;
}

template <typename T>
void ArbolN<T>::imprimir(std::ostream& os, NodeArbolN<T> * nodoN, int stackfunc) const
{
    if (nodoN != NULL)
    {
        for (int i = 0; i < stackfunc; i++) 
        {
            if (i== stackfunc-1)
            {
                os << "└";
            }
            else
            {
                os << "| ";
            }

        }

        os << "─" << nodoN->getInfo() << "\n ";
        
        imprimir(os, nodoN->getHijoIzq(), stackfunc + 1);
        imprimir(os, nodoN->getHermanoDer(), stackfunc);
    }
    
}

#endif // ARBOLN_CPP
