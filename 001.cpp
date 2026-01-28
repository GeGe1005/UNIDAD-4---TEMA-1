#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;
int leerPositivo(string mensaje) {
    int x;
    do {
        cout << mensaje;
        cin >> x;
        if (x < 0)
            cout << "Valor invalido. Intente nuevamente.\n";
    } while (x < 0);
    return x;
}
// Mostrara todos los libros
void mostrarLibros(const vector<vector<string>>& libros,
                   const vector<vector<int>>& stock) {
    cout << "\nLISTADO DE LIBROS\n";
    for (int i = 0; i < libros.size(); i++) {
        cout << i << ") "
             << libros[i][0] << " | Categoria: " << libros[i][1]
             << " | Stock: " << stock[i][0]
             << " | Prestados: " << stock[i][1] << endl;
    }
}
// Guardara los libro
void guardarLibro(vector<vector<string>>& libros,
                  vector<vector<int>>& stock,
                  vector<vector<int>>& prestamos) {
    string nombre, categoria;
    int cantidad;
    cin.ignore();
    cout << "Nombre del libro: ";
    getline(cin, nombre);
    cout << "Categoria: ";
    getline(cin, categoria);
    cantidad = leerPositivo("Stock total: ");
    libros.push_back({nombre, categoria});
    stock.push_back({cantidad, 0});
    prestamos.push_back({0, 0, 0, 0, 0});
    cout << "Libro guardado correctamente.\n";
}
// Insertara un libro (uso de insert)
void insertarLibro(vector<vector<string>>& libros,
                   vector<vector<int>>& stock,
                   vector<vector<int>>& prestamos) {
    int pos = leerPositivo("Posicion donde insertar: ");
    if (pos > libros.size()) {
        cout << "Posicion invalida.\n";
        return;
    }
    string nombre, categoria;
    int cantidad;
    cin.ignore();
    cout << "Nombre del libro: ";
    getline(cin, nombre);
    cout << "Categoria: ";
    getline(cin, categoria);
    cantidad = leerPositivo("Stock total: ");
    libros.insert(libros.begin() + pos, {nombre, categoria});
    stock.insert(stock.begin() + pos, {cantidad, 0});
    prestamos.insert(prestamos.begin() + pos, {0, 0, 0, 0, 0});
    cout << "Libro insertado correctamente.\n";
}
// Registrara si se realiza algun prestamo
void prestarLibro(vector<vector<int>>& stock,
                  vector<vector<int>>& prestamos) {
    int id = leerPositivo("ID del libro: ");
    int dia = leerPositivo("Dia (0=Lun, 1=Mar, 2=Mie, 3=Jue, 4=Vie): ");
    if (id < stock.size() && dia < 5 && stock[id][0] > 0) {
        stock[id][0]--;
        stock[id][1]++;
        prestamos[id][dia]++;
        cout << "Prestamo realizado con exito.\n";
    } else {
        cout << "No se puede realizar el prestamo.\n";
    }
}

// Mostrar libros disponibles
void mostrarDisponibles(const vector<vector<string>>& libros,
                        const vector<vector<int>>& stock) {
    cout << "\nLIBROS DISPONIBLES\n";
    for (int i = 0; i < libros.size(); i++) {
        if (stock[i][0] > 0) {
            cout << libros[i][0] << " (" << stock[i][0] << " disponibles)\n";
        }
    }
}
// Modificara la informacion de un libro si es necesario
void modificarLibro(vector<vector<string>>& libros,
                    vector<vector<int>>& stock) {
    int id = leerPositivo("ID del libro a modificar: ");
    if (id >= libros.size()) {
        cout << "ID invalido.\n";
        return;
    }
    cin.ignore();
    cout << "Nuevo nombre: ";
    getline(cin, libros[id][0]);
    cout << "Nueva categoria: ";
    getline(cin, libros[id][1]);
    stock[id][0] = leerPositivo("Nuevo stock total: ");
    cout << "Libro modificado correctamente.\n";
}
// Eliminara si hay algun libro  inexistente  (uso de erase)
void eliminarLibro(vector<vector<string>>& libros,
                   vector<vector<int>>& stock,
                   vector<vector<int>>& prestamos) {
    int id = leerPositivo("ID del libro a eliminar: ");
    if (id >= libros.size()) {
        cout << "ID invalido.\n";
        return;
    }
    libros.erase(libros.begin() + id);
    stock.erase(stock.begin() + id);
    prestamos.erase(prestamos.begin() + id);
    cout << "Libro eliminado correctamente.\n";
}
// Buscara libros por el nombre o categoria
void buscarLibro(const vector<vector<string>>& libros) {
    string texto;
    cin.ignore();
    cout << "Buscar (nombre o categoria): ";
    getline(cin, texto);
    cout << "\nRESULTADOS DE BUSQUEDA\n";
    for (int i = 0; i < libros.size(); i++) {
        if (libros[i][0].find(texto) != string::npos ||
            libros[i][1].find(texto) != string::npos) {
            cout << libros[i][0] << " | Categoria: " << libros[i][1] << endl;
        }
    }
}
// Reporte estadistico de la informacion complementada por el usuario
void reporte(const vector<vector<string>>& libros,
             const vector<vector<int>>& prestamos) {
    vector<string> dias = {"Lunes","Martes","Miercoles","Jueves","Viernes"};
    int maxPrestamos = 0, libroMax = 0, diaMax = 0;
    for (int i = 0; i < prestamos.size(); i++) {
        for (int j = 0; j < 5; j++) {
            if (prestamos[i][j] > maxPrestamos) {
                maxPrestamos = prestamos[i][j];
                libroMax = i;
                diaMax = j;
            }
        }
    }
    if (!libros.empty()) {
        cout << "\nREPORTE DE PRESTAMOS\n";
        cout << "Libro mas prestado: " << libros[libroMax][0] << endl;
        cout << "Dia con mas prestamos: " << dias[diaMax] << endl;
    }
}
//Menu todal de la infoemacion que necesitemos
int main() {
    vector<vector<string>> libros;
    vector<vector<int>> stock;
    vector<vector<int>> prestamos;
    int opcion;
    do {
        cout << "\n===== MENU BIBLIOTECA =====\n";
        cout << "1. Guardar libro\n";
        cout << "2. Insertar libro\n";
        cout << "3. Registrar prestamo\n";
        cout << "4. Mostrar libros disponibles\n";
        cout << "5. Modificar libro\n";
        cout << "6. Eliminar libro\n";
        cout << "7. Buscar libro\n";
        cout << "8. Reporte estadistico\n";
        cout << "0. Salir\n";
        cout << "Opcion: ";
        cin >> opcion;
        switch (opcion) {
            case 1: guardarLibro(libros, stock, prestamos); break;
            case 2: insertarLibro(libros, stock, prestamos); break;
            case 3: prestarLibro(stock, prestamos); break;
            case 4: mostrarDisponibles(libros, stock); break;
            case 5: modificarLibro(libros, stock); break;
            case 6: eliminarLibro(libros, stock, prestamos); break;
            case 7: buscarLibro(libros); break;
            case 8: reporte(libros, prestamos); break;
            case 0: cout << "Saliendo del sistema...\n"; break;
            default: cout << "Opcion invalida.\n";
        }
    } while (opcion != 0);
    return 0;
}

