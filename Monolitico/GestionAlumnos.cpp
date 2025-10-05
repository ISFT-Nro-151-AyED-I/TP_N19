#include <iostream>
#include <Windows.h>
#include <string>
#include <iomanip>
#include <fstream>


using namespace std;

const int MAX_ALUMNOS = 100;
const int CODIGO_INICIAL = 1;
const string ARCHIVO_ALUMNOS = "Alumnos.txt";

typedef struct 
    {
        string codigo;
        string nombre;
        string carrera;
        string anio;
    } tAlumno;

typedef struct 
    {
        tAlumno alumnos[MAX_ALUMNOS];
        int contador;
    } tListaAlumnos;

// Prototipos de funciones.
void menu();
void cargarAlumnos(tListaAlumnos &lista);
void guardarAlumnos(const tListaAlumnos &lista);
void crearAlumno(tListaAlumnos &lista);
void listarAlumnos(const tListaAlumnos &lista);
void mostrarAlumno(const tListaAlumnos &lista, const string &codigo);
void actualizarAlumno(tListaAlumnos &lista);
void eliminarAlumno(tListaAlumnos &lista);
void ordenarAlumnos(tListaAlumnos &lista);
int buscarAlumno(const tListaAlumnos &lista, const string &codigo);
string generarCodigo(const tListaAlumnos &lista);

// Sobrecarga de operadores.
bool operator>(tAlumno opIzq, tAlumno opDer);
bool operator<(tAlumno opIzq, tAlumno opDer);

int main() 
    {
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);
        
        menu();
        return 0;
    }

void menu() 
    {
        tListaAlumnos lista;
        lista.contador = 0;
        
        cargarAlumnos(lista);
        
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
                        listarAlumnos(lista);
                        break;

                    case 3: 
                        {
                            string codigo;

                            cout << "\nIngresa el código del alumno (ej. A001): ";
                            getline(cin, codigo);

                            mostrarAlumno(lista, codigo);
                            break;
                        }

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
                        guardarAlumnos(lista);

                        cout << "\nDatos guardados. Saliendo...\n";
                        break;

                    default:
                        cout << "\nOpción no válida. Intenta nuevamente.\n";
                }

            } while (opcion != 0);
    }

void cargarAlumnos(tListaAlumnos &lista) 
    {
        ifstream archivo(ARCHIVO_ALUMNOS);
        
        if (archivo.is_open()) 
            {
                lista.contador = 0;
                
                while (lista.contador < MAX_ALUMNOS && getline(archivo, lista.alumnos[lista.contador].codigo)) 
                    {
                        getline(archivo, lista.alumnos[lista.contador].nombre);
                        getline(archivo, lista.alumnos[lista.contador].carrera);
                        getline(archivo, lista.alumnos[lista.contador].anio);
                        lista.contador++;
                    }

                archivo.close();
            }
    }

void guardarAlumnos(const tListaAlumnos &lista) 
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

string generarCodigo(const tListaAlumnos &lista) 
    {
        if (lista.contador == 0) 
            {
                return "A" + string(3 - to_string(CODIGO_INICIAL).length(), '0') + to_string(CODIGO_INICIAL);
            }
        
        string ultimoCodigo = lista.alumnos[lista.contador-1].codigo.substr(1);
        int numCodigo = stoi(ultimoCodigo) + 1;
        
        return "A" + string(3 - to_string(numCodigo).length(), '0') + to_string(numCodigo);
    }

void crearAlumno(tListaAlumnos &lista) 
    {
        if (lista.contador < MAX_ALUMNOS) 
            {
                tAlumno nuevo;
                nuevo.codigo = generarCodigo(lista);
                
                cout << "\n\nCREAR NUEVO ALUMNO\n";
                cout << "===================\n";

                cout << "Código asignado: " << nuevo.codigo << endl;

                cout << "Nombre completo: ";
                getline(cin, nuevo.nombre);

                cout << "Carrera: ";
                getline(cin, nuevo.carrera);

                cout << "Año de cursada: ";
                getline(cin, nuevo.anio);
                
                lista.alumnos[lista.contador] = nuevo;
                lista.contador++;
                
                cout << "\nAlumno creado exitosamente.\n";

                guardarAlumnos(lista);

            } 
            else 
                {
                    cout << "\nNo se pueden agregar más alumnos. Límite alcanzado.\n";
                }
    }

void listarAlumnos(const tListaAlumnos &lista) 
    {
        cout << "\n\nLISTADO DE ALUMNOS\n";
        cout << "===================\n\n";

        if (lista.contador == 0) 
            {
                cout << "No hay alumnos registrados.\n";
            } 
            else 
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
    }

