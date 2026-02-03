#include <iostream>
#include <fstream>
#include <string>

using namespace std;

void registrarLibro();
void mostrarLibros();
void prestarLibro();

int main() {
    int opcion;

    do {
        cout << "===== SISTEMA DE BIBLIOTECA =====\n";
        cout << "1. Registrar libro\n";
        cout << "2. Mostrar libros en stock\n";
        cout << "3. Prestar libro\n";
        cout << "4. Salir\n";
        cout << "Seleccione una opcion: ";
        cin >> opcion;
        cin.ignore();

        switch (opcion) {
            case 1:
                registrarLibro();
                break;
            case 2:
                mostrarLibros();
                break;
            case 3:
                prestarLibro();
                break;
            case 4:
                cout << "Saliendo del sistema...\n";
                break;
            default:
                cout << "Opcion invalida\n";
        }

    } while (opcion != 4);

    return 0;
}

void registrarLibro() {
    ofstream archivo("LibrosEnStock.txt", ios::app);
    string titulo, autor;

    if (!archivo) {
        cout << "Error al abrir el archivo\n";
        return;
    }

    cout << "Ingrese el titulo del libro: ";
    getline(cin, titulo);
    cout << "Ingrese el autor del libro: ";
    getline(cin, autor);

    archivo << titulo << " | " << autor << endl;
    archivo.close();

    cout << "Libro registrado correctamente\n";
}

void mostrarLibros() {
    ifstream archivo("LibrosEnStock.txt");
    string linea;

    if (!archivo) {
        cout << "No hay libros registrados\n";
        return;
    }

    cout << "\n--- LIBROS EN STOCK ---\n";
    while (getline(archivo, linea)) {
        cout << linea << endl;
    }

    archivo.close();
}

void prestarLibro() {
    ifstream stock("LibrosEnStock.txt");
    ofstream prestados("LibrosPrestados.txt", ios::app);
    string linea, buscar;
    bool encontrado = false;

    if (!stock || !prestados) {
        cout << "Error al abrir los archivos\n";
        return;
    }

    cout << "Ingrese el titulo del libro a prestar: ";
    getline(cin, buscar);

    while (getline(stock, linea)) {
        if (linea.find(buscar) != string::npos && !encontrado) {
            prestados << linea << endl;
            encontrado = true;
        }
    }

    stock.close();
    prestados.close();

    if (encontrado)
        cout << "Libro prestado correctamente\n";
    else
        cout << "Libro no encontrado\n";
}
