#ifndef RUTA_H
#define RUTA_H

#include <list>

class Ruta {
private:
    std::list<int> camino;
    double costo;

public:
    Ruta();

    void fijarCamino(const std::list<int>& c);
    void fijarCosto(double k);

    const std::list<int>& obtenerCamino() const;
    double obtenerCosto() const;

    bool esVacia() const;
};

#endif
