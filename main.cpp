#include "funciones.h"
#include <iostream>

using namespace std;

// Menu del programa
int menu() {
    int option;

    do {
        cout << endl << "========================================" << endl;
        cout << "     SMART SCHEDULER " << endl;
        cout << "========================================" << endl;
        cout << " 1. Ejecutar datos base" << endl;
        cout << " 2. Ejecutar caso sin solucion" << endl;
        cout << " 3. Ejecutar otro archivo" << endl;
        cout << " 0. Salir" << endl;
        cout << "========================================" << endl;
        cout << "Seleccione una opcion: ";
        cin >> option;
        cout << endl;

        if (option < 0 || option > 3)
            cout << "Opcion invalida, intente otra vez" << endl;

    } while (option < 0 || option > 3);

    return option;
}

int main() {
    int opcion;
    string nombreArchivo;

    do {
        opcion = menu();

        switch (opcion) {
            case 1:
                nombreArchivo = "smart_scheduler_ejemplo.csv";
                break;

            case 2:
                nombreArchivo = "smart_scheduler_sin_solucion.csv";
                break;

            case 3:
                cout << "Ingrese el nombre del archivo: ";
                cin >> nombreArchivo;
                break;

            case 0:
                cout << "Saliendo del programa..." << endl;
                return 0;

        }

        vector<Curso> cursos = cargarCursos(nombreArchivo);

        if (cursos.empty()) {
            continue;
        }

        vector<Seccion> horario;
        vector<vector<Seccion>> soluciones;

        int intentos = 0;
        int podas = 0;
        int totalSecciones = 0;

        for (const Curso& curso : cursos) {
            totalSecciones += curso.secciones.size();
        }

        cout << endl << "Cantidad de cursos: "
             << cursos.size() << endl;

        cout << "Cantidad de secciones: "
             << totalSecciones << endl;

        // Busqueda de horarios validos
        backtracking(cursos, 0, horario, soluciones, intentos, podas);

        mostrarResultados(soluciones, intentos, podas);

    } while (opcion != 0);

    return 0;
}
