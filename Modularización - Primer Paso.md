##### **Refactorización de Código Monolítico a Estructura Modular**



###### **Transformación de Sistema Monolítico a Arquitectura Modular para Gestión de Alumnos**



**Fecha:** 5 de octubre de 2025.

**Autor:** David H. Bravo

&nbsp;      Estudiante de la cátedra de Algoritmos y Estructuras de Datos I

&nbsp;      perteneciente a la carrera de la Tecnicatura de Análisis de Sistemas

&nbsp;      del ISFT N°151.





**RESUMEN:**



Este documento describe el proceso de transformación de un archivo monolítico GestionAlumnos.cpp

a una estructura modular organizada en directorios, mejorando la mantenibilidad, escalabilidad

y organización del código.



**1. SITUACIÓN INICIAL**



* Archivo único: GestionAlumnos.cpp (400+ líneas aproximadamente).
* Código monolítico con todas las funciones en un solo archivo.
* Mezcla de declaraciones e implementaciones.
* Dificultad para el mantenimiento y colaboración





**2. OBJETIVOS DE LA REFACTORIZACIÓN**



* Separar declaraciones de implementaciones.
* Organizar el código en módulos lógicos.
* Facilitar el mantenimiento y escalabilidad.
* Mejorar la legibilidad del código.
* Establecer una estructura estándar de proyecto.





**3. ESTRATEGIA DE DIVISIÓN IMPLEMENTADA**



**3.1. CREACIÓN DE ARCHIVO DE CABECERA (gestionAlumnos.h)**



* Se extrajeron todas las declaraciones de tipos y funciones.
* Se implementaron guardas de inclusión (#ifndef, #define, #endif).
* Se mantuvieron las constantes globales.
* Se incluyeron todos los headers necesarios.



**Contenido extraído al header:**



* Constantes: MAX\_ALUMNOS, CODIGO\_INICIAL, ARCHIVO\_ALUMNOS.
* Estructuras: tAlumno, tListaAlumnos.
* Prototipos de todas las funciones.
* Declaraciones de operadores sobrecargados.



**3.2. SEPARACIÓN DE IMPLEMENTACIONES (gestionAlumnos.cpp)**



* Se movieron todas las implementaciones de funciones.
* Se incluyó el header correspondiente.
* Se mantuvo la lógica original intacta.
* Se organizó el código en el mismo orden que las declaraciones.



**3.3. CREACIÓN DEL PUNTO DE ENTRADA (main.cpp)**



* Se extrajo la función main() del archivo original.
* Se simplificó conteniendo solo la configuración inicial y llamada al menú.
* Se incluyó el header necesario.



**4. ESTRUCTURA DE DIRECTORIOS RESULTANTE**



**GestionAlumnos**/

├── **app**/                    	# Aplicación principal

│   └── *main.cpp*           	# Punto de entrada

├── **src**/                   	# Código fuente

│   └── *gestionAlumnos.cpp* 	# Implementaciones

├── **include**/               	# Interfaces

│   └── *gestionAlumnos.h*   	# Declaraciones

├── **files**/                 	# Datos persistentes

│   └── *Alumnos.txt*        	# Base de datos de alumnos

└── **bin**/                   	# Ejecutables

    └── *gestionAlumnos.exe* 	# Programa compilado





**5. CAMBIOS TÉCNICOS REALIZADOS**



**5.1. ACTUALIZACIÓN DE RUTAS**



* En gestionAlumnos.h: ARCHIVO\_ALUMNOS = "../files/Alumnos.txt".
* En main.cpp: #include "../include/gestionAlumnos.h".
* En gestionAlumnos.cpp: #include "../include/gestionAlumnos.h".



**5.2. MANTENIMIENTO DE FUNCIONALIDAD**



* Todas las funciones conservan su comportamiento original.
* La lógica de negocio permanece intacta.
* Las operaciones de archivo se adaptaron a la nueva estructura.





**6. BENEFICIOS OBTENIDOS**



**6.1. MEJORA EN MANTENIBILIDAD**



* Separación clara entre interfaz e implementación.
* Facilidad para localizar y modificar funciones específicas.



**6.2. ESCALABILIDAD MEJORADA**



* Facilita la adición de nuevos módulos.
* Permite compilación separada.
* Prepara el código para futuras extensiones.



**6.3. ORGANIZACIÓN PROFESIONAL**



* Estructura estándar de proyecto C++.
* Separación lógica de responsabilidades.
* Mejor gestión de versiones.





**7. CONSIDERACIONES DE COMPILACIÓN**



Para compilar el proyecto refactorizado:



"g++ -I../include app/main.cpp src/gestionAlumnos.cpp -o bin/gestionAlumnos.exe"





**8. CONCLUSIÓN**



La refactorización de código monolítico a estructura modular representa una mejora significativa

en la calidad del software. El sistema de gestión de alumnos ahora sigue mejores prácticas de

desarrollo, facilitando su mantenimiento, extensión y colaboración en equipo.



La transformación mantuvo toda la funcionalidad original mientras establecía una base sólida

para futuras mejoras y características adicionales.



**RECOMENDACIONES FUTURAS:**



* Implementar un sistema de build automatizado
* Considerar el uso de namespaces
* Añadir manejo de errores más robusto
* Implementar pruebas unitarias