void mostrarAlumno(const tListaAlumnos &lista, const string &codigo) 
    {
        int pos = buscarAlumno(lista, codigo);
        
        if (pos != -1) 
            {
                cout << "\n\nDATOS DEL ALUMNO\n";
                cout << "=================\n";
                cout << "Código: " << lista.alumnos[pos].codigo << endl;
                cout << "Nombre: " << lista.alumnos[pos].nombre << endl;
                cout << "Carrera: " << lista.alumnos[pos].carrera << endl;
                cout << "Año: " << lista.alumnos[pos].anio << endl;
            } 
            else 
                {
                    cout << "\nAlumno no encontrado.\n";
                }
    }

void actualizarAlumno(tListaAlumnos &lista) 
    {
        if (lista.contador == 0) 
            {
                cout << "\nNo hay alumnos registrados para actualizar.\n";
                return;
            }
        
        string codigo;
        cout << "Ingresa el código del alumno a actualizar (ej. A001): ";
        getline(cin, codigo);
        
        int pos = buscarAlumno(lista, codigo);
        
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
        
        guardarAlumnos(lista);

        cout << "\nDatos del alumno actualizados correctamente.\n";
    }

void eliminarAlumno(tListaAlumnos &lista) 
    {
        if (lista.contador == 0) 
            {
                cout << "\nNo hay alumnos registrados para eliminar.\n";
                return;
            }
        
        string codigo;

        cout << "\nIngresa el código del alumno a eliminar (ej. A001): ";
        getline(cin, codigo);
        
        int pos = buscarAlumno(lista, codigo);
        
        if (pos != -1) 
            {
                cout << "\n\nALUMNO A ELIMINAR\n";
                cout << "==================\n";

                mostrarAlumno(lista, codigo);
                
                char confirmar;

                cout << "\n¿Está seguro que desea eliminar este alumno? (s/n): ";
                cin >> confirmar;
                cin.ignore();
                
                if (confirmar == 's' || confirmar == 'S') 
                    {
                        for (int i = pos; i < lista.contador - 1; i++) 
                            {
                                lista.alumnos[i] = lista.alumnos[i + 1];
                            }

                        lista.contador--;
                        
                        cout << "\nAlumno eliminado exitosamente.\n";

                        guardarAlumnos(lista);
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

void ordenarAlumnos(tListaAlumnos &lista) 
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
        
        // Algoritmo de ordenamiento por burbuja.
        for (int i = 0; i < lista.contador - 1; i++) 
            {
                for (int j = 0; j < lista.contador - i - 1; j++) 
                    {
                        bool intercambiar = false;
                        
                        switch(opcionCampo) 
                            {
                                case 1: // Código.
                                    if (opcionOrden == 1) 
                                        intercambiar = lista.alumnos[j] > lista.alumnos[j+1];
                                        else 
                                            intercambiar = lista.alumnos[j] < lista.alumnos[j+1];
                                    break;

                                case 2: // Nombre.
                                    if (opcionOrden == 1) 
                                        intercambiar = lista.alumnos[j].nombre > lista.alumnos[j+1].nombre;
                                        else 
                                            intercambiar = lista.alumnos[j].nombre < lista.alumnos[j+1].nombre;
                                    break;

                                case 3: // Carrera.
                                    if (opcionOrden == 1) 
                                        intercambiar = lista.alumnos[j].carrera > lista.alumnos[j+1].carrera;
                                        else 
                                            intercambiar = lista.alumnos[j].carrera < lista.alumnos[j+1].carrera;
                                    break;

                                case 4: // Año.
                                    if (opcionOrden == 1) 
                                        intercambiar = lista.alumnos[j].anio > lista.alumnos[j+1].anio;
                                        else 
                                            intercambiar = lista.alumnos[j].anio < lista.alumnos[j+1].anio;
                                    break;

                                default:
                                    cout << "Opción no válida.\n";
                                    return;
                            }
                        
                        if (intercambiar) 
                            {
                                tAlumno temp = lista.alumnos[j];
                                lista.alumnos[j] = lista.alumnos[j+1];
                                lista.alumnos[j+1] = temp;
                            }
                    }
            }
        
        guardarAlumnos(lista);
        cout << "\nAlumnos ordenados correctamente.\n";
        listarAlumnos(lista);
    }

int buscarAlumno(const tListaAlumnos &lista, const string &codigo) 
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

// Implementación de operadores sobrecargados.
bool operator>(tAlumno opIzq, tAlumno opDer) 
    {
        return opIzq.codigo > opDer.codigo;
    }

bool operator<(tAlumno opIzq, tAlumno opDer) 
    {
        return opIzq.codigo < opDer.codigo;
    }