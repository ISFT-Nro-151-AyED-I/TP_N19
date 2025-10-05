#ifndef GESTIONALUMNOS_H
#define GESTIONALUMNOS_H

#include "registro.h"
#include "lista.h"
#include "archivos.h"
#include <iostream>
#include <string>
using namespace std;

namespace GestionAlumnos 
    {
        // Menú principal del sistema.
        void menu();
        
        // Operaciones específicas del sistema de gestión.
        void crearAlumno(Lista::tListaAlumnos &lista);
        void mostrarAlumnoPorCodigo(const Lista::tListaAlumnos &lista);
        void actualizarAlumno(Lista::tListaAlumnos &lista);
        void eliminarAlumno(Lista::tListaAlumnos &lista);
        void ordenarAlumnos(Lista::tListaAlumnos &lista);
    }

#endif