#include "funciones.h"
#include <fstream>
#include <sstream>
#include <iomanip>

// Convierte las horas a minutos
int convertirMinutos(string hora) {
    int horas, minutos;
    char separador;

    stringstream ss(hora);
    ss >> horas >> separador >> minutos;

    return horas * 60 + minutos;
}

// Lee y almacena los datos del archivo
vector<Curso> cargarCursos(string nombreArchivo) {
    vector<Curso> cursos;
    ifstream archivo(nombreArchivo);
    string linea;

    if (!archivo.is_open()) {
        cout << "Error al abrir el archivo." << endl;
        return cursos;
    }

    getline(archivo, linea);

    while (getline(archivo, linea)) {
        if (linea.empty()) {
            continue;
        }

        stringstream ss(linea);
        Seccion seccion;
        string inicio, fin;

        getline(ss, seccion.curso, ',');
        getline(ss, seccion.numSeccion, ',');
        getline(ss, seccion.dias, ',');
        getline(ss, inicio, ',');
        getline(ss, fin);

        seccion.inicio = convertirMinutos(inicio);
        seccion.fin = convertirMinutos(fin);

        bool encontrado = false;

        for (Curso& curso : cursos) {
            if (curso.nombre == seccion.curso) {
                curso.secciones.push_back(seccion);
                encontrado = true;
                break;
            }
        }

        if (!encontrado) {
            Curso nuevoCurso;
            nuevoCurso.nombre = seccion.curso;
            nuevoCurso.secciones.push_back(seccion);
            cursos.push_back(nuevoCurso);
        }
    }

    archivo.close();
    return cursos;
}

// Detecta si hay conflictos entre dos secciones
bool conflige(Seccion a, Seccion b) {
    for (char dia_A : a.dias) {
        for (char dia_B : b.dias) {
            if (dia_A == dia_B) {
                if (a.inicio < b.fin &&
                    b.inicio < a.fin) {
                    return true;
                }
            }
        }
    }

    return false;
}

// Verifica si la seccion puede ser incluida
bool prometedor(Seccion nuevaSeccion, const vector<Seccion>& horario) {

    for (const Seccion& seccion : horario) {
        if (conflige(nuevaSeccion, seccion)) {
            return false;
        }
    }

    return true;
}

// Genera los horarios sin conflictos
void backtracking(const vector<Curso>& cursos, int indice, vector<Seccion>& horario, vector<vector<Seccion>>& soluciones, int& intentos, int& podas) {

    // Caso base
    if (indice == cursos.size()) {
        soluciones.push_back(horario);
        return;
    }

    for (const Seccion& seccion : cursos[indice].secciones) {
        intentos++;

        if (prometedor(seccion, horario)) {
            horario.push_back(seccion);

            // Llamada recursiva
            backtracking(cursos, indice + 1, horario,soluciones, intentos, podas);

            // Retroceso
            horario.pop_back();
        }
        else {
            // Poda por conflicto
            podas++;
        }
    }
}

// Convierte los minutos otra vez a HH:MM
string convertirHora(int tiempo) {
    int horas = tiempo / 60;
    int minutos = tiempo % 60;

    stringstream ss;
    ss << setfill('0') << setw(2) << horas << ":" << setw(2) << minutos;
    return ss.str();
}

// Muestra los horarios e información
void mostrarResultados(
    const vector<vector<Seccion>>& soluciones,
    int intentos, int podas) {

    cout << endl << "Horarios validos: " << soluciones.size() << endl;

    if (soluciones.empty()) {
        cout << endl << "No existe solucion." << endl;
    }

    for (int i = 0; i < soluciones.size() && i < 5; i++) {

        cout << endl << "Horario " << i + 1 << ":" << endl;

        for (const Seccion& seccion : soluciones[i]) {
            cout << seccion.curso << "-" << seccion.numSeccion << "  " << seccion.dias << "  "
                 << convertirHora(seccion.inicio) << "-" << convertirHora(seccion.fin) << endl;
        }
    }

    cout << endl << "Opciones intentadas: " << intentos << endl;
    cout << "Podas por conflicto: " << podas << endl;
}
