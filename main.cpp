#include <iostream>
#include <vector>
#include "tree/ArbolN.cpp"

using namespace std;

template <typename T>
std::ostream& operator<<(std::ostream& os, const vector<T> & vec)
{
    typename vector<T>::const_iterator it;

    os << "[";
    for(it = vec.begin(); it != vec.end(); ++it){
        if(it == vec.end() - 1){
            os << *it;
            break;
        }
        os << *it << ", ";
    }
    os << "]" <<endl;
    return os;
}


int  main(){

    ArbolN<char> arbol;

    NodeArbolN<char> * node1 = new NodeArbolN<char>('A');
    NodeArbolN<char> * node2 = new NodeArbolN<char>('B');
    NodeArbolN<char> * node3 = new NodeArbolN<char>('C');
    NodeArbolN<char> * node4 = new NodeArbolN<char>('D');

    node1->setHijoIzq(node2);
    node2->setHermanoDer(node3);
    node3->setHermanoDer(node4);

    NodeArbolN<char> * node5 = new NodeArbolN<char>('F');
    node2->setHijoIzq(node5);

    NodeArbolN<char> * node6 = new NodeArbolN<char>('I');
    node3->setHijoIzq(node6);

    NodeArbolN<char> * node7 = new NodeArbolN<char>('J');
    node4->setHijoIzq(node7);

    NodeArbolN<char> * node8 = new NodeArbolN<char>('K');
    node7->setHermanoDer(node8);

    NodeArbolN<char> * node9 = new NodeArbolN<char>('G');
    node5->setHermanoDer(node9);

    NodeArbolN<char> * node10 = new NodeArbolN<char>('H');
    node9->setHermanoDer(node10);


    arbol.setRaiz(node1);

    std::vector<char> preOrden = arbol.preOrden();
    std::vector<char> inOrden = arbol.inOrden();
    std::vector<char> postOrden = arbol.postOrden();
    std::vector<char> hojas = arbol.getHojas();

    cout << preOrden << endl;
    cout << inOrden << endl;
    cout << postOrden << endl;
    cout << hojas << endl;

    cout << "El peso del arbol es: ";
    cout << arbol.getPeso() << endl;
    cout << "La altura del arbol es: ";
    cout << arbol.getAltura() << endl;


    std::vector<std::vector<char> > porNiveles = arbol.porNivelesMatriz();

    cout << porNiveles;

    std::vector<char> porNivelesdd = arbol.porNiveles();

    cout << porNivelesdd;


    cout << arbol;


    ArbolN<char> arbol2(arbol);

    ArbolN<char> arbol3('M');
    ArbolN<char> arbol4('P');
    ArbolN<char> arbol5('Q');

    arbol3.insertarSubArbol(arbol2);
    arbol3.insertarSubArbol(arbol4);
    arbol3.insertarSubArbol(arbol5);

    cout << arbol3;


    std::vector<ArbolN<char> > hijos_primer_arbol = arbol.getHijos();

    cout << hijos_primer_arbol;


    ArbolN<char> arbol6('K', hijos_primer_arbol);

    cout << endl;
    cout << arbol6;

    arbol3.insertarSubArbol(arbol6);

    cout << endl;
    cout << arbol3;

    arbol3.eliminarSubArbol(0);

    cout << endl;
    cout << arbol3;


    ArbolN<char> arbol7 = arbol3.getSubArbol(2);

    cout << endl;
    cout << arbol7;
    
    ArbolN<char> arbol8 = arbol3[2][0];

    cout << endl;
    cout << arbol8;

    ArbolN<char> arbol9;

    return 0;
}