#include <iostream>
#include <Windows.h>
#include <string>
#include "../include/gestionAlumnos.h"

using namespace std;

namespace GestionAlumnos 
    {
        void menu() 
            {
                Lista::tListaAlumnos lista;
                Lista::inicializar(lista);
                Archivos::cargar(lista);
                
                int opcion;

                do 
                    {
                        cout << "\n\n==================================\n";
                        cout << "SISTEMA DE GESTIÓN DE ALUMNOS\n";
                        cout << "==================================\n";
                        cout << "1. Crear nuevo alumno\n";
                        cout << "2. Listar todos los alumnos\n";
                        cout << "3. Mostrar un alumno por código\n";
                        cout << "4. Actualizar datos de alumno\n";
                        cout << "5. Eliminar alumno\n";
                        cout << "6. Ordenar alumnos\n";
                        cout << "0. Salir\n";
                        cout << "==================================\n";
                        cout << "Selecciona una opción: ";
                        cin >> opcion;
                        cin.ignore();
                        
                        switch(opcion) 
                        {
                            case 1:
                                crearAlumno(lista);
                                break;

                            case 2:
                                cout << "\n\nLISTADO DE ALUMNOS\n";
                                cout << "===================\n\n";
                                if (lista.contador == 0) 
                                    {
                                        cout << "No hay alumnos registrados.\n";
                                    } 
                                    else 
                                        {
                                            Lista::listarTodos(lista);
                                        }
                                break;

                            case 3:
                                mostrarAlumnoPorCodigo(lista);
                                break;

                            case 4:
                                actualizarAlumno(lista);
                                break;

                            case 5:
                                eliminarAlumno(lista);
                                break;

                            case 6:
                                ordenarAlumnos(lista);
                                break;

                            case 0:
                                Archivos::guardar(lista);
                                cout << "\nDatos guardados. Saliendo...\n";
                                break;

                            default:
                                cout << "\nOpción no válida. Intenta nuevamente.\n";
                        }

                    } while (opcion != 0);
            }

        void crearAlumno(Lista::tListaAlumnos &lista) 
            {
                if (lista.contador < Lista::MAX_ALUMNOS) 
                    {
                        cout << "\n\nCREAR NUEVO ALUMNO\n";
                        cout << "===================\n";
                        
                        Registro::tAlumno nuevo = Registro::nuevoAlumno();
                        nuevo.codigo = Lista::generarCodigo(lista);
                        
                        cout << "Código asignado: " << nuevo.codigo << endl;
                        
                        Lista::insertar(lista, nuevo);
                        Archivos::guardar(lista);
                        
                        cout << "\nAlumno creado exitosamente.\n";
                    } 
                    else 
                        {
                            cout << "\nNo se pueden agregar más alumnos. Límite alcanzado.\n";
                        }
            }

        void mostrarAlumnoPorCodigo(const Lista::tListaAlumnos &lista) 
            {
                string codigo;

                cout << "\nIngresa el código del alumno (ej. A001): ";
                getline(cin, codigo);

                int pos = Lista::buscar(lista, codigo);

                if (pos != -1) 
                    {
                        Lista::mostrar(lista, pos);
                    } 
                    else 
                        {
                            cout << "\nAlumno no encontrado.\n";
                        }
            }

        void actualizarAlumno(Lista::tListaAlumnos &lista) 
            {
                if (lista.contador == 0) 
                    {
                        cout << "\nNo hay alumnos registrados para actualizar.\n";
                        return;
                    }
                
                string codigo;

                cout << "Ingresa el código del alumno a actualizar (ej. A001): ";
                getline(cin, codigo);
                
                int pos = Lista::buscar(lista, codigo);

                if (pos == -1) 
                    {
                        cout << "\nAlumno no encontrado.\n";
                        return;
                    }
                
                cout << "\n\nACTUALIZAR ALUMNO\n";
                cout << "==================\n";
                cout << "Deja en blanco para mantener el valor actual\n";
                
                string temp;
                
                cout << "Nombre actual: " << lista.alumnos[pos].nombre << endl;
                cout << "Nuevo nombre: ";
                getline(cin, temp);
                if (!temp.empty()) lista.alumnos[pos].nombre = temp;
                
                cout << "Carrera actual: " << lista.alumnos[pos].carrera << endl;
                cout << "Nueva carrera: ";
                getline(cin, temp);
                if (!temp.empty()) lista.alumnos[pos].carrera = temp;
                
                cout << "Año actual: " << lista.alumnos[pos].anio << endl;
                cout << "Nuevo año: ";
                getline(cin, temp);
                if (!temp.empty()) lista.alumnos[pos].anio = temp;
                
                Archivos::guardar(lista);

                cout << "\nDatos del alumno actualizados correctamente.\n";
            }

        void eliminarAlumno(Lista::tListaAlumnos &lista) 
            {
                if (lista.contador == 0) 
                    {
                        cout << "\nNo hay alumnos registrados para eliminar.\n";
                        return;
                    }
                
                string codigo;

                cout << "\nIngresa el código del alumno a eliminar (ej. A001): ";
                getline(cin, codigo);
                
                int pos = Lista::buscar(lista, codigo);

                if (pos != -1) 
                    {
                        cout << "\n\nALUMNO A ELIMINAR\n";
                        cout << "==================\n";

                        Lista::mostrar(lista, pos);
                        
                        char confirmar;

                        cout << "\n¿Está seguro que desea eliminar este alumno? (s/n): ";
                        cin >> confirmar;
                        cin.ignore();
                        
                        if (confirmar == 's' || confirmar == 'S') 
                            {
                                Lista::eliminar(lista, pos);
                                Archivos::guardar(lista);

                                cout << "\nAlumno eliminado exitosamente.\n";
                            } 
                            else 
                                {
                                    cout << "\nOperación cancelada.\n";
                                }
                    } 
                    else 
                        {
                            cout << "\nAlumno no encontrado.\n";
                        }
            }

        void ordenarAlumnos(Lista::tListaAlumnos &lista) 
            {
                if (lista.contador == 0) 
                    {
                        cout << "\nNo hay alumnos registrados para ordenar.\n";
                        return;
                    }
                
                int opcionCampo, opcionOrden;
                
                cout << "\n\nORDENAR ALUMNOS\n";
                cout << "================\n";
                cout << "Selecciona campo de ordenamiento:\n";
                cout << "1. Código\n";
                cout << "2. Nombre\n";
                cout << "3. Carrera\n";
                cout << "4. Año\n";
                cout << "Opción: ";
                cin >> opcionCampo;
                cin.ignore();
                
                cout << "\nSelecciona tipo de ordenamiento:\n";
                cout << "1. Ascendente\n";
                cout << "2. Descendente\n";
                cout << "Opción: ";
                cin >> opcionOrden;
                cin.ignore();
                
                Lista::ordenar(lista, opcionCampo, opcionOrden);
                Archivos::guardar(lista);
                
                cout << "\nAlumnos ordenados correctamente.\n";
                cout << "\n\nLISTADO DE ALUMNOS ORDENADOS\n";
                cout << "=============================\n\n";
                Lista::listarTodos(lista);
            }
    }