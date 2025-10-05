#include <iostream>
#include <iomanip>
#include <string>
#include "../include/lista.h"

using namespace std;

namespace Lista 
    {
        void inicializar(tListaAlumnos &lista) 
            {
                lista.contador = 0;
            }

        void insertar(tListaAlumnos &lista, const Registro::tAlumno &alumno) 
            {
                if (lista.contador < MAX_ALUMNOS) 
                    {
                        lista.alumnos[lista.contador] = alumno;
                        lista.contador++;
                    }
            }

        void eliminar(tListaAlumnos &lista, int pos) 
            {
                for (int i = pos; i < lista.contador - 1; i++) 
                    {
                        lista.alumnos[i] = lista.alumnos[i + 1];
                    }
                lista.contador--;
            }

        int buscar(const tListaAlumnos &lista, const string &codigo) 
            {
                for (int i = 0; i < lista.contador; i++) 
                    {
                        if (lista.alumnos[i].codigo == codigo) 
                            {
                                return i;
                            }
                    }
                return -1;
            }

        string generarCodigo(const tListaAlumnos &lista) 
            {
                const int CODIGO_INICIAL = 1;

                if (lista.contador == 0) 
                    {
                        return "A" + string(3 - to_string(CODIGO_INICIAL).length(), '0') + to_string(CODIGO_INICIAL);
                    }
                
                string ultimoCodigo = lista.alumnos[lista.contador-1].codigo.substr(1);
                int numCodigo = stoi(ultimoCodigo) + 1;
                
                return "A" + string(3 - to_string(numCodigo).length(), '0') + to_string(numCodigo);
            }

        void mostrar(const tListaAlumnos &lista, int pos) 
            {
                cout << "\nDATOS DEL ALUMNO\n";
                cout << "=================\n";
                cout << "Código: " << lista.alumnos[pos].codigo << endl;
                cout << "Nombre: " << lista.alumnos[pos].nombre << endl;
                cout << "Carrera: " << lista.alumnos[pos].carrera << endl;
                cout << "Año: " << lista.alumnos[pos].anio << endl;
            }

        void listarTodos(const tListaAlumnos &lista) 
            {
                cout << left << setw(10) << "CÓDIGO" 
                     << setw(30) << "NOMBRE" 
                     << setw(25) << "CARRERA" 
                     << setw(10) << "AÑO" << endl;
                cout << string(75, '=') << endl;
                
                for (int i = 0; i < lista.contador; i++) 
                    {
                        cout << left << setw(10) << lista.alumnos[i].codigo
                            << setw(30) << lista.alumnos[i].nombre
                            << setw(25) << lista.alumnos[i].carrera
                            << setw(10) << lista.alumnos[i].anio << endl;
                    }
            }

        void ordenar(tListaAlumnos &lista, int campo, int orden) 
            {
                for (int i = 0; i < lista.contador - 1; i++) 
                    {
                        for (int j = 0; j < lista.contador - i - 1; j++) 
                            {
                                bool intercambiar = false;
                                
                                switch(campo) 
                                    {
                                        case 1: // Código
                                            if (orden == 1) 
                                                intercambiar = lista.alumnos[j] > lista.alumnos[j+1];
                                                else 
                                                    intercambiar = lista.alumnos[j] < lista.alumnos[j+1];
                                            break;

                                        case 2: // Nombre
                                            if (orden == 1) 
                                                intercambiar = lista.alumnos[j].nombre > lista.alumnos[j+1].nombre;
                                                else 
                                                    intercambiar = lista.alumnos[j].nombre < lista.alumnos[j+1].nombre;
                                            break;

                                        case 3: // Carrera
                                            if (orden == 1) 
                                                intercambiar = lista.alumnos[j].carrera > lista.alumnos[j+1].carrera;
                                                else 
                                                    intercambiar = lista.alumnos[j].carrera < lista.alumnos[j+1].carrera;
                                            break;

                                        case 4: // Año
                                            if (orden == 1) 
                                                intercambiar = lista.alumnos[j].anio > lista.alumnos[j+1].anio;
                                                else 
                                                    intercambiar = lista.alumnos[j].anio < lista.alumnos[j+1].anio;
                                            break;
                                    }
                                
                                if (intercambiar) 
                                    {
                                        Registro::tAlumno temp = lista.alumnos[j];
                                        lista.alumnos[j] = lista.alumnos[j+1];
                                        lista.alumnos[j+1] = temp;
                                    }
                            }
                    }
            }
    }