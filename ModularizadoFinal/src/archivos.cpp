#include <fstream>
#include <string>
#include "../include/archivos.h"
#include "../include/lista.h"
#include "../include/registro.h"

using namespace std;

namespace Archivos 
    {
        void cargar(Lista::tListaAlumnos &lista) 
            {
                ifstream archivo(ARCHIVO_ALUMNOS);
                
                if (archivo.is_open()) 
                    {
                        lista.contador = 0;
                        
                        while (lista.contador < Lista::MAX_ALUMNOS && 
                            getline(archivo, lista.alumnos[lista.contador].codigo)) 
                            {
                                getline(archivo, lista.alumnos[lista.contador].nombre);
                                getline(archivo, lista.alumnos[lista.contador].carrera);
                                getline(archivo, lista.alumnos[lista.contador].anio);
                                lista.contador++;
                            }
                            
                        archivo.close();
                    }
            }

        void guardar(const Lista::tListaAlumnos &lista) 
            {
                ofstream archivo(ARCHIVO_ALUMNOS);
                
                if (archivo.is_open()) 
                    {
                        for (int i = 0; i < lista.contador; i++) 
                            {
                                archivo << lista.alumnos[i].codigo << endl;
                                archivo << lista.alumnos[i].nombre << endl;
                                archivo << lista.alumnos[i].carrera << endl;
                                archivo << lista.alumnos[i].anio << endl;
                            }
                        archivo.close();
                    }
            }
    }