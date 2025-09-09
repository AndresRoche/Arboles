# Árbol N-ario (ArbolN)

## Descripción

La clase `ArbolN<T>` implementa un árbol de grado variable (N-ario) utilizando la representación **hijo-izquierdo/hermano-derecho**. Esta estructura permite que cada nodo tenga un número arbitrario de hijos de manera eficiente en memoria.

## Estructura del Nodo

Utiliza la clase `NodeArbolN<T>` que contiene:
- `T info`: Información almacenada en el nodo
- `NodeArbolN<T>* hijoIzq`: Puntero al primer hijo (hijo más a la izquierda)
- `NodeArbolN<T>* hermanoDer`: Puntero al siguiente hermano

## Representación Hijo-Izquierdo/Hermano-Derecho

Esta representación convierte un árbol N-ario en una estructura binaria donde:
- **Hijo izquierdo**: Apunta al primer hijo del nodo
- **Hermano derecho**: Apunta al siguiente hermano en el mismo nivel

```
Árbol N-ario:        Representación interna:
     A                      A
   / | \                   /
  B  C  D                 B
 /   |   |\              / \
F   I   J K             F   C
|                      /   / \
G-H                   G   I   D
                       \     /
                        H   J
                           /
                          K
```

## Constructores

```cpp
ArbolN()                                                    // Constructor por defecto
ArbolN(NodeArbolN<T>* raiz)                                // Constructor con nodo raíz
ArbolN(const ArbolN<T>& otro)                              // Constructor de copia
ArbolN(const T &info, const std::vector<ArbolN<T>>& hijos) // Constructor con valor e hijos
```

## Métodos Principales

### Acceso y Modificación
- `NodeArbolN<T>* getRaiz() const`: Obtiene el nodo raíz
- `void setRaiz(NodeArbolN<T>* raiz)`: Establece el nodo raíz
- `int getRaizInfo() const`: Obtiene la información de la raíz
- `void setRaizInfo(const T &info)`: Establece la información de la raíz

### Propiedades del Árbol
- `int getPeso()`: Retorna el número de nodos en el árbol
- `int getAltura()`: Calcula y retorna la altura del árbol
- `bool esVacio()`: Verifica si el árbol está vacío
- `std::vector<T> getHojas()`: Obtiene todas las hojas del árbol

### Recorridos
- `std::vector<T> preOrden()`: Recorrido en preorden adaptado para árboles N-arios
- `std::vector<T> inOrden()`: Recorrido en inorden adaptado para árboles N-arios
- `std::vector<T> postOrden()`: Recorrido en postorden adaptado para árboles N-arios
- `std::vector<T> porNiveles()`: Recorrido por niveles (BFS)
- `std::vector<std::vector<T>> porNivelesMatriz()`: Recorrido por niveles organizado en matriz

### Operaciones de Subárboles
- `std::vector<ArbolN<T>> getHijos()`: Obtiene todos los hijos como árboles independientes
- `void insertarSubArbol(ArbolN<T>& subArbol)`: Inserta un subárbol como hijo
- `void eliminarSubArbol(const int pos)`: Elimina el subárbol en la posición especificada
- `ArbolN<T> getSubArbol(const int pos)`: Obtiene una copia del subárbol en la posición dada
- `ArbolN<T> operator[](const int& index)`: Acceso por índice a los subárboles

### Búsqueda
- `NodeArbolN<T>* find(const T& info)`: Busca un nodo con la información especificada

### Operaciones de Gestión
- `void copiar(ArbolN<T>& otro)`: Copia otro árbol
- `void vaciar()`: Elimina todos los nodos del árbol

## Ejemplo de Uso

```cpp
#include "tree/ArbolN.cpp"

// Crear árbol con valor raíz
ArbolN<char> arbol('A');

// Crear nodos manualmente
NodeArbolN<char>* nodoB = new NodeArbolN<char>('B');
NodeArbolN<char>* nodoC = new NodeArbolN<char>('C');
NodeArbolN<char>* nodoD = new NodeArbolN<char>('D');

// Establecer estructura hijo-izquierdo/hermano-derecho
arbol.getRaiz()->setHijoIzq(nodoB);
nodoB->setHermanoDer(nodoC);
nodoC->setHermanoDer(nodoD);

// Crear subárboles y insertarlos
ArbolN<char> subArbol1('X');
ArbolN<char> subArbol2('Y');
arbol.insertarSubArbol(subArbol1);
arbol.insertarSubArbol(subArbol2);

// Obtener recorridos
std::vector<char> preorden = arbol.preOrden();
std::vector<char> postorden = arbol.postOrden();

// Trabajar con subárboles
std::vector<ArbolN<char>> hijos = arbol.getHijos();
ArbolN<char> primerHijo = arbol[0];

// Propiedades
int altura = arbol.getAltura();
int peso = arbol.getPeso();

// Imprimir árbol
std::cout << arbol << std::endl;
```

## Complejidad Temporal

- **Inserción de subárbol**: O(n) donde n es el número de nodos del subárbol
- **Eliminación de subárbol**: O(n + k) donde k es la posición del subárbol
- **Acceso por índice**: O(k) donde k es el índice
- **Recorridos**: O(n) donde n es el número de nodos
- **Búsqueda**: O(n) en el peor caso
- **Obtener hijos**: O(h) donde h es el número de hijos

## Características Especiales

1. **Flexibilidad**: Permite árboles de cualquier grado sin restricciones
2. **Eficiencia de memoria**: La representación hijo-izquierdo/hermano-derecho es muy eficiente
3. **Operaciones de subárboles**: Facilita la manipulación de subárboles completos
4. **Acceso indexado**: Permite acceder a los hijos por índice como un array
5. **Copia profunda**: Todas las operaciones de copia son profundas
6. **Gestión automática**: El destructor libera automáticamente toda la memoria

## Recorridos Adaptados

Los recorridos están adaptados para árboles N-arios:

- **Preorden**: Visita la raíz, luego todos los subárboles de izquierda a derecha
- **Inorden**: Visita el primer subárbol, la raíz, luego los subárboles restantes
- **Postorden**: Visita todos los subárboles, luego la raíz

## Limitaciones

- El acceso por índice tiene complejidad lineal O(k)
- La inserción siempre añade al final de la lista de hijos
- No mantiene ningún orden específico entre hermanos automáticamente
