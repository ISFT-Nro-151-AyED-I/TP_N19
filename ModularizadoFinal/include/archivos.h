#ifndef ARCHIVOS_H
#define ARCHIVOS_H

#include "lista.h"
#include <string>
using namespace std;

namespace Archivos 
    {
        // Ruta del archivo donde se guardan los datos de alumnos.
        const string ARCHIVO_ALUMNOS = "../files/Alumnos.txt";
        
        // Operaciones de carga y guardado de datos.
        void cargar(Lista::tListaAlumnos &lista);
        void guardar(const Lista::tListaAlumnos &lista);
    }

#endif