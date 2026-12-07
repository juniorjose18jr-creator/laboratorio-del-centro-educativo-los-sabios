/*
 * Actividad: Lista de objetos en C++
 * Caso practico: Laboratorio de informatica del Centro Educativo Los Sabios
 *
 * Programa de consola que registra las computadoras del laboratorio y
 * controla su uso para no asignar equipos ocupados o danados.
 *
 * Conceptos aplicados: clase, objetos, atributos privados, constructor,
 * metodos get/set, encapsulamiento y vector<Computadora>.
 */

#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <cstdlib>

using namespace std;

// ======================================================================
//  CLASE COMPUTADORA
// ======================================================================
class Computadora {
private:
    // Atributos privados (encapsulamiento)
    string codigo;
    string marca;
    int memoriaRAM;     // en GB
    bool disponible;    // true = libre, false = ocupada (asignada)
    bool danada;        // true = tiene un dano reportado

public:
    // Constructor: recibe codigo, marca y RAM.
    // Todo equipo inicia disponible y sin danos.
    Computadora(string codigo, string marca, int memoriaRAM) {
        this->codigo = codigo;
        this->marca = marca;
        this->memoriaRAM = 1;          // valor seguro por defecto
        setMemoriaRAM(memoriaRAM);     // se valida que sea mayor que cero
        this->disponible = true;
        this->danada = false;
    }

    // ---------------------- Metodos GET ----------------------
    string getCodigo() const { return codigo; }
    string getMarca() const { return marca; }
    int getMemoriaRAM() const { return memoriaRAM; }
    bool getDisponible() const { return disponible; }
    bool getDanada() const { return danada; }

    // ---------------------- Metodos SET ----------------------
    void setCodigo(string nuevoCodigo) {
        codigo = nuevoCodigo;
    }

    void setMarca(string nuevaMarca) {
        marca = nuevaMarca;
    }

    // Valida que la RAM sea mayor que cero.
    // Devuelve true si se pudo cambiar y false si el valor no es valido.
    bool setMemoriaRAM(int nuevaRAM) {
        if (nuevaRAM <= 0) {
            cout << "  [ERROR] La memoria RAM debe ser mayor que cero. "
                << "Se conserva el valor actual (" << memoriaRAM << " GB).\n";
            return false;
        }
        memoriaRAM = nuevaRAM;
        return true;
    }

    // ------------------- Metodos de operacion -------------------

    // Asigna el equipo a un estudiante: solo si esta disponible y sin danos.
    bool asignar() {
        if (danada) {
            cout << "  [NO SE PUEDE] La computadora " << codigo
                << " esta danada. Debe repararse antes de asignarla.\n";
            return false;
        }
        if (!disponible) {
            cout << "  [NO SE PUEDE] La computadora " << codigo
                << " ya esta ocupada. Elija otro equipo o liberela primero.\n";
            return false;
        }
        disponible = false;
        cout << "  [OK] La computadora " << codigo << " fue asignada correctamente.\n";
        return true;
    }

    // Libera el equipo: solo si esta ocupado.
    bool liberar() {
        if (disponible) {
            cout << "  [NO SE PUEDE] La computadora " << codigo
                << " no esta ocupada, no hay nada que liberar.\n";
            return false;
        }
        disponible = true;
        cout << "  [OK] La computadora " << codigo << " fue liberada correctamente.\n";
        return true;
    }

    // Reporta un dano: solo si no tiene ya un dano reportado.
    bool reportarDano() {
        if (danada) {
            cout << "  [NO SE PUEDE] La computadora " << codigo
                << " ya tiene un dano reportado.\n";
            return false;
        }
        danada = true;
        cout << "  [OK] Se reporto el dano de la computadora " << codigo
            << ". No podra asignarse hasta que sea reparada.\n";
        return true;
    }

    // Repara el equipo: solo si esta danado.
    bool reparar() {
        if (!danada) {
            cout << "  [NO SE PUEDE] La computadora " << codigo
                << " no esta danada, no necesita reparacion.\n";
            return false;
        }
        danada = false;
        cout << "  [OK] La computadora " << codigo << " fue reparada correctamente.\n";
        return true;
    }

