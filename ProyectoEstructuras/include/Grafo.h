#ifndef GRAFO_H
#define GRAFO_H

#include <vector>
#include <list>

class Grafo
{
private:
    std::vector<int> infoVertices;
    std::vector< std::vector<int> > costos;
    std::vector< std::vector<int> > sucesoresList;
    std::vector<bool> marcas;

public:
    Grafo();

    void InsVertice(int v);
    void InsArco(int v1, int v2, int c);
    void ElimArco(int v1, int v2);
    void ElimVertice(int v);

    void MarcarVertice(int v);
    void DesmarcarVertice(int v);
    void DesmarcarGrafo();
    bool MarcadoVertice(int v) const;

    int InfoVertice(int v) const;
    int idVertice(int V) const;

    int OrdenGrafo() const;

    int CostoArco(int v1, int v2) const;
    std::list<int> sucesores(int v1) const;

    std::list<int> getvertices() const;
};

#endif
