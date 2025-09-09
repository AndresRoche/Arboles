# Árboles en C++

Este proyecto implementa tres tipos diferentes de estructuras de datos de árboles en C++:

1. **Árbol Binario** (`ArbolBinario`) - Árbol binario general con operaciones básicas
2. **Árbol N-ario** (`ArbolN`) - Árbol de grado variable usando representación hijo-izquierdo/hermano-derecho
3. **Árbol de Búsqueda Binaria** (`ArbolSearch`) - Árbol binario de búsqueda con operaciones optimizadas

## Estructura del Proyecto

```
arboles/
├── tree/
│   ├── ArbolBinario.cpp     # Implementación del árbol binario
│   ├── ArbolN.cpp           # Implementación del árbol N-ario
│   ├── ArbolSearch.cpp      # Implementación del árbol de búsqueda binaria
│   ├── NodeArbolN.cpp       # Nodo para árbol N-ario
│   └── NodeBin.cpp          # Nodo para árbol binario
├── main.cpp                 # Programa principal de demostración
├── entrada.txt              # Archivo de entrada para pruebas
├── Makefile                 # Archivo de compilación
├── docs/                    # Documentación detallada
└── README.md               # Este archivo
```

## Compilación y Ejecución

### Requisitos
- Compilador g++ compatible con C++98
- Make (opcional)

### Compilar y ejecutar
```bash
make
```

O manualmente:
```bash
g++ main.cpp -o arboles -Wall -Wextra -Werror -std=c++98 -O3
./arboles < entrada.txt
```

## Características Principales

### Árbol Binario
- Recorridos: preorden, inorden, postorden, por niveles
- Operaciones: inserción por recorridos, cálculo de altura, obtención de hojas
- Constructores múltiples y copia profunda

### Árbol N-ario
- Representación hijo-izquierdo/hermano-derecho
- Operaciones de inserción y eliminación de subárboles
- Acceso por índice con sobrecarga del operador `[]`
- Recorridos adaptados para árboles de grado variable

### Árbol de Búsqueda Binaria
- Hereda de `ArbolBinario`
- Operaciones optimizadas: inserción, búsqueda, eliminación
- Mantiene la propiedad de orden BST

## Documentación

Para documentación detallada de cada tipo de árbol, consulte la carpeta `docs/`:
- [Árbol Binario](docs/ArbolBinario.md)
- [Árbol N-ario](docs/ArbolN.md)
- [Árbol de Búsqueda Binaria](docs/ArbolSearch.md)

## Ejemplo de Uso

El archivo `main.cpp` contiene ejemplos de uso de todas las estructuras implementadas, incluyendo:
- Creación manual de árboles
- Operaciones de recorrido
- Cálculo de propiedades (altura, peso, hojas)
- Manipulación de subárboles

## Autor

Proyecto desarrollado como implementación educativa de estructuras de datos de árboles en C++.
