#ifndef LISTA_H
#define LISTA_H

#include "registro.h"
#include <string>
using namespace std;

namespace Lista 
    {
        int const MAX_ALUMNOS = 100;
        
        // Estructura que representa una lista de alumnos.
        struct tListaAlumnos 
            {
                Registro::tAlumno alumnos[MAX_ALUMNOS];
                int contador;
            };

        // Operaciones básicas de la lista.
        void inicializar(tListaAlumnos &lista);
        void insertar(tListaAlumnos &lista, const Registro::tAlumno &alumno);
        void eliminar(tListaAlumnos &lista, int pos);
        int buscar(const tListaAlumnos &lista, const string &codigo);
        string generarCodigo(const tListaAlumnos &lista);
        
        // Operaciones de visualización.
        void mostrar(const tListaAlumnos &lista, int pos);
        void listarTodos(const tListaAlumnos &lista);
        
        // Operaciones de ordenamiento.
        void ordenar(tListaAlumnos &lista, int campo, int orden);
    }

#endif