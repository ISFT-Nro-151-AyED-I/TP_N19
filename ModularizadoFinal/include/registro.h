#ifndef REGISTRO_H
#define REGISTRO_H

#include <string>
using namespace std;

namespace Registro 
    {
        // Estructura que representa un alumno individual.
        struct tAlumno 
            {
                string codigo;
                string nombre;
                string carrera;
                string anio;
            };

        // Operadores para comparación de alumnos por código.
        bool operator>(tAlumno opIzq, tAlumno opDer);
        bool operator<(tAlumno opIzq, tAlumno opDer);
        
        // Función para crear un nuevo alumno solicitando datos al usuario.
        tAlumno nuevoAlumno();
    }

#endif