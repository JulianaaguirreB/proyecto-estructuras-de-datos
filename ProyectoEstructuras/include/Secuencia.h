#ifndef SECUENCIA_H
#define SECUENCIA_H

#include <string>
#include <list>
#include "Base.h"

class Secuencia {
private:
    std::string   descripcion;
    std::list<Base> bases;
    int justificacion;

public:
    Secuencia();
    Secuencia(const std::string& desc, const std::list<Base>& list_bases, int ancho);

    void patch(int pos, int len, char relleno);

    void contar_histograma(int out[256]) const;
    int  obtener_frecuencia_simbolo(char simbolo) const;

    const std::string& obtenerDescripcion() const;
    void fijarDescripcion(const std::string& d);

    int  obtenerJustificacion() const;
    void fijarJustificacion(int ancho);

    const std::list<Base>& obtener_bases() const;
    void fijar_bases(const std::list<Base>& lista_bases);

    int  obtenerLongitud() const;
    bool esCompleta() const;

    int  contarSubsecuencia(const std::string& sub) const;
    int  enmascararSubsecuencia(const std::string& sub);

    std::string aFasta() const;
    std::string comoString() const;
};

#endif // SECUENCIA_H
