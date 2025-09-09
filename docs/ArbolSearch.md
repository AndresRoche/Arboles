# Árbol de Búsqueda Binaria (ArbolSearch)

## Descripción

La clase `ArbolSearch<T>` implementa un **Árbol de Búsqueda Binaria (BST)** que hereda de `ArbolBinario<T>`. Mantiene la propiedad fundamental de que para cada nodo, todos los elementos del subárbol izquierdo son menores y todos los del subárbol derecho son mayores o iguales.

## Propiedad BST

Para cada nodo con valor `x`:
- Todos los valores en el subárbol izquierdo son `< x`
- Todos los valores en el subárbol derecho son `≥ x`

```
Ejemplo de BST:
       8
      / \
     3   10
    / \    \
   1   6    14
      / \   /
     4   7 13
```

## Herencia

`ArbolSearch<T>` hereda de `ArbolBinario<T>`, por lo que tiene acceso a:
- Todos los métodos de recorrido (preOrden, inOrden, postOrden, porNiveles)
- Métodos de propiedades (getAltura, getPeso, getHojas)
- Constructores y operaciones básicas

## Constructores

```cpp
ArbolSearch()                                               // Constructor por defecto
ArbolSearch(NodeBin<T>* raiz)                              // Constructor con nodo raíz
ArbolSearch(const T &Info)                                 // Constructor con valor raíz
ArbolSearch(const ArbolBinario<T>& hijoIzq, const ArbolBinario<T>& hijoDer)  // Constructor con subárboles
```

## Métodos Específicos de BST

### Inserción
```cpp
void insert(T value)
```
- Inserta un elemento manteniendo la propiedad BST
- **Complejidad**: O(h) donde h es la altura del árbol
- **Peor caso**: O(n) en árbol degenerado
- **Mejor caso**: O(log n) en árbol balanceado

### Búsqueda
```cpp
bool contains(T value)
```
- Busca un elemento en el árbol
- **Complejidad**: O(h) donde h es la altura del árbol
- Aprovecha la propiedad BST para búsqueda eficiente

### Eliminación
```cpp
void remove(T value)
```
- Elimina un elemento manteniendo la propiedad BST
- **Complejidad**: O(h) donde h es la altura del árbol
- Maneja tres casos:
  1. Nodo hoja (sin hijos)
  2. Nodo con un hijo
  3. Nodo con dos hijos (usa sucesor inorden)

## Métodos Privados de Apoyo

```cpp
NodeBin<T>* removeRec(NodeBin<T>* current, T value)  // Eliminación recursiva
NodeBin<T>* findMin(NodeBin<T>* node)                // Encuentra el mínimo en un subárbol
```

## Ejemplo de Uso

```cpp
#include "tree/ArbolSearch.cpp"

// Crear BST vacío
ArbolSearch<int> bst;

// Insertar elementos
bst.insert(8);
bst.insert(3);
bst.insert(10);
bst.insert(1);
bst.insert(6);
bst.insert(14);
bst.insert(4);
bst.insert(7);
bst.insert(13);

// Buscar elementos
bool existe = bst.contains(6);    // true
bool noExiste = bst.contains(5);  // false

// El recorrido inorden da los elementos ordenados
std::vector<int> ordenados = bst.inOrden();
// Resultado: [1, 3, 4, 6, 7, 8, 10, 13, 14]

// Eliminar elementos
bst.remove(3);  // Elimina nodo con dos hijos
bst.remove(1);  // Elimina nodo hoja

// Propiedades heredadas
int altura = bst.getAltura();
int peso = bst.getPeso();
std::vector<int> hojas = bst.getHojas();

// Imprimir árbol
std::cout << bst << std::endl;
```

## Algoritmo de Eliminación

La eliminación maneja tres casos:

### Caso 1: Nodo Hoja
```cpp
// Simplemente eliminar el nodo
delete nodo;
return NULL;
```

### Caso 2: Nodo con Un Hijo
```cpp
// Reemplazar el nodo con su único hijo
NodeBin<T>* temp = nodo->getHijoIzq() ? nodo->getHijoIzq() : nodo->getHijoDer();
delete nodo;
return temp;
```

### Caso 3: Nodo con Dos Hijos
```cpp
// 1. Encontrar el sucesor inorden (mínimo del subárbol derecho)
// 2. Copiar el valor del sucesor al nodo actual
// 3. Eliminar el sucesor (que tendrá como máximo un hijo)
NodeBin<T>* sucesor = findMin(nodo->getHijoDer());
nodo->setInfo(sucesor->getInfo());
nodo->setHijoDer(removeRec(nodo->getHijoDer(), sucesor->getInfo()));
```

## Complejidad Temporal

| Operación | Mejor Caso | Caso Promedio | Peor Caso |
|-----------|------------|---------------|-----------|
| Inserción | O(log n)   | O(log n)      | O(n)      |
| Búsqueda  | O(log n)   | O(log n)      | O(n)      |
| Eliminación | O(log n) | O(log n)      | O(n)      |
| Recorrido inorden | O(n) | O(n)     | O(n)      |

## Ventajas del BST

1. **Búsqueda eficiente**: O(log n) en promedio
2. **Inserción ordenada**: Mantiene elementos ordenados automáticamente
3. **Recorrido inorden**: Produce secuencia ordenada
4. **Flexibilidad**: Permite inserción y eliminación dinámicas

## Limitaciones

1. **Degeneración**: Puede convertirse en lista enlazada (O(n) para todas las operaciones)
2. **No auto-balanceado**: No garantiza altura mínima
3. **Dependiente del orden de inserción**: El rendimiento depende del orden de los datos

## Casos de Uso Ideales

- Búsquedas frecuentes en conjuntos dinámicos
- Mantenimiento de datos ordenados con inserciones/eliminaciones
- Implementación de diccionarios y conjuntos
- Cuando se necesita recorrido ordenado eficiente

## Mejoras Posibles

Para casos de uso críticos, considerar:
- **AVL Tree**: Auto-balanceado con rotaciones
- **Red-Black Tree**: Balanceado con reglas de colores
- **Splay Tree**: Auto-ajustable para accesos frecuentes
