#ifndef FUNCIONES_H
#define FUNCIONES_H

#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct Seccion {
    string curso;
    string numSeccion;
    string dias;
    int inicio;
    int fin;
};

struct Curso {
    string nombre;
    vector<Seccion> secciones;
};

int convertirMinutos(string hora);
vector<Curso> cargarCursos(string nombreArchivo);
bool conflige(Seccion a, Seccion b);
bool prometedor(Seccion nuevaSeccion, const vector<Seccion>& horario);
void backtracking(const vector<Curso>& cursos, int indice, vector<Seccion>& horario, vector<vector<Seccion>>& soluciones, int& intentos, int& podas);
string convertirHora(int tiempo);
void mostrarResultados(const vector<vector<Seccion>>& soluciones, int intentos, int podas);

#endif
