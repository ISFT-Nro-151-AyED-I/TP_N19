##### **Refinamiento Arquitectónico - Implementación de Namespaces y Separación de Responsabilidades**



###### **Segunda Fase de Refactorización: De Estructura Modular a Arquitectura Basada en Namespaces**



**Fecha:** 5 de octubre de 2025.

**Autor:** David H. Bravo

       Estudiante de la cátedra de Algoritmos y Estructuras de Datos I

       perteneciente a la carrera de la Tecnicatura de Análisis de Sistemas

       del ISFT N°151.





**RESUMEN**



Este documento describe la segunda fase de refactorización del sistema de gestión de alumnos,

donde se implementó una arquitectura basada en namespaces y una separación clara de responsabilidades,

transformando la estructura modular inicial en una arquitectura más robusta y mantenible.





**1. EVOLUCIÓN ARQUITECTÓNICA**



**Fase Inicial:** Estructura Modular Básica.



* gestionAlumnos.h + gestionAlumnos.cpp (monolítico dividido).
* Separación básica declaración/implementación.



**Fase Actual:** Arquitectura Basada en Namespaces.



* 4 módulos especializados con namespaces propios.
* Separación clara de responsabilidades.
* Mejor encapsulación y organización.





**2. ESTRATEGIA DE DIVISIÓN POR RESPONSABILIDADES**



**2.1. ANÁLISIS DE RESPONSABILIDADES IDENTIFICADAS**



Se identificaron 4 dominios principales:



**1. REGISTRO (registro.h/cpp):**

*  **Responsabilidad:** Representación de datos individuales.
*  **Contenido:** Estructura tAlumno y operaciones básicas.
*  **Namespace:** Registro.

 

**2. LISTA (lista.h/cpp):**

* **Responsabilidad:** Gestión de colecciones de alumnos.
* **Contenido:** Estructura tListaAlumnos y operaciones de lista.
* **Namespace:** Lista.



**3. ARCHIVOS (archivos.h/cpp):**

* **Responsabilidad:** Persistencia de datos.
* **Contenido:** Operaciones de carga/guardado en archivos.
* **Namespace:** Archivos.



**4. GESTIÓN (gestionAlumnos.h/cpp):**

* **Responsabilidad:** Lógica de negocio y flujo de aplicación.
* **Contenido:** Menú principal y operaciones del sistema.
* **Namespace:** GestionAlumnos.





**3. IMPLEMENTACIÓN DE NAMESPACES**



**3.1. REGISTRO NAMESPACE**



* **Propósito:** Definir la entidad fundamental del sistema.
* **Contenido:**

  	\* struct tAlumno (datos del alumno).

  	\* Operadores de comparación (> , <).

  	\* Función nuevoAlumno() (creación interactiva).



**3.2. LISTA NAMESPACE**



* **Propósito:** Gestionar colecciones de registros
* **Contenido:**

  	\* struct tListaAlumnos (array + contador)

  	\* Operaciones CRUD: insertar, eliminar, buscar

  	\* Operaciones de visualización: mostrar, listarTodos

  	\* Ordenamiento con múltiples criterios





**3.3. ARCHIVOS NAMESPACE**



* **Propósito:** Abstraer las operaciones de E/S
* **Contenido:**

  	\* Constante ARCHIVO\_ALUMNOS

  	\* Funciones cargar() y guardar()





**3.4. GESTIONALUMNOS NAMESPACE**



* **Propósito:** Orquestar la aplicación completa
* **Contenido:**

  	\* Menú principal y flujo de control.

  	\* Integración de todos los módulos.

  	\* Lógica específica del negocio.





**4. CAMBIOS TÉCNICOS DETALLADOS**



**4.1. SEPARACIÓN DE DEPENDENCIAS**



* Cada módulo incluye solo los headers necesarios.
* Eliminación de includes redundantes.
* Dependencias claramente definidas.



**4.2. ACTUALIZACIÓN DE REFERENCIAS CRUZADAS**



* Uso de calificadores de espacio de nombres: Lista::, Archivos::, etc.
* Inclusión explícita de dependencias en headers.
* Resolución de ámbito mediante namespaces.



**4.3. REORGANIZACIÓN DE FUNCIONALIDADES**



Del módulo original se extrajeron:



**A registro.cpp:**

* Operadores sobrecargados > y <.
* Función de creación de alumno.

 

