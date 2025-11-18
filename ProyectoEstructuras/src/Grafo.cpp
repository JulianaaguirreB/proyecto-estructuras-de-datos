#include "Grafo.h"

Grafo::Grafo() {}

void Grafo::InsVertice(int v)
{
    infoVertices.push_back(v);
    int n = infoVertices.size();

    for (auto &row : costos)
        row.push_back(-1);

    costos.push_back(std::vector<int>(n, -1));
    sucesoresList.push_back(std::vector<int>());
    marcas.push_back(false);
}

void Grafo::InsArco(int v1, int v2, int c)
{
    if (v1 < 0 || v2 < 0) return;
    if (v1 >= OrdenGrafo() || v2 >= OrdenGrafo()) return;

    costos[v1][v2] = c;
    costos[v2][v1] = c;

    sucesoresList[v1].push_back(v2);
    sucesoresList[v2].push_back(v1);
}

void Grafo::ElimArco(int v1, int v2)
{
    if (v1 < 0 || v2 < 0) return;
    if (v1 >= OrdenGrafo() || v2 >= OrdenGrafo()) return;

    costos[v1][v2] = -1;
    costos[v2][v1] = -1;
}

void Grafo::ElimVertice(int v)
{

}

void Grafo::MarcarVertice(int v)
{
    if (v >= 0 && v < OrdenGrafo())
        marcas[v] = true;
}

void Grafo::DesmarcarVertice(int v)
{
    if (v >= 0 && v < OrdenGrafo())
        marcas[v] = false;
}

void Grafo::DesmarcarGrafo()
{
    for (int i = 0; i < marcas.size(); i++)
        marcas[i] = false;
}

bool Grafo::MarcadoVertice(int v) const
{
    if (v < 0 || v >= OrdenGrafo()) return false;
    return marcas[v];
}

int Grafo::InfoVertice(int v) const
{
    return infoVertices[v];
}

int Grafo::idVertice(int V) const
{
    for (int i = 0; i < infoVertices.size(); i++)
        if (infoVertices[i] == V)
            return i;
    return -1;
}

int Grafo::OrdenGrafo() const
{
    return infoVertices.size();
}

int Grafo::CostoArco(int v1, int v2) const
{
    if (v1 < 0 || v2 < 0) return -1;
    if (v1 >= OrdenGrafo() || v2 >= OrdenGrafo()) return -1;
    return costos[v1][v2];
}

std::list<int> Grafo::sucesores(int v1) const
{
    std::list<int> out;
    if (v1 < 0 || v1 >= OrdenGrafo()) return out;

    for (int v : sucesoresList[v1])
        out.push_back(v);

    return out;
}

std::list<int> Grafo::getvertices() const
{
    std::list<int> out;
    for (int v : infoVertices)
        out.push_back(v);
    return out;
}
