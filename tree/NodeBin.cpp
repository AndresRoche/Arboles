#ifndef NODEBIN_CPP
#define NODEBIN_CPP

#include <iostream>

template <typename T>
class NodeBin
{
    private:
        T info;
        NodeBin<T> * hijoIzq;
        NodeBin<T> * hijoDer;
        

    public:

        NodeBin(T info, NodeBin<T> * hijoIzq = NULL, NodeBin<T> * hijoDer = NULL): 
            info(info), 
            hijoIzq(hijoIzq), 
            hijoDer(hijoDer) 
        {};


        ~NodeBin() {};
        
        inline T& getInfo() {return this->info;}
        inline void setInfo(const T & info) {this->info = info;}

        inline NodeBin<T> * getHijoIzq() {return this->hijoIzq;}
        inline void setHijoIzq(NodeBin<T> * hijoIzq) {this->hijoIzq = hijoIzq;}

        inline NodeBin<T> * getHijoDer() {return this->hijoDer;}
        inline void setHijoDer(NodeBin<T> * hijoDer) {this->hijoDer = hijoDer;}

        template <typename S>
        friend std::ostream& operator<<(std::ostream& os, const NodeBin<S>& node);

};


template <typename T>
std::ostream& operator<<(std::ostream& os, const NodeBin<T>& node) {
    os << "| " << node.info << " |\n";

    os << "Hijo Izq: ";
    if(node.hijoIzq) {
        os << node.hijoIzq->info << "\n";
    } else {
        os << "NULL\n";
    }



    os << "Hijo Der: ";
    if(node.hijoDer) {
        os << node.hijoDer->info << "\n";
    } else {
        os << "NULL\n";
    }

    return os;
}

#endif // NODEBIN_CPP
