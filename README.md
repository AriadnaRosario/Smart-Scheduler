
# Smart Scheduler

## Descripción

El proyecto es un programa desarrollado en C++ que permite generar horarios académicos sin conflictos mediante el algoritmo de backtracking recursivo. El programa selecciona una sección de cada curso y descarta las combinaciones que presentan conflictos de horario.

## Lenguaje y herramientas

- C++ 

## Instrucciones de ejecución

1. Abrir el repositorio en GitHub.
2. Seleccionar Code y luego Codespaces.
3. Abrir la terminal.
4. Compilar el programa utilizando: g++ main.cpp funciones.cpp -o scheduler
5. Ejecutar el programa utilizando: ./scheduler
   
## Muestra de salida
### Menú 

1. Ejecutar datos base.
2. Ejecutar caso sin solución.
3. Ejecutar otro archivo.
0. Salir.

Para realizar las pruebas adicionales se selecciona la opción 3 y se ingresar el nombre del archivo.

### Ejemplo de resultados al seleccionar 1

```
Cantidad de cursos: 5
Cantidad de secciones: 15

Horarios validos: 52

El programa muestra hasta cinco horarios válidos.

Opciones intentadas: 177
podas por conflicto: 67
```

## Integrante

- Ariadna Rosario Cabán

## Curso

COMP 4017 