**A lista.cpp:**

* Todas las operaciones de gestión de arrays.
* Algoritmos de búsqueda y ordenamiento.
* Generación de códigos.

 

**A archivos.cpp:**

* Operaciones de lectura/escritura de archivos.





**5. ESTRUCTURA FINAL DE ARCHIVOS**



**GestionAlumnos**/

├── **include**/                   	# Interfaces públicas

│   ├── *registro.h*             	# Entidad Alumno

│   ├── *lista.h*               	# Colección Alumnos

│   ├── *archivos.h*            	# Persistencia

│   └── *gestionAlumnos.h*      	# Lógica de negocio

├── **src**/                      	# Implementaciones

│   ├── *registro.cpp*          	# 56 líneas

│   ├── *lista.cpp*            	# 150 líneas

│   ├── *archivos.cpp*         	# 50 líneas

│   └── *gestionAlumnos.cpp*   	# 180 líneas

├── **app**/                      	# Punto de entrada

│   └── *main.cpp*             	# 15 líneas

├── **files**/                    	# Datos

│   └── *Alumnos.txt*

└── **bin**/                      	# Output

    └── *gestionAlumnos.exe*





**6. BENEFICIOS OBTENIDOS**



**6.1. ENCAPSULACIÓN MEJORADA**

* Cada namespace oculta sus implementaciones internas.
* Interfaces claramente definidas.
* Reducción de acoplamiento entre módulos.



**6.2. MANTENIBILIDAD**

* Localización fácil de funcionalidades específicas.
* Modificaciones aisladas en módulos específicos.
* Mejor legibilidad del código.



**6.3. REUSABILIDAD**

* Módulo Registro reusable en otros contextos.
* Módulo Lista independiente del almacenamiento.
* Módulo Archivos reusable para diferentes entidades.



**6.4. ESCALABILIDAD**

* Fácil adición de nuevos módulos.
* Extensión de funcionalidades por namespace.
* Preparado para trabajo en equipo.





**7. FLUJO DE COMPILACIÓN ACTUALIZADO**



Compilación por módulos:



"g++ -c src/registro.cpp -I include -o obj/registro.o

 g++ -c src/lista.cpp -I include -o obj/lista.o

 g++ -c src/archivos.cpp -I include -o obj/archivos.o

 g++ -c src/gestionAlumnos.cpp -I include -o obj/gestionAlumnos.o

 g++ -c app/main.cpp -I include -o obj/main.o

 g++ obj/\*.o -o bin/gestionAlumnos.exe"





**8. PATRONES DE DISEÑO APLICADOS**



**8.1. SEPARACIÓN DE PREOCUPACIONES** (SoC):



* Cada módulo tiene una responsabilidad única.
* Lógica separada por dominios de problema.





**8.2. PRINCIPIO DE RESPONSABILIDAD ÚNICA** (SRP):



* **Registro:** solo datos del alumno
* **Lista:** solo gestión de colecciones
* **Archivos:** solo persistencia
* **Gestión:** solo orquestación



**8.3. BAJO ACOPLAMIENTO Y ALTA COHESIÓN**



* Módulos débilmente acoplados
* Alta cohesión interna en cada módulo





**9. MÉTRICAS DE MEJORA**



**9.1. REDUCCIÓN DE COMPLEJIDAD**



* Archivos más pequeños y manejables.
* Lógica distribuida y especializada.
* **Promedio:** 100 líneas por archivo .cpp.





**9.2. MEJORA EN LEGIBILIDAD**



* Código auto-documentado mediante namespaces.
* Estructura clara y predecible.
* Facilidad para nuevos desarrolladores.





**10. CONCLUSIONES**



La implementación de namespaces y la separación por responsabilidades representa

una evolución significativa en la calidad arquitectónica del sistema.



La estructura resultante:



* Sigue principios sólidos de diseño de software.
* Facilita el testing unitario por módulos.
* Permite el desarrollo paralelo por equipos.
* Establece bases para futuras extensiones.





Esta arquitectura prepara el sistema para evolucionar hacia patrones más avanzados

como Patrón de Repositorio, Capa de Servicio, o incluso una migración a programación

orientada a objetos con clases.





**RECOMENDACIONES FUTURAS:**



* Implementar pruebas unitarias por módulo.
* Considerar el uso de templates para la lista.
* Añadir manejo de excepciones consistente.
* Documentar los namespaces.
