#include <iostream>
#include <string>
#include <list>
#include <cctype>
#include <sstream>
#include "Sistema.h"
#include "Secuencia.h"

const char ORDEN_HISTO[] = "ACGTURYKMWSBDHVNX-";

int main() {
    Sistema sistema;
    sistema.crear_sistema();


    while (true) {
        std::string cmd;
        if (!(std::cin >> cmd)) break;
        for (size_t i=0;i<cmd.size();++i) cmd[i] = (char)std::tolower((unsigned char)cmd[i]);

        std::string arg;
        std::getline(std::cin, arg);
        if (!arg.empty() && arg[0]==' ') arg.erase(0,1);

        if (cmd == "salir") {
            break;
        }
        else if (cmd == "cargar") {
            if (arg.empty()) { std::cout << "nombre_archivo no se encuentra o no puede leerse.\n"; continue; }
            if (!sistema.cargar_desde_archivo(arg)) {
                std::cout << arg << " no se encuentra o no puede leerse.\n";
                continue;
            }
            size_t n = sistema.obtener_numero_de_secuencias();
            if (n == 0)      std::cout << arg << " no contiene ninguna secuencia.\n";
            else if (n == 1) std::cout << "1 secuencia cargada correctamente desde " << arg << ".\n";
            else             std::cout << n << " secuencias cargadas correctamente desde " << arg << ".\n";
        }
        else if (cmd == "listar_secuencias") {
            std::list<std::string> out = sistema.listar_secuencias();
            for (std::list<std::string>::const_iterator it=out.begin(); it!=out.end(); ++it)
                std::cout << *it << "\n";
        }
        else if (cmd == "histograma") {
            if (arg.empty()) { std::cout << "Secuencia invalida.\n"; continue; }
            int h[256]; bool ok = sistema.histograma_de(arg, h);
            if (!ok){ std::cout << "Secuencia invalida.\n"; continue;}
            else {
                for (const char* p=ORDEN_HISTO; *p; ++p) {
                    unsigned char c = (unsigned char)(*p);
                    std::cout << *p << " : " << h[c] << "\n";
                }
            }
        }
        else if (cmd == "es_subsecuencia") {
            if (sistema.obtener_numero_de_secuencias() == 0) {
                std::cout << "No hay secuencias cargadas en memoria.\n"; continue;
            }
            if (arg.empty()) {
                std::cout << "La subsecuencia dada no existe dentro de las secuencias cargadas en memoria.\n"; continue;
            }
            int total = 0;
            const std::list<Secuencia>& L = sistema.obtener_secuencias();
            for (std::list<Secuencia>::const_iterator it=L.begin(); it!=L.end(); ++it)
                total += it->contarSubsecuencia(arg);
            if (total == 0)
                std::cout << "La subsecuencia dada no existe dentro de las secuencias cargadas en memoria.\n";
            else
                std::cout << "La subsecuencia dada se repite " << total << " veces dentro de las secuencias cargadas en memoria.\n";
        }
        else if (cmd == "enmascarar") {
            if (sistema.obtener_numero_de_secuencias() == 0) {
                std::cout << "No hay secuencias cargadas en memoria.\n"; continue;
            }
            if (arg.empty()) {
                std::cout << "La subsecuencia dada no existe dentro de las secuencias cargadas en memoria, por tanto no se enmascara nada.\n"; continue;
            }
            int s = sistema.enmascarar_todas(arg);
            if (s == 0)
                std::cout << "La subsecuencia dada no existe dentro de las secuencias cargadas en memoria, por tanto no se enmascara nada.\n";
            else
                std::cout << s << " subsecuencias han sido enmascaradas dentro de las secuencias cargadas en memoria.\n";
        }
        else if (cmd == "guardar") {
            if (sistema.obtener_numero_de_secuencias() == 0) {
                std::cout << "No hay secuencias cargadas en memoria.\n"; continue;
            }
            if (arg.empty()) { std::cout << "Error guardando en nombre_archivo.\n"; continue; }
            if (sistema.guardar_en(arg))
                std::cout << "Las secuencias han sido guardadas en " << arg << ".\n";
            else
                std::cout << "Error guardando en " << arg << ".\n";
        }

        // COMPONENTE 2 
        else if (cmd == "codificar") {
            if (sistema.obtener_numero_de_secuencias() == 0) {
                std::cout << "No hay secuencias cargadas en memoria.\n";
                continue;
            }
            if (arg.empty()) {
                std::cout << "Error guardando en nombre_archivo.fabin.\n";
                continue;
            }
            if (sistema.codificar_fabin(arg)) {
                std::cout << "Secuencias codificadas y almacenadas en " << arg << ".\n";
            } else {
                std::cout << "No fue posible codificar y almacenar las secuencias.\n";
            }
        }
        else if (cmd == "decodificar") {
            if (arg.empty()) {
                std::cout << "nombre_archivo.fabin no se encuentra o no puede leerse.\n";
                continue;
            }
            if (sistema.decodificar_fabin(arg)) {
                    std::cout << "Secuencias decodificadas desde " << arg << " y cargadas en memoria.\n";

                size_t n = sistema.obtener_numero_de_secuencias();
                if (n == 0)
                    std::cout << arg << " no contiene ninguna secuencia.\n";
                else if (n == 1)
                    std::cout << "1 secuencia cargada correctamente desde " << arg << ".\n";
                else
                    std::cout << n << " secuencias cargadas correctamente desde " << arg << ".\n";
            } else {
                std::cout << "No fue posible decodificar y cargar las secuencias desde " << arg << ".\n";

            }
        }

        else if (cmd == "ruta_mas_corta") {
                std::istringstream iss(arg);
                std::string desc;
                int i, j, x, y;
                iss >> desc >> i >> j >> x >> y;
                sistema.ruta_mas_corta(desc, i, j, x, y);
        }
        else if (cmd == "base_remota") {
            std::istringstream iss(arg);
            std::string desc;
            int i, j;
            iss >> desc >> i >> j;
            sistema.base_remota(desc, i, j);
        }

        else {
            std::cout << "Comando desconocido.\n";
        }
    }
    return 0;
}
