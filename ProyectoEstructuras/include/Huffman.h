#ifndef HUFFMAN_H
#define HUFFMAN_H

#include <list>
#include <string>
#include <iostream>
#include "NodoH.h"
#include "ArbBin.h"

class Huffman {
private:
    ArbBin<NodoH> arbol;
    std::string   tablaCodigos[256];

    void limpiarArbol();
    void limpiarTabla();
    void construirBosque(const int freq[256], std::list<ArbBin<NodoH> >& bosque) const;
    void extraerDosMinimos(std::list<ArbBin<NodoH> >& bosque, ArbBin<NodoH>& A, ArbBin<NodoH>& B) const;
    void generarCodigosRec(const ArbBin<NodoH>& sub, const std::string& prefijo);

public:

    Huffman();
    ~Huffman();
    Huffman(const Huffman& o);
    Huffman& operator=(const Huffman& o);

    void construir(const int freq[256]);
    void generarTablaCodigos();

    std::string codificar(const std::string& texto) const;
    std::string decodificar(const std::string& bits) const;

    bool contieneSimbolo(unsigned char c) const;
    const std::string& obtenerCodigo(unsigned char c) const;
    bool arbolVacio() const;
    int  obtenerAltura() const;

    void imprimirTablaCodigos() const;
    void imprimirArbol(int indent=2, char sep=' ') const;
    void limpiar();

    const ArbBin<NodoH>& obtenerArbol() const { return arbol; }
};

#endif // HUFFMAN_H
