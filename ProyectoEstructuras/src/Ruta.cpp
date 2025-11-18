#include "Ruta.h"

Ruta::Ruta() : costo(0.0)
{
}

void Ruta::fijarCamino(const std::list<int>& c)
{
    camino = c;
}

void Ruta::fijarCosto(double k)
{
    costo = k;
}

const std::list<int>& Ruta::obtenerCamino() const
{
    return camino;
}

double Ruta::obtenerCosto() const
{
    return costo;
}

bool Ruta::esVacia() const
{
    return camino.empty();
}
