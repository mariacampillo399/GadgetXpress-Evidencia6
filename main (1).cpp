#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct Producto {
    string codigo;
    string nombre;
    int cantidad;
};

void mostrarMenu() {
    cout << "\n=====================================\n";
    cout << "        SISTEMA GADGETXPRESS\n";
    cout << "=====================================\n";
    cout << "1. Agregar producto\n";
    cout << "2. Listar productos\n";
    cout << "3. Actualizar cantidad\n";
    cout << "4. Reporte bajo inventario\n";
    cout << "5. Simular venta\n";
    cout << "6. Salir\n";
    cout << "=====================================\n";
    cout << "Seleccione una opcion: ";
}

int buscarProducto(vector<Producto>& inventario, string codigo) {

    for (int i = 0; i < inventario.size(); i++) {

        if (inventario[i].codigo == codigo) {
            return i;
        }
    }

    return -1;
}

void agregarProducto(vector<Producto>& inventario) {

    Producto nuevo;

    cout << "\n=========== AGREGAR PRODUCTO ===========\n";

    cout << "Codigo del producto: ";
    cin >> nuevo.codigo;

    if (buscarProducto(inventario, nuevo.codigo) != -1) {
        cout << "ERROR: El producto ya existe.\n";
        return;
    }

    cin.ignore();

    cout << "Nombre del producto: ";
    getline(cin, nuevo.nombre);

    cout << "Cantidad disponible: ";
    cin >> nuevo.cantidad;

    inventario.push_back(nuevo);

    cout << "\nProducto agregado correctamente.\n";
}

void listarProductos(vector<Producto>& inventario) {

    cout << "\n============== INVENTARIO ==============\n";

    if (inventario.empty()) {
        cout << "No hay productos registrados.\n";
        return;
    }

    cout << "CODIGO\tNOMBRE\t\tCANTIDAD\n";
    cout << "----------------------------------------\n";

    for (int i = 0; i < inventario.size(); i++) {

        cout << inventario[i].codigo << "\t"
             << inventario[i].nombre << "\t\t"
             << inventario[i].cantidad << endl;
    }

    cout << "----------------------------------------\n";
}

void actualizarCantidad(vector<Producto>& inventario) {

    string codigo;
    int nuevaCantidad;

    cout << "\n========== ACTUALIZAR PRODUCTO ==========\n";

    cout << "Ingrese el codigo del producto: ";
    cin >> codigo;

    int posicion = buscarProducto(inventario, codigo);

    if (posicion == -1) {
        cout << "Producto no encontrado.\n";
        return;
    }

    cout << "Nueva cantidad: ";
    cin >> nuevaCantidad;

    inventario[posicion].cantidad = nuevaCantidad;

    cout << "Cantidad actualizada correctamente.\n";
}

void reporteBajoInventario(vector<Producto>& inventario) {

    bool encontrados = false;

    cout << "\n============================================\n";
    cout << "         REPORTE BAJO INVENTARIO\n";
    cout << "============================================\n\n";

    cout << "CODIGO\tNOMBRE\t\tCANTIDAD\n";
    cout << "--------------------------------------------\n";

    for (int i = 0; i < inventario.size(); i++) {

        if (inventario[i].cantidad < 5) {

            cout << inventario[i].codigo << "\t"
                 << inventario[i].nombre << "\t\t"
                 << inventario[i].cantidad << endl;

            encontrados = true;
        }
    }

    if (!encontrados) {
        cout << "Todos los productos tienen stock suficiente.\n";
    }

    cout << "============================================\n";
}

void simularVenta(vector<Producto>& inventario) {

    string codigo;
    int cantidadVenta;

    cout << "\n========== SIMULAR VENTA ==========\n";

    cout << "Ingrese el codigo del producto: ";
    cin >> codigo;

    int posicion = buscarProducto(inventario, codigo);

    if (posicion == -1) {
        cout << "ERROR: El producto no existe en el inventario.\n";
        return;
    }

    cout << "Cantidad a vender: ";
    cin >> cantidadVenta;

    if (cantidadVenta > inventario[posicion].cantidad) {
        cout << "ERROR: No hay suficiente inventario disponible.\n";
        return;
    }

    inventario[posicion].cantidad -= cantidadVenta;

    cout << "Venta realizada con exito.\n";
    cout << "Cantidad restante: "
         << inventario[posicion].cantidad << endl;
}

int main() {

    vector<Producto> inventario;

    int opcion;

    do {

        mostrarMenu();
        cin >> opcion;

        switch (opcion) {

            case 1:
                agregarProducto(inventario);
                break;

            case 2:
                listarProductos(inventario);
                break;

            case 3:
                actualizarCantidad(inventario);
                break;

            case 4:
                reporteBajoInventario(inventario);
                break;

            case 5:
                simularVenta(inventario);
                break;

            case 6:
                cout << "\nSaliendo del sistema...\n";
                break;

            default:
                cout << "\nOpcion invalida.\n";
        }

    } while (opcion != 6);

    return 0;
}
