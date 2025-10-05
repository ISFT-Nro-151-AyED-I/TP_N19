#include <iostream>
#include <string>
#include "../include/registro.h"

using namespace std;

namespace Registro 
    {
        bool operator>(tAlumno opIzq, tAlumno opDer) 
            {
                return opIzq.codigo > opDer.codigo;
            }

        bool operator<(tAlumno opIzq, tAlumno opDer) 
            {
                return opIzq.codigo < opDer.codigo;
            }

        tAlumno nuevoAlumno() 
            {
                tAlumno alumno;

                cout << "Nombre completo: ";
                getline(cin, alumno.nombre);

                cout << "Carrera: ";
                getline(cin, alumno.carrera);

                cout << "Año de cursada: ";
                getline(cin, alumno.anio);
                
                return alumno;
            }
    }