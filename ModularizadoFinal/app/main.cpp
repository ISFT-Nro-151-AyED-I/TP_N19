#include <Windows.h>
#include "../include/gestionAlumnos.h"

int main() 
    {
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);
        
        // Llama al menú principal del sistema de gestion de alumnos.
        GestionAlumnos::menu();
        
        return 0;
    }