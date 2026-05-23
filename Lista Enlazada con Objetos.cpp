#include <iostream>
#include <string>

using namespace std;

class Alumno {

private:

    string nombres;
    string apellidos;
    string carnet;
    string email;
    string telefono;
    float notas[5];

public:

    Alumno() {

        nombres = "";
        apellidos = "";
        carnet = "";
        email = "";
        telefono = "";

        for (int i = 0; i < 5; i++) {
            notas[i] = 0;
        }
    }

    void ingresarDatos() {

        cin.ignore();

        cout << "\n===== INGRESO DE ALUMNO =====" << endl;

        cout << "Ingrese nombres: ";
        getline(cin, nombres);

        cout << "Ingrese apellidos: ";
        getline(cin, apellidos);

        cout << "Ingrese carnet: ";
        getline(cin, carnet);

        cout << "Ingrese email: ";
        getline(cin, email);

        cout << "Ingrese telefono: ";
        getline(cin, telefono);

        for (int i = 0; i < 5; i++) {

            do {

                cout << "Ingrese nota " << (i + 1) << " (0 - 10): ";
                cin >> notas[i];

            } while (notas[i] < 0 || notas[i] > 10);
        }
    }

    float calcularPromedio() {

        float suma = 0;

        for (int i = 0; i < 5; i++) {
            suma += notas[i];
        }

        return suma / 5;
    }

    void mostrarDatos() {

        cout << "\n==============================" << endl;
        cout << "Nombres   : " << nombres << endl;
        cout << "Apellidos : " << apellidos << endl;
        cout << "Carnet    : " << carnet << endl;
        cout << "Email     : " << email << endl;
        cout << "Telefono  : " << telefono << endl;

        cout << "Notas     : ";

        for (int i = 0; i < 5; i++) {
            cout << notas[i] << " ";
        }

        cout << endl;

        cout << "Promedio  : " << calcularPromedio() << endl;
    }
};

class Nodo {

public:

    Alumno alumno;
    Nodo* siguiente;

    Nodo(const Alumno& a) {

        alumno = a;
        siguiente = NULL;
    }
};

class ListaEnlazada {

private:

    Nodo* cabeza;

public:

    ListaEnlazada() {
        cabeza = NULL;
    }

    void insertar(const Alumno& alumno) {

        Nodo* nuevo = new Nodo(alumno);

        if (cabeza == NULL) {

            cabeza = nuevo;

        } else {

            Nodo* aux = cabeza;

            while (aux->siguiente != NULL) {
                aux = aux->siguiente;
            }

            aux->siguiente = nuevo;
        }

        cout << "Alumno agregado correctamente." << endl;
    }

    void mostrarLista() {

        if (cabeza == NULL) {

            cout << "\nLa lista esta vacia." << endl;
            return;
        }

        Nodo* aux = cabeza;

        cout << "\n===== LISTA DE ALUMNOS =====" << endl;

        while (aux != NULL) {

            aux->alumno.mostrarDatos();

            aux = aux->siguiente;
        }
    }

    ~ListaEnlazada() {

        Nodo* aux;

        while (cabeza != NULL) {

            aux = cabeza;

            cabeza = cabeza->siguiente;

            delete aux;
        }
    }
};

int main() {

    ListaEnlazada lista;

    char opcion;

    do {

        Alumno alumno;

        alumno.ingresarDatos();

        lista.insertar(alumno);

        cout << "\nDesea agregar otro alumno? (s/n): ";
        cin >> opcion;

    } while (opcion == 's' || opcion == 'S');

    lista.mostrarLista();

    return 0;
}