    // Muestra todos los datos del equipo.
    void mostrarInformacion() const {
        cout << "  Codigo      : " << codigo << "\n";
        cout << "  Marca       : " << marca << "\n";
        cout << "  Memoria RAM : " << memoriaRAM << " GB\n";
        cout << "  Uso         : " << (disponible ? "Disponible" : "Ocupada") << "\n";
        cout << "  Condicion   : " << (danada ? "Danada" : "Sin danos") << "\n";
        cout << "  Se puede asignar: "
            << ((disponible && !danada) ? "SI" : "NO") << "\n";
    }
};

// ======================================================================
//  FUNCIONES AUXILIARES (lectura segura de datos por teclado)
// ======================================================================

// Lee un numero entero; si el usuario escribe letras u otro valor
// invalido, muestra un mensaje y vuelve a pedirlo.
int leerEntero(const string& mensaje) {
    int valor;
    while (true) {
        cout << mensaje;
        if (cin >> valor) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return valor;
        }
        if (cin.eof()) {            // se cerro la entrada (Ctrl+Z / Ctrl+D)
            cout << "\nEntrada finalizada. Saliendo del programa.\n";
            exit(0);
        }
        cout << "  [ERROR] Debe escribir un numero entero.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Lee un numero entero dentro de un rango [minimo, maximo].
int leerEnteroEnRango(const string& mensaje, int minimo, int maximo) {
    int valor = leerEntero(mensaje);
    while (valor < minimo || valor > maximo) {
        cout << "  [ERROR] Opcion fuera de rango. Debe estar entre "
            << minimo << " y " << maximo << ".\n";
        valor = leerEntero(mensaje);
    }
    return valor;
}

// Lee un texto que no este vacio (permite espacios, ej. "HP Pavilion").
string leerTexto(const string& mensaje) {
    string texto;
    while (true) {
        cout << mensaje;
        if (!getline(cin, texto)) { // se cerro la entrada (Ctrl+Z / Ctrl+D)
            cout << "\nEntrada finalizada. Saliendo del programa.\n";
            exit(0);
        }
        // Quitar espacios al inicio y al final
        size_t inicio = texto.find_first_not_of(" \t\r");
        if (inicio != string::npos) {
            size_t fin = texto.find_last_not_of(" \t\r");
            return texto.substr(inicio, fin - inicio + 1);
        }
        cout << "  [ERROR] Este dato no puede quedar vacio.\n";
    }
}

// Lee la memoria RAM validando que sea mayor que cero.
int leerRAM(const string& mensaje) {
    int ram = leerEntero(mensaje);
    while (ram <= 0) {
        cout << "  [ERROR] La memoria RAM debe ser mayor que cero.\n";
        ram = leerEntero(mensaje);
    }
    return ram;
}

// Busca una computadora por su codigo. Devuelve la posicion o -1.
int buscarPorCodigo(const vector<Computadora>& equipos, const string& codigo) {
    for (size_t i = 0; i < equipos.size(); i++) {
        if (equipos[i].getCodigo() == codigo) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

// Muestra todos los equipos registrados.
void mostrarTodos(const vector<Computadora>& equipos) {
    cout << "\n========== EQUIPOS DEL LABORATORIO ==========\n";
    for (size_t i = 0; i < equipos.size(); i++) {
        cout << "\n Equipo #" << (i + 1) << "\n";
        equipos[i].mostrarInformacion();
    }
    cout << "\n Total de equipos: " << equipos.size() << "\n";
    cout << "=============================================\n";
}

// Muestra una lista corta para que el usuario elija un equipo.
void mostrarListaCorta(const vector<Computadora>& equipos) {
    cout << "\n Equipos registrados:\n";
    for (size_t i = 0; i < equipos.size(); i++) {
        string estado;
        if (equipos[i].getDanada()) {
            estado = "Danada";
        }
        else if (!equipos[i].getDisponible()) {
            estado = "Ocupada";
        }
        else {
            estado = "Disponible";
        }
        cout << "  " << (i + 1) << ". " << equipos[i].getCodigo()
            << " - " << equipos[i].getMarca()
            << " (" << estado << ")\n";
    }
}

// Registra las computadoras por teclado y las agrega con push_back().
void registrarEquipos(vector<Computadora>& equipos) {
    cout << "\n--- REGISTRO DE COMPUTADORAS ---\n";
    int cantidad = leerEntero("Cuantas computadoras desea registrar? (minimo 3): ");
    while (cantidad < 3) {
        cout << "  [ERROR] Debe registrar al menos 3 computadoras.\n";
        cantidad = leerEntero("Cuantas computadoras desea registrar? (minimo 3): ");
    }

    for (int i = 0; i < cantidad; i++) {
        cout << "\n Computadora " << (i + 1) << " de " << cantidad << "\n";

        string codigo = leerTexto("  Codigo: ");
        while (buscarPorCodigo(equipos, codigo) != -1) {
            cout << "  [ERROR] Ya existe una computadora con el codigo "
                << codigo << ". Escriba otro.\n";
            codigo = leerTexto("  Codigo: ");
        }

        string marca = leerTexto("  Marca: ");
        int ram = leerRAM("  Memoria RAM (GB): ");

        Computadora nueva(codigo, marca, ram);
        equipos.push_back(nueva);
        cout << "  [OK] Computadora " << codigo << " registrada.\n";
    }
}

// Submenu de operaciones sobre un equipo seleccionado.
void operarEquipo(Computadora& equipo) {
    int opcion = 0;
    do {
        cout << "\n----- OPERACIONES: " << equipo.getCodigo() << " -----\n";
        cout << " 1. Asignar equipo\n";
        cout << " 2. Liberar equipo\n";
        cout << " 3. Reportar dano\n";
        cout << " 4. Reparar equipo\n";
        cout << " 5. Mostrar informacion\n";
        cout << " 6. Cambiar marca\n";
        cout << " 7. Cambiar memoria RAM\n";
        cout << " 8. Volver al menu principal\n";
        opcion = leerEnteroEnRango(" Elija una opcion: ", 1, 8);

        switch (opcion) {
        case 1:
            equipo.asignar();
            break;
        case 2:
            equipo.liberar();
            break;
        case 3:
            equipo.reportarDano();
            break;
        case 4:
            equipo.reparar();
            break;
        case 5:
            cout << "\n";
            equipo.mostrarInformacion();
            break;
        case 6:
            equipo.setMarca(leerTexto("  Nueva marca: "));
            cout << "  [OK] Marca actualizada.\n";
            break;
        case 7: {
            int nuevaRAM = leerEntero("  Nueva memoria RAM (GB): ");
            if (equipo.setMemoriaRAM(nuevaRAM)) {
                cout << "  [OK] Memoria RAM actualizada a "
                    << equipo.getMemoriaRAM() << " GB.\n";
            }
            break;
        }
        case 8:
            cout << "  Volviendo al menu principal...\n";
            break;
        }
    } while (opcion != 8);
}

// ======================================================================
//  PROGRAMA PRINCIPAL
// ======================================================================
int main() {
    vector<Computadora> equipos;   // variable local, no global

    cout << "=============================================\n";
    cout << "   LABORATORIO DE INFORMATICA\n";
    cout << "   Centro Educativo Los Sabios\n";
    cout << "=============================================\n";

    registrarEquipos(equipos);

    int opcion = 0;
    do {
        cout << "\n=========== MENU PRINCIPAL ===========\n";
        cout << " 1. Elegir un equipo y operar\n";
        cout << " 2. Mostrar todos los equipos\n";
        cout << " 3. Salir\n";
        opcion = leerEnteroEnRango(" Elija una opcion: ", 1, 3);

        switch (opcion) {
        case 1: {
            mostrarListaCorta(equipos);
            int numero = leerEnteroEnRango(
                " Numero del equipo (0 para cancelar): ",
                0, static_cast<int>(equipos.size()));
            if (numero == 0) {
                cout << "  Operacion cancelada.\n";
            }
            else {
                operarEquipo(equipos[numero - 1]);
            }
            break;
        }
        case 2:
            mostrarTodos(equipos);
            break;
        case 3:
            cout << "\nGracias por usar el sistema. Hasta luego!\n";
            break;
        }
    } while (opcion != 3);

    return 0;
}
