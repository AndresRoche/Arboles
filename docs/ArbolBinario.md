# Árbol Binario (ArbolBinario)

## Descripción

La clase `ArbolBinario<T>` implementa un árbol binario genérico que permite almacenar elementos de cualquier tipo `T`. Cada nodo puede tener como máximo dos hijos: izquierdo y derecho.

## Estructura del Nodo

Utiliza la clase `NodeBin<T>` que contiene:
- `T info`: Información almacenada en el nodo
- `NodeBin<T>* hijoIzq`: Puntero al hijo izquierdo
- `NodeBin<T>* hijoDer`: Puntero al hijo derecho

## Constructores

```cpp
ArbolBinario(NodeBin<T> *raiz = NULL)           // Constructor por defecto
ArbolBinario(const T &Info)                     // Constructor con valor raíz
ArbolBinario(const T &Info, const ArbolBinario<T> &hijoIzq, const ArbolBinario<T> &hijoDer)  // Constructor con subárboles
ArbolBinario(const ArbolBinario<T> &otro)       // Constructor de copia
```

## Métodos Principales

### Acceso y Modificación
- `NodeBin<T>* getRaiz() const`: Obtiene el nodo raíz
- `void setRaiz(NodeBin<T>* raiz)`: Establece el nodo raíz
- `T getRaizInfo() const`: Obtiene la información de la raíz
- `void setRaizInfo(const T &info)`: Establece la información de la raíz

### Propiedades del Árbol
- `int getPeso()`: Retorna el número de nodos en el árbol
- `int getAltura()`: Calcula y retorna la altura del árbol
- `bool esVacio() const`: Verifica si el árbol está vacío
- `std::vector<T> getHojas()`: Obtiene todas las hojas del árbol

### Recorridos
- `std::vector<T> preOrden()`: Recorrido en preorden (raíz-izquierda-derecha)
- `std::vector<T> inOrden()`: Recorrido en inorden (izquierda-raíz-derecha)
- `std::vector<T> postOrden()`: Recorrido en postorden (izquierda-derecha-raíz)
- `std::vector<T> porNiveles()`: Recorrido por niveles (BFS)
- `std::vector<std::vector<T>> porNivelesMatriz()`: Recorrido por niveles organizado en matriz

### Construcción desde Recorridos
- `void insertPreOrden(std::vector<T>& preOrden, std::vector<T>& inOrden)`: Construye el árbol desde recorridos preorden e inorden
- `void insertPostOrden(std::vector<T>& inOrden, std::vector<T>& postOrden)`: Construye el árbol desde recorridos inorden y postorden

### Operaciones de Gestión
- `void copiar(ArbolBinario &otro)`: Copia otro árbol
- `void vaciar()`: Elimina todos los nodos del árbol

## Ejemplo de Uso

```cpp
#include "tree/ArbolBinario.cpp"

// Crear árbol con valor raíz
ArbolBinario<char> arbol('A');

// Crear nodos manualmente
NodeBin<char>* nodoB = new NodeBin<char>('B');
NodeBin<char>* nodoC = new NodeBin<char>('C');

// Establecer hijos
arbol.getRaiz()->setHijoIzq(nodoB);
arbol.getRaiz()->setHijoDer(nodoC);

// Obtener recorridos
std::vector<char> preorden = arbol.preOrden();
std::vector<char> inorden = arbol.inOrden();
std::vector<char> postorden = arbol.postOrden();

// Propiedades
int altura = arbol.getAltura();
int peso = arbol.getPeso();
std::vector<char> hojas = arbol.getHojas();

// Imprimir árbol
std::cout << arbol << std::endl;
```

## Complejidad Temporal

- **Inserción/Acceso**: O(1) para operaciones directas en nodos específicos
- **Recorridos**: O(n) donde n es el número de nodos
- **Altura**: O(n) en el peor caso
- **Búsqueda de hojas**: O(n)
- **Construcción desde recorridos**: O(n²) en el peor caso

## Características Especiales

1. **Gestión automática de memoria**: El destructor libera automáticamente todos los nodos
2. **Copia profunda**: El constructor de copia y el método `copiar()` realizan copia profunda
3. **Reconstrucción**: Permite reconstruir el árbol desde combinaciones de recorridos
4. **Visualización**: Sobrecarga del operador `<<` para imprimir el árbol de forma visual
5. **Plantillas**: Funciona con cualquier tipo de dato que soporte comparación

## Limitaciones

- No mantiene ninguna propiedad de orden específica
- La inserción requiere especificar manualmente la posición del nodo
- No incluye operaciones de búsqueda optimizadas
