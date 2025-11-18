#include "Secuencia.h"
#include <string>
#include <list>

Secuencia::Secuencia(){

    this->descripcion="";
    this->bases.clear();
    this->justificacion=0;
}

Secuencia::Secuencia(const std::string& desc, const std::list<Base>& list_bases, int ancho){

    this->descripcion=desc;
    this->bases=list_bases;
    this->justificacion=ancho < 0 ? 0 : ancho;
}

void Secuencia::patch(int pos, int len, char relleno)
{
    if (pos < 0 || len <= 0) return;
    if (pos >= (int)bases.size()) return;

    std::list<Base>::iterator it = bases.begin();
    for (int i = 0; i < pos && it != bases.end(); ++i) ++it;

    int cambiados = 0;
    for (; it != bases.end() && cambiados < len; ++it, ++cambiados)
        it->fijarCodigo(relleno);
}

int Secuencia::obtener_frecuencia_simbolo(char simbolo) const
{
    if (simbolo >= 'a' && simbolo <= 'z') simbolo = (char)(simbolo - ('a' - 'A'));
    int c = 0;
    std::list<Base>::const_iterator it;
    for (it = bases.begin(); it != bases.end(); ++it)
        if (it->obtenerCodigo() == simbolo) ++c;
    return c;
}

void Secuencia::contar_histograma(int out[256]) const
{
    for (int i=0;i<256;++i) out[i]=0;
    for (std::list<Base>::const_iterator it = bases.begin(); it != bases.end(); ++it)
        ++out[(unsigned char)it->obtenerCodigo()];
}

const std::string& Secuencia::obtenerDescripcion() const { return descripcion; }
void Secuencia::fijarDescripcion(const std::string& d) { descripcion = d; }

int Secuencia::obtenerJustificacion() const { return justificacion; }
void Secuencia::fijarJustificacion(int ancho) { justificacion = (ancho < 0 ? 0 : ancho); }

const std::list<Base>& Secuencia::obtener_bases() const { return bases; }
void Secuencia::fijar_bases(const std::list<Base>& lista_bases) { bases = lista_bases; }

int Secuencia::obtenerLongitud() const { return (int)bases.size(); }

bool Secuencia::esCompleta() const {

    std::list<Base>::const_iterator it;

    for (it = bases.begin(); it != bases.end(); ++it)
        if (it->esIndeterminada()) return false;
    return true;
}

int Secuencia::contarSubsecuencia(const std::string& sub) const
{
    if (sub.empty() || sub.size() > bases.size()) return 0;
    std::string texto;
    texto.reserve(bases.size());

    std::list<Base>::const_iterator it;
    for (it = bases.begin(); it != bases.end(); ++it)
        texto.push_back(it->obtenerCodigo());

    int contador = 0;
    for (int i = 0; i + (int)sub.size() <= (int)texto.size(); ) {
        bool ok = true;
        for (int j = 0; j < (int)sub.size(); ++j)
            if (texto[i + j] != sub[j])
            {
                    ok = false; break;
            }
        if (ok)
        {
                ++contador; i += (int)sub.size();
        } else
        {
             ++i;
        }
    }
    return contador;
}

int Secuencia::enmascararSubsecuencia(const std::string& sub)
{
    if (sub.empty() || sub.size() > bases.size()) return 0;

    std::string texto;
    texto.reserve(bases.size());

    std::list<Base>::const_iterator it;
    for (it = bases.begin(); it != bases.end(); ++it)
        texto.push_back(it->obtenerCodigo());

    int contador = 0, i = 0;
    while (i + (int)sub.size() <= (int)texto.size()) {
        bool ok = true;
        for (int j = 0; j < (int)sub.size(); ++j)
            if (texto[i + j] != sub[j]) {
                    ok = false; break;
            }
        if (ok) {
            ++contador;
            std::list<Base>::iterator it = bases.begin();
            std::advance(it, i);
            for (int k = 0; k < (int)sub.size() && it != bases.end(); ++k, ++it)
                it->fijarCodigo('X');
            i += (int)sub.size();
        } else ++i;
    }
    return contador;
}

std::string Secuencia::aFasta() const
{
    std::string salida;
    salida.reserve(64 + bases.size());
    salida += ">" + descripcion + "\n";
    std::string texto = comoString();

    if (justificacion <= 0) {
        salida += texto + "\n";
    } else {
        int p = 0;
        while (p < (int)texto.size()) {
            int len = justificacion;
            if (p + len > (int)texto.size()) len = (int)texto.size() - p;
            salida += texto.substr(p, len) + "\n";
            p += len;
        }
    }
    return salida;
}

std::string Secuencia::comoString() const {
    std::string s;
    s.reserve(bases.size());
    std::list<Base>::const_iterator it;
    for (it = bases.begin(); it != bases.end(); ++it)
        s.push_back(it->obtenerCodigo());
    return s;
}
