#include "Huffman.h"
#include <list>
#include <string>
#include <iostream>
Huffman::Huffman() { limpiarTabla(); }
Huffman::~Huffman() { limpiarArbol(); }

Huffman::Huffman(const Huffman& o) : arbol(o.obtenerArbol()) {
    for (int i=0;i<256;++i) tablaCodigos[i] = o.tablaCodigos[i];
}
Huffman& Huffman::operator=(const Huffman& o){
    if (this != &o){
        limpiarArbol();
        arbol = o.obtenerArbol();
        for (int i=0;i<256;++i) tablaCodigos[i] = o.tablaCodigos[i];
    }
    return *this;
}

void Huffman::limpiarArbol(){ arbol = ArbBin<NodoH>(); }
void Huffman::limpiarTabla(){ for (int i=0;i<256;++i) tablaCodigos[i].clear(); }
void Huffman::limpiar(){ limpiarArbol(); limpiarTabla(); }

void Huffman::construirBosque(const int freq[256], std::list<ArbBin<NodoH> >& bosque) const {
    bosque.clear();
    for (int i=0;i<256;++i){
        if (freq[i] > 0){
            ArbBin<NodoH> hoja;
            hoja.AgregaIzq(NodoH((char)i, freq[i]));
            bosque.push_back(hoja);
        }
    }
}

void Huffman::extraerDosMinimos(std::list<ArbBin<NodoH> >& bosque, ArbBin<NodoH>& A, ArbBin<NodoH>& B) const
{
    if (bosque.empty()) {
        A = ArbBin<NodoH>();
        B = ArbBin<NodoH>();
        return;
    }
    if (bosque.size() == 1) {
        A = bosque.front();
        bosque.pop_front();
        B = ArbBin<NodoH>();
        return;
    }

    std::list<ArbBin<NodoH> >::iterator it1 = bosque.begin();
    std::list<ArbBin<NodoH> >::iterator it2 = it1;
    ++it2;

    if (it2->GetInfo().getFrecuencia() < it1->GetInfo().getFrecuencia()) {
        std::list<ArbBin<NodoH> >::iterator tmp = it1;
        it1 = it2;
        it2 = tmp;
    }

    std::list<ArbBin<NodoH> >::iterator m1 = it1;
    std::list<ArbBin<NodoH> >::iterator m2 = it2;

    std::list<ArbBin<NodoH> >::iterator it = it2;
    ++it;
    for (; it != bosque.end(); ++it) {
        int f = it->GetInfo().getFrecuencia();
        if (f < m1->GetInfo().getFrecuencia()) {
            m2 = m1;
            m1 = it;
        } else if (f < m2->GetInfo().getFrecuencia()) {
            m2 = it;
        }
    }

    A = *m1;
    B = *m2;

    std::list<ArbBin<NodoH> > nueva;
    std::list<ArbBin<NodoH> >::iterator jt;
    for (jt = bosque.begin(); jt != bosque.end(); ++jt) {
        if (jt == m1 || jt == m2) continue;
        nueva.push_back(*jt);
    }
    bosque = nueva;
}


void Huffman::construir(const int freq[256]){
    limpiar();

    std::list<ArbBin<NodoH> > bosque;
    construirBosque(freq, bosque);

    if (bosque.empty()) { arbol = ArbBin<NodoH>(); return; }

    while (bosque.size() > 1){
        ArbBin<NodoH> A, B;
        extraerDosMinimos(bosque, A, B);

        int fsum = A.GetInfo().getFrecuencia()
                 + (B.IsEmpty() ? 0 : B.GetInfo().getFrecuencia());
        NodoH raiz('\0', fsum);

        ArbBin<NodoH> nuevo;
        nuevo.AgregaIzq(raiz);

        bool ok;
        nuevo.CuelgaSubarbolIzq(A, ok);
        nuevo.CuelgaSubarbolDer(B, ok);

        bosque.push_back(nuevo);
    }
    arbol = bosque.front();
}

void Huffman::generarCodigosRec(const ArbBin<NodoH>& sub, const std::string& prefijo){
    if (sub.IsEmpty()) return;

    NodoH info = sub.GetInfo();
    if (!info.esInterno()) {
        tablaCodigos[(unsigned char)info.getSimbolo()] = (prefijo.empty() ? "0" : prefijo);
        return;
    }
    generarCodigosRec(sub.GetIzqArbBin(), prefijo + "0");
    generarCodigosRec(sub.GetDerArbBin(), prefijo + "1");
}

void Huffman::generarTablaCodigos(){
    limpiarTabla();
    if (arbol.IsEmpty()) return;
    generarCodigosRec(arbol, "");
}


std::string Huffman::codificar(const std::string& texto) const {
    std::string bits; bits.reserve(texto.size()*2);
    for (size_t i=0;i<texto.size();++i) {
        unsigned char c = (unsigned char)texto[i];
        const std::string& code = tablaCodigos[c];
        if (!code.empty()) bits += code;
    }
    return bits;
}

std::string Huffman::decodificar(const std::string& bits) const {
    std::string salida;
    if (arbol.IsEmpty() || bits.empty()) return salida;

    ArbBin<NodoH> sub = arbol;
    for (size_t i=0;i<bits.size();++i){
        char b = bits[i];
        if      (b=='0') sub = sub.GetIzqArbBin();
        else if (b=='1') sub = sub.GetDerArbBin();
        else continue;

        if (sub.IsEmpty()) break;

        NodoH info = sub.GetInfo();
        if (!info.esInterno()){
            salida.push_back(info.getSimbolo());
            sub = arbol;
        }
    }
    return salida;
}

bool Huffman::contieneSimbolo(unsigned char c) const {
    return !tablaCodigos[c].empty();
}
const std::string& Huffman::obtenerCodigo(unsigned char c) const {
    return tablaCodigos[c];
}
bool Huffman::arbolVacio() const { return arbol.IsEmpty(); }

static int altura_rec(const ArbBin<NodoH>& t){
    if (t.IsEmpty()) return 0;
    int ai = altura_rec(t.GetIzqArbBin());
    int ad = altura_rec(t.GetDerArbBin());
    return 1 + (ai > ad ? ai : ad);
}
int Huffman::obtenerAltura() const { return altura_rec(arbol); }

void Huffman::imprimirTablaCodigos() const {
    for (int i=0;i<256;++i)
        if (!tablaCodigos[i].empty())
            std::cout << (char)i << " : " << tablaCodigos[i] << "\n";
}

static void imprimir_arbol_rec(const ArbBin<NodoH>& sub, int nivel, int indent, char sep){
    if (sub.IsEmpty()) return;
    imprimir_arbol_rec(sub.GetDerArbBin(), nivel+1, indent, sep);
    for (int i=0;i<nivel*indent;++i) std::cout << sep;
    NodoH info = sub.GetInfo();
    if (info.esInterno()) std::cout << "(" << info.getFrecuencia() << ")\n";
    else                  std::cout << info.getSimbolo() << ":" << info.getFrecuencia() << "\n";
    imprimir_arbol_rec(sub.GetIzqArbBin(), nivel+1, indent, sep);
}
void Huffman::imprimirArbol(int indent, char sep) const {
    imprimir_arbol_rec(arbol, 0, indent, sep);
}
