# Laboratorio de informática - Centro Educativo Los Sabios

Actividad: Lista de objetos en C++
Asignatura: Introducción a la programación
Estudiante: [Junior ivon jose jean]
Matrícula: [2026-1655]

## Descripción del caso

En el laboratorio de informática del Centro Educativo Los Sabios las computadoras se controlaban en un cuaderno, y por eso a veces le asignaban a alguien una computadora que ya estaba ocupada o que estaba dañada.

Para resolver eso hice un programa de consola en C++ con una clase llamada `Computadora`. Con el programa se registran los equipos del laboratorio y se puede saber cuáles están libres, cuáles están ocupados y cuáles están dañados. El programa no deja asignar una computadora ocupada o dañada, y cuando algo no se puede hacer muestra un mensaje diciendo por qué.

La clase tiene los atributos privados `codigo`, `marca`, `memoriaRAM`, `disponible` y `danada`. El constructor recibe el código, la marca y la RAM, y cada computadora empieza disponible y sin daños. También tiene sus métodos get y set (en el set de la RAM se valida que sea mayor que cero) y los métodos `asignar()`, `liberar()`, `reportarDano()`, `reparar()` y `mostrarInformacion()`.

Las computadoras se guardan en un `vector<Computadora>` y se agregan con `push_back()`. No usé herencia, ni variables globales, ni `goto`.

## Datos de entrada

Cuando el programa empieza pide cuántas computadoras se van a registrar (tienen que ser 3 o más). Después, para cada computadora pide:

- Código (por ejemplo PC-01). No se puede repetir.
- Marca (por ejemplo Dell o HP Pavilion).
- Memoria RAM en GB (tiene que ser mayor que 0).

Luego en el menú se escribe el número de la opción y el número de la computadora con la que se quiere trabajar.

## Proceso

Primero se registran las computadoras. Con cada una se crea un objeto y se mete en el vector con `push_back()`.

Después sale el menú principal con estas opciones:

1. Elegir un equipo y operar
2. Mostrar todos los equipos
3. Salir

Si se elige un equipo sale otro menú con lo que se le puede hacer:

1. Asignar equipo: solo funciona si está disponible y no está dañado.
2. Liberar equipo: solo si está ocupado.
3. Reportar daño: solo si no tiene un daño reportado ya.
4. Reparar equipo: solo si está dañado.
5. Mostrar información.
6. Cambiar marca.
7. Cambiar memoria RAM: no acepta 0 ni números negativos.
8. Volver al menú principal.

También validé las entradas. Si se escribe una letra donde va un número, o una opción que no existe, el programa avisa y vuelve a pedir el dato en vez de cerrarse.

## Salida

El programa muestra:

- Un mensaje con [OK] cuando la operación se hizo bien.
- Un mensaje con [NO SE PUEDE] cuando no se puede hacer, por ejemplo cuando se trata de asignar una computadora que ya está ocupada o que está dañada.
- Los datos de cada computadora: código, marca, RAM, si está disponible u ocupada, si está dañada y si se puede asignar.
- La lista de todas las computadoras del laboratorio.

Ejemplo de cómo se ve una computadora:

```
  Codigo      : PC-01
  Marca       : Dell
  Memoria RAM : 8 GB
  Uso         : Ocupada
  Condicion   : Sin danos
  Se puede asignar: NO
```

Los mensajes del programa los escribí sin tildes ni ñ porque en la consola de Windows salían con símbolos raros.

## Capturas

Registro de las computadoras:

<img width="1919" height="1078" alt="Screenshot 2026-12-06 211759" src="https://github.com/user-attachments/assets/4a5490ee-c0ac-4682-a163-a8347218c3f9" />


Asignando un equipo y el mensaje cuando no se puede:

<img width="1919" height="1016" alt="Screenshot 2026-12-06 212447" src="https://github.com/user-attachments/assets/e261f845-f2a3-4048-a666-f5b9c3d943bb" />

Mostrando todos los equipos:
<img width="1919" height="1004" alt="Screenshot 2026-12-06 213019" src="https://github.com/user-attachments/assets/58633c9d-e83b-4b7d-a25c-8d33138c2a61" />


## Cómo ejecutarlo

Lo hice en Visual Studio. Se abre `main.cpp` dentro de un proyecto de consola y se ejecuta con Ctrl + F5.
