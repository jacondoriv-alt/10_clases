
#include <iostream>
#include <iomanip>
#include <limits>

using namespace std;

class Reloj {
private:
    int horas, minutos, segundos;
    int bateria;

    // Convierte la hora actual a segundos.
    int aSegundos() {
        return horas * 3600 + minutos * 60 + segundos;
    }

    // Convierte segundos a una hora de 24 horas.
    void desdeSegundos(int total) {
        horas = total / 3600;
        minutos = (total % 3600) / 60;
        segundos = total % 60;
    }

public:

    // Constructor
    Reloj(int h, int m, int s, int b) {

        if (h < 0 || h > 23 ||
            m < 0 || m > 59 ||
            s < 0 || s > 59 ||
            b < 0 || b > 100) {

            horas = 0;
            minutos = 0;
            segundos = 0;
            bateria = 0;

        } else {
            horas = h;
            minutos = m;
            segundos = s;
            bateria = b;
        }
    }

    // Ajustar la hora
    bool ajustarHora(int h, int m, int s) {

        if (h < 0 || h > 23 ||
            m < 0 || m > 59 ||
            s < 0 || s > 59) {
            return false;
        }

        horas = h;
        minutos = m;
        segundos = s;

        return true;
    }

    // Getters
    int getHoras() {
        return horas;
    }

    int getMinutos() {
        return minutos;
    }

    int getSegundos() {
        return segundos;
    }

    int getBateria() {
        return bateria;
    }

    // Avanzar un segundo y consumir una unidad de bateria
    void tic_tac() {

        if (bateria == 0) {
            return;
        }

        bateria--;

        segundos++;

        if (segundos == 60) {
            segundos = 0;
            minutos++;
        }

        if (minutos == 60) {
            minutos = 0;
            horas++;
        }

        if (horas == 24) {
            horas = 0;
        }
    }

    // Adelantar la hora
    void avanza(int h, int m, int s) {

        if (h < 0 || m < 0 || s < 0) {
            return;
        }

        long long incremento =
            (long long)h * 3600 +
            (long long)m * 60 + s;

        long long total = aSegundos() + incremento;

        desdeSegundos(total % 86400);
    }

    // Atrasar la hora
    void atrasa(int h, int m, int s) {

        if (h < 0 || m < 0 || s < 0) {
            return;
        }

        long long decremento =
            (long long)h * 3600 +
            (long long)m * 60 + s;

        long long total = aSegundos() - decremento;

        // Evitar resultados negativos.
        total = ((total % 86400) + 86400) % 86400;

        desdeSegundos(total);
    }

    // Comprobar si el reloj esta parado
    bool estaParado() {
        return bateria == 0;
    }

    // Recargar bateria
    void recargaBateria(int b) {

        if (b <= 0) {
            return;
        }

        if (bateria + b > 100) {
            return;
        }

        bateria += b;
    }

    // Mostrar hora en formato de 12 horas
    void horaFormato12h() {

        int h = horas;
        string periodo;

        if (h >= 12) {
            periodo = "PM";
        } else {
            periodo = "AM";
        }

        if (h == 0) {
            h = 12;
        } else if (h > 12) {
            h -= 12;
        }

        cout << setfill('0')
             << setw(2) << h << ":"
             << setw(2) << minutos << ":"
             << setw(2) << segundos
             << " " << periodo << endl;

        cout << setfill(' ');
    }

    // Mostrar hora en formato de 24 horas
    void horaFormato24h() {

        cout << setfill('0')
             << setw(2) << horas << ":"
             << setw(2) << minutos << ":"
             << setw(2) << segundos
             << endl;

        cout << setfill(' ');
    }
};


