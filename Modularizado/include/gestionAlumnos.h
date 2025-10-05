#ifndef GESTIONALUMNOS_H
#define GESTIONALUMNOS_H

#include <iostream>
#include <Windows.h>
#include <string>
#include <iomanip>
#include <fstream>

using namespace std;

const int MAX_ALUMNOS = 100;
const int CODIGO_INICIAL = 1;
const string ARCHIVO_ALUMNOS = "../files/Alumnos.txt";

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
bool operator>(tAlumno opIzq, tAlumno opDer);
bool operator<(tAlumno opIzq, tAlumno opDer);

#endif