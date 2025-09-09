#ifndef NODEARBOLN_HPP
#define NODEARBOLN_HPP

#include <iostream>

template <typename T>
class NodeArbolN
{
    private:
        T info;
        NodeArbolN<T> * hijoIzq;
        NodeArbolN<T> * hermanoDer;
        

    public:

        NodeArbolN(T info, NodeArbolN<T> * hijoIzq = NULL, NodeArbolN<T> * hermanoDer = NULL): 
            info(info), 
            hijoIzq(hijoIzq), 
            hermanoDer(hermanoDer) 
        {};


        ~NodeArbolN() {};
        
        inline T& getInfo() {return this->info;}
        inline void setInfo(const T & info) {this->info = info;}

        inline NodeArbolN<T> * getHijoIzq() {return this->hijoIzq;}
        inline void setHijoIzq(NodeArbolN<T> * hijoIzq) {this->hijoIzq = hijoIzq;}

        inline NodeArbolN<T> * getHermanoDer() {return this->hermanoDer;}
        inline void setHermanoDer(NodeArbolN<T> * hermanoDer) {this->hermanoDer = hermanoDer;}

        template <typename S>
        friend std::ostream& operator<<(std::ostream& os, const NodeArbolN<S>& node);

};


template <typename T>
std::ostream& operator<<(std::ostream& os, const NodeArbolN<T>& node) {
    os << "| " << node.info << " |\n";

    os << "Hijo Izq: ";
    if(node.hijoIzq) {
        os << node.hijoIzq->info << "\n";
    } else {
        os << "NULL\n";
    }



    os << "Hermano Der: ";
    if(node.hermanoDer) {
        os << node.hermanoDer->info << "\n";
    } else {
        os << "NULL\n";
    }

    return os;
}

#endif // NODEARBOLN_HPP