// Funcion para leer enteros sin provocar errores de entrada.
int leerEntero(string mensaje) {

    int valor;

    while (true) {

        cout << mensaje;

        if (cin >> valor) {
            return valor;
        }

        cout << "Entrada invalida. Ingrese un numero entero.\n";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}


// Programa principal
int main() {

    // Crear reloj con hora 00:00:00 y bateria al 100%.
    Reloj reloj(0, 0, 0, 100);

    int opcion;

    do {

        cout << "\n========== RELOJ DIGITAL ==========\n";
        cout << "1. Consultar hora (formato 12h)\n";
        cout << "2. Consultar hora (formato 24h)\n";
        cout << "3. Ajustar hora\n";
        cout << "4. Avanzar un segundo\n";
        cout << "5. Adelantar hora manualmente\n";
        cout << "6. Atrasar hora manualmente\n";
        cout << "7. Recargar bateria\n";
        cout << "8. Consultar bateria\n";
        cout << "9. Salir\n";
        cout << "===================================\n";

        opcion = leerEntero("Seleccione una opcion: ");

        switch (opcion) {

            case 1:
                cout << "\nHora actual (12 horas): ";
                reloj.horaFormato12h();
                break;

            case 2:
                cout << "\nHora actual (24 horas): ";
                reloj.horaFormato24h();
                break;

            case 3: {

                int h, m, s;

                cout << "\n--- AJUSTAR HORA ---\n";

                h = leerEntero("Horas (0-23): ");
                m = leerEntero("Minutos (0-59): ");
                s = leerEntero("Segundos (0-59): ");

                if (reloj.ajustarHora(h, m, s)) {
                    cout << "Hora actualizada correctamente.\n";
                } else {
                    cout << "Error: hora fuera de rango.\n";
                }

                break;
            }

            case 4:

                if (reloj.estaParado()) {
                    cout << "El reloj esta sin bateria.\n";
                } else {
                    reloj.tic_tac();

                    cout << "El reloj avanzo un segundo.\n";
                    cout << "Hora actual: ";
                    reloj.horaFormato24h();

                    cout << "Bateria restante: "
                         << reloj.getBateria() << "%\n";
                }

                break;

            case 5: {

                int h, m, s;

                cout << "\n--- ADELANTAR HORA ---\n";

                h = leerEntero("Horas: ");
                m = leerEntero("Minutos: ");
                s = leerEntero("Segundos: ");

                if (h < 0 || m < 0 || s < 0) {
                    cout << "Error: no se permiten cantidades negativas.\n";
                } else {
                    reloj.avanza(h, m, s);

                    cout << "Hora adelantada correctamente.\n";
                    cout << "Nueva hora: ";
                    reloj.horaFormato24h();
                }

                break;
            }

            case 6: {

                int h, m, s;

                cout << "\n--- ATRASAR HORA ---\n";

                h = leerEntero("Horas: ");
                m = leerEntero("Minutos: ");
                s = leerEntero("Segundos: ");

                if (h < 0 || m < 0 || s < 0) {
                    cout << "Error: no se permiten cantidades negativas.\n";
                } else {
                    reloj.atrasa(h, m, s);

                    cout << "Hora atrasada correctamente.\n";
                    cout << "Nueva hora: ";
                    reloj.horaFormato24h();
                }

                break;
            }

            case 7: {

                int b;

                cout << "\n--- RECARGAR BATERIA ---\n";

                b = leerEntero("Cantidad a recargar: ");

                if (b <= 0) {
                    cout << "Error: la recarga debe ser mayor que cero.\n";
                }
                else if (reloj.getBateria() + b > 100) {
                    cout << "Error: se supera la capacidad maxima de 100.\n";
                }
                else {
                    reloj.recargaBateria(b);

                    cout << "Bateria recargada correctamente.\n";
                    cout << "Nivel actual: "
                         << reloj.getBateria() << "%\n";
                }

                break;
            }

            case 8:

                cout << "\n--- ESTADO DE LA BATERIA ---\n";

                cout << "Nivel de bateria: "
                     << reloj.getBateria() << "%\n";

                if (reloj.estaParado()) {
                    cout << "Estado: RELOJ PARADO.\n";
                } else {
                    cout << "Estado: FUNCIONANDO.\n";
                }

                break;

            case 9:

                cout << "\nSaliendo del programa...\n";
                break;

            default:

                cout << "Opcion incorrecta. Intente nuevamente.\n";
        }

    } while (opcion != 9);

    return 0;
}

