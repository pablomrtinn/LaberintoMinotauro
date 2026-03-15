# LaberintoMinotauro


# El laberinto del minotauro - Proyecto Académico (FOPR)

Este repositorio contiene mi primer proyecto de desarrollo de software realizado en la **EPSEVG (UPC)** dentro de la asignatura **Fonaments de Programació (FOPR)**. Se trata de un motor de juego basado en terminal desarrollado íntegramente en **C++**.

## Resumen del Proyecto

El proyecto consiste en un juego de estrategia y supervivencia en el que el jugador debe navegar por un laberinto generado mediante matrices. El objetivo es alcanzar la salida (`S`) evitando ser capturado por el Minotauro (`M`), que acecha en la oscuridad.

Este trabajo fue desarrollado en **pareja**, aplicando metodologías de programación estructurada y diseño por contrato.

## Competencias Técnicas Adquiridas

### 1. Programación Estructurada y Rigor Académico

Siguiendo los estándares de la EPSEVG, el código implementa:

* **Diseño por Contrato:** Uso estricto de **Precondiciones** y **Postcondiciones** en cada función para asegurar la integridad de los datos.
* **Invariantes de Ciclo:** Documentación de la lógica interna de los bucles (`Inv: ...`) para garantizar la corrección algorítmica.
* **Modularización:** División del problema complejo en funciones lógicas (movimiento, visibilidad, IA enemiga).

### 2. Gestión de Estructuras de Datos

* **Manipulación de Matrices Dinámicas:** Uso de `std::vector<std::vector<char>>` para representar el mapa.
* **Sincronización de Estados:** Gestión simultánea de tres niveles de información:
1. **Matriz Lógica:** Contiene la posición real de todos los elementos.
2. **Matriz de Terreno:** Referencia de paredes (`*`) y caminos.
3. **Matriz de Visibilidad (Fog of War):** Implementa la lógica de exploración, revelando solo el entorno cercano al jugador mediante la función `destapar`.



### 3. Lógica de IA Adversaria

* Implementación de un algoritmo de seguimiento para el Minotauro basado en el cálculo de distancias relativas en los ejes $X$ e $Y$.
* **IA por eventos:** El enemigo permanece estático hasta que el jugador lo descubre por primera vez, momento en el cual empieza la persecución activa.

## Trabajo Colaborativo

Al ser un proyecto de pareja, se aplicaron unas reglas para el correcto funcionamiento del código:

* **División de tareas:** Separación de la lógica de interfaz (renderizado de matriz) de la lógica de control (movimientos y colisiones).
* **Revisión de código y testing:** Resolución conjunta de conflictos en la gestión de índices y estados de memoria.

## Instalación y Ejecución

Para probar el juego en tu máquina local, asegúrate de tener instalado un compilador de C++ (como `g++`):

1. **Clona el repositorio:**
```bash
git clone https://github.com/tu-usuario/LaberintoMinotauro.git
cd LaberintoMinotauro

```


2. **Compila el código:**
```bash
g++ -o minotaure MINOTAUREFINAL.cc

```


3. **Ejecuta el juego:**
```bash
./minotaure

```



---

### Reflexión Personal

Aunque este fue un proyecto inicial de mi formación universitaria, supuso la base de mi metodología de trabajo actual. Me enseñó a no solo programar los requisitos del enunciado, sino a diseñar software **robusto, documentado y fácil de mantener**.
