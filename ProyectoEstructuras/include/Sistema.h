#ifndef SISTEMA_H
#define SISTEMA_H

#include <list>
#include <string>
#include "Secuencia.h"
#include "Huffman.h"
#include "Grafo.h"
#include "Ruta.h"
class Sistema {
private:
    std::list<Secuencia> secuencias;
    int origen_justificaciones;

    /*std::list<Secuencia>::iterator it_de(const std::string& desc);
    std::list<Secuencia>::const_iterator it_de(const std::string& desc) const;*/

     void histograma_global(unsigned long long out[256]) const;
    unsigned int recolectar_simbolos(const unsigned long long h[256],
                                     unsigned char simbolos[256]) const;

    static void empaquetar_bits(const std::string& bits, std::string& bytes_out);
    static std::string desempaquetar_bits(const std::string& bytes, unsigned long long nbits);

    static bool w_u8 (std::ostream& os, unsigned char v);
    static bool r_u8 (std::istream& is, unsigned char& v);
    static bool w_u32(std::ostream& os, unsigned int v);
    static bool r_u32(std::istream& is, unsigned int& v);
    static bool w_u64(std::ostream& os, unsigned long long v);
    static bool r_u64(std::istream& is, unsigned long long& v);
    static bool w_str(std::ostream& os, const std::string& s);
    static bool r_str(std::istream& is, std::string& s);

    Grafo construirGrafoDesdeSecuencia(const Secuencia& s, int& filas, int& columnas) const;
    int coordAId(int i, int j, int ancho) const;
    void idACoord(int id, int ancho, int& i, int& j) const;
    int asciiBase(const std::string& texto, int k) const;
    Ruta dijkstra(const Grafo& g, int origen, int destino) const;
public:

    Sistema();
    Sistema(const Sistema& o) = default;

    void   crear_sistema();
    void   vaciar();
    size_t obtener_numero_de_secuencias() const;

    const std::list<Secuencia>& obtener_secuencias() const;
    void   fijar_secuencias(const std::list<Secuencia>& L);

    bool   existe_descripcion(const std::string& desc) const;
    std::list<std::string> obtener_descripciones() const;

    bool agregar_secuencia(const Secuencia& s);
    bool remover_secuencia(const std::string& desc);
    bool reemplazar_secuencia(const Secuencia& s);
    bool obtener_secuencia(const std::string& desc, Secuencia& out) const;

    std::list<std::string> obtener_resumen_para_listar() const;
    std::list<std::string> listar_secuencias() const;

    void  histograma(int out[256]) const;
    bool  histograma_de(const std::string& desc, int out[256]) const;
    int   total_apariciones(char simbolo) const;

    int   enmascarar_todas(const std::string& sub);

    bool  cargar_desde_archivo(const std::string& ruta);
    bool  guardar_en(const std::string& ruta) const;


    bool codificar_fabin(const std::string& ruta_salida) const;
    bool decodificar_fabin(const std::string& ruta_entrada);

        // ======= Componente 3: comandos ruta_mas_corta y base_remota =======

    bool ruta_mas_corta(const std::string& desc, int i, int j, int x, int y) const;

    bool base_remota(const std::string& desc, int i, int j) const;

};

#endif // SISTEMA_H
