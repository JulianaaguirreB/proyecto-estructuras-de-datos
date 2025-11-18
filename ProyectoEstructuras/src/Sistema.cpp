#include "Sistema.h"
#include <fstream>
#include <cctype>
#include <string>
#include "Grafo.h"
#include "Ruta.h"
#include <cmath>
#include <iostream>
#include "Huffman.h"
#include "Base.h"

Sistema::Sistema(){
    this->secuencias.clear();
    this->origen_justificaciones=0;
}

void Sistema::crear_sistema() { secuencias.clear(); origen_justificaciones = 0; }
void Sistema::vaciar()        { crear_sistema(); }
size_t Sistema::obtener_numero_de_secuencias() const { return secuencias.size(); }


const std::list<Secuencia>& Sistema::obtener_secuencias() const { return secuencias; }
void Sistema::fijar_secuencias(const std::list<Secuencia>& L) { secuencias = L; }


bool Sistema::existe_descripcion(const std::string& desc) const {
    std::list<Secuencia>::const_iterator it;
    for (it = secuencias.begin(); it != secuencias.end(); ++it)
        if (it->obtenerDescripcion() == desc) return true;
    return false;
}

std::list<std::string> Sistema::obtener_descripciones() const {
    std::list<std::string> r;
    std::list<Secuencia>::const_iterator it;
    for (it = secuencias.begin(); it != secuencias.end(); ++it)
        r.push_back(it->obtenerDescripcion());
    return r;
}


bool Sistema::agregar_secuencia(const Secuencia& s) {
    if (existe_descripcion(s.obtenerDescripcion())) return false;
    secuencias.push_back(s);
    return true;
}

bool Sistema::remover_secuencia(const std::string& desc) {
    if (secuencias.empty()) return false;

    std::list<Secuencia> nueva;
    bool removida = false;
    std::list<Secuencia>::const_iterator it;
    for (it = secuencias.begin(); it != secuencias.end(); ++it)
    {
        if (!removida && it->obtenerDescripcion() == desc) {
            removida = true;
            continue;
        }
        nueva.push_back(*it);
    }

    if (!removida) return false;

    secuencias = nueva;
    return true;
}



bool Sistema::reemplazar_secuencia(const Secuencia& s) {
    remover_secuencia(s.obtenerDescripcion());
    secuencias.push_back(s);
    return true;
}

bool Sistema::obtener_secuencia(const std::string& desc, Secuencia& out) const {
    std::list<Secuencia>::const_iterator it;
    for (it = secuencias.begin(); it != secuencias.end(); ++it) {
        if (it->obtenerDescripcion() == desc) { out = *it; return true; }
    }
    return false;
}


static int bases_sin_guion(const Secuencia& s){
    int h[256];
    s.contar_histograma(h);
    int total = s.obtenerLongitud();
    return total - h[(unsigned char)'-'];
}

std::list<std::string> Sistema::obtener_resumen_para_listar() const {
    std::list<std::string> r;
    std::list<Secuencia>::const_iterator it;
    for (it = secuencias.begin(); it != secuencias.end(); ++it) {
        const std::string& d = it->obtenerDescripcion();
        int len = it->obtenerLongitud();
        if (it->esCompleta())
            r.push_back("Secuencia " + d + " contiene " + std::to_string(len) + " bases.");
        else
            r.push_back("Secuencia " + d + " contiene al menos " + std::to_string(bases_sin_guion(*it)) + " bases.");
    }
    return r;
}


std::list<std::string> Sistema::listar_secuencias() const {
    std::list<std::string> out;
    if (secuencias.empty()) {
        out.push_back("No hay secuencias cargadas en memoria.");
        return out;
    }
    out.push_back("Hay " + std::to_string(secuencias.size()) + " secuencias cargadas en memoria:");
    std::list<std::string> filas = obtener_resumen_para_listar();
    std::list<std::string>::const_iterator it;
    for (it = filas.begin(); it != filas.end(); ++it)
        out.push_back(*it);
    return out;
}

void Sistema::histograma(int out[256]) const {
    for (int i=0;i<256;++i) out[i]=0;

    std::list<Secuencia>::const_iterator it;
    for (it = secuencias.begin(); it != secuencias.end(); ++it) {
        int h[256]; it->contar_histograma(h);
        for (int i=0;i<256;++i) out[i]+=h[i];
    }
}
bool Sistema::histograma_de(const std::string& desc, int out[256]) const {
    for (int i=0;i<256;++i) out[i]=0;
    std::list<Secuencia>::const_iterator it;
    for (it = secuencias.begin(); it != secuencias.end(); ++it) {
        if (it->obtenerDescripcion() == desc) { it->contar_histograma(out); return true; }
    }
    return false;
}
int Sistema::total_apariciones(char simbolo) const {
    int total = 0;

    std::list<Secuencia>::const_iterator it;
    for (it = secuencias.begin(); it != secuencias.end(); ++it)
        total += it->obtener_frecuencia_simbolo(simbolo);
    return total;
}

int Sistema::enmascarar_todas(const std::string& sub) {
    int total = 0;

    std::list<Secuencia>::iterator it;
    for (it = secuencias.begin(); it != secuencias.end(); ++it)
        total += it->enmascararSubsecuencia(sub);
    return total;
}

bool Sistema::cargar_desde_archivo(const std::string& ruta){
    std::ifstream in(ruta.c_str());
    if (!in) return false;
    secuencias.clear();

    std::string line, desc;
    std::list<Base> bases;
    int ancho_detectado = 0;

    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();

        if (!line.empty() && line[0] == '>') {
            if (!desc.empty()) {
                Secuencia s(desc, bases, ancho_detectado);
                secuencias.push_back(s);
                desc.clear();
                bases.clear();
                ancho_detectado = 0;
            }
            desc = line.substr(1);
        } else {
            int sin_esp = 0;
            for (size_t i = 0; i < line.size(); ++i) {
                unsigned char uc = (unsigned char)line[i];
                if (std::isspace(uc)) continue;
                ++sin_esp;
                char c = (char)std::toupper(uc);
                bases.push_back(Base(c));
            }
            if (ancho_detectado == 0 && sin_esp > 0) ancho_detectado = sin_esp;
        }
    }


    if (!desc.empty()) {
        Secuencia s(desc, bases, ancho_detectado);
        secuencias.push_back(s);
    }

    return true;
}

bool Sistema::guardar_en(const std::string& ruta) const {
    std::ofstream out(ruta.c_str());
    if (!out) return false;

    std::list<Secuencia>::const_iterator it;
    for (it = secuencias.begin(); it != secuencias.end(); ++it)
        out << it->aFasta();
    return true;
}


//============================ COMPONENTE 2 ===============================================


void Sistema::histograma_global(unsigned long long out[256]) const {
    for (int i=0;i<256;++i) out[i] = 0ULL;
    std::list<Secuencia>::const_iterator it;
    for (it = secuencias.begin(); it != secuencias.end(); ++it)
    {
        int h[256];
        it->contar_histograma(h);
        for (int i=0;i<256;++i) out[i] += (unsigned long long)h[i];
    }
}


unsigned int Sistema::recolectar_simbolos(const unsigned long long h[256],unsigned char simbolos[256]) const {
    unsigned int n = 0;
    for (int i=0;i<256;++i)
        if (h[i] > 0ULL) simbolos[n++] = (unsigned char)i;
    return n;
}


void Sistema::empaquetar_bits(const std::string& bits, std::string& bytes_out){
    bytes_out.clear();
    bytes_out.reserve( (bits.size()+7)/8 );
    unsigned char acc = 0;
    int nb = 0;
    for (size_t i=0;i<bits.size(); ++i){
        acc <<= 1;
        if (bits[i] == '1') acc |= 1;
        if (++nb == 8){
            bytes_out.push_back((char)acc);
            acc = 0; nb = 0;
        }
    }
    if (nb > 0){
        acc <<= (8 - nb);               // relleno a la izquierda
        bytes_out.push_back((char)acc);
    }
}

std::string Sistema::desempaquetar_bits(const std::string& bytes, unsigned long long nbits){
    std::string bits;
    bits.reserve( (size_t)nbits );
    unsigned long long count = 0;
    for (size_t i=0; i<bytes.size() && count<nbits; ++i){
        unsigned char b = (unsigned char)bytes[i];
        for (int k=7; k>=0 && count<nbits; --k, ++count){
            bits.push_back( ((b>>k)&1) ? '1' : '0' );
        }
    }
    return bits;
}

// =================== Helpers: E/S binaria ===================

bool Sistema::w_u8 (std::ostream& os, unsigned char v){ os.put((char)v); return (bool)os; }
bool Sistema::r_u8 (std::istream& is, unsigned char& v){ int c=is.get(); if(c==EOF) return false; v=(unsigned char)c; return true; }

bool Sistema::w_u32(std::ostream& os, unsigned int v){ return (bool)os.write((const char*)&v, sizeof(v)); }
bool Sistema::r_u32(std::istream& is, unsigned int& v){ return (bool)is.read((char*)&v, sizeof(v)); }

bool Sistema::w_u64(std::ostream& os, unsigned long long v){ return (bool)os.write((const char*)&v, sizeof(v)); }
bool Sistema::r_u64(std::istream& is, unsigned long long& v){ return (bool)is.read((char*)&v, sizeof(v)); }

bool Sistema::w_str(std::ostream& os, const std::string& s){
     if (!w_u32(os, (unsigned int)s.size())) return false;
    return (bool)os.write(s.data(), (long long)s.size());
}

bool Sistema::r_str(std::istream& is, std::string& s){
    unsigned int L = 0;
    if (!r_u32(is, L)) return false;
    s.resize(L);
    return (bool)is.read(&s[0], L);
}

bool Sistema::codificar_fabin(const std::string& ruta) const {
    if (obtener_numero_de_secuencias() == 0) return false;

    std::ofstream os(ruta.c_str(), std::ios::binary);
    if (!os) return false;

    os.write("FAB1", 4);

    unsigned long long H[256]; histograma_global(H);
    int freq[256];
    for (int i = 0; i < 256; ++i)
        freq[i] = (H[i] > 0x7fffffffULL) ? 0x7fffffff : (int)H[i];

    Huffman hf;
    hf.construir(freq);
    hf.generarTablaCodigos();

    unsigned char alfa[256];
    unsigned int n = recolectar_simbolos(H, alfa);
    if (!w_u32(os, n)) return false;
    for (unsigned int i = 0; i < n; ++i) {
        if (!w_u8 (os, alfa[i])) return false;
        if (!w_u64(os, H[alfa[i]])) return false;
    }

    if (!w_u32(os, (unsigned int)secuencias.size())) return false;

    for (std::list<Secuencia>::const_iterator it = secuencias.begin(); it != secuencias.end(); ++it) {
        const Secuencia& S = *it;

        const std::string& desc = S.obtenerDescripcion();
        const unsigned int len  = (unsigned int)S.obtenerLongitud();
        const unsigned int ancho = (unsigned int)S.obtenerJustificacion();
        const unsigned char just = 0;

        std::string texto = S.comoString();
        for (int i = 0; i < (int)texto.size(); ++i)
            texto[i] = (char)std::toupper((unsigned char)texto[i]);
        if ((unsigned int)texto.size() > len) texto.resize(len);

        if (!w_str(os, desc)) return false;
        if (!w_u32(os, ancho)) return false;
        if (!w_u8 (os,  just)) return false;
        if (!w_u32(os, len))   return false;

        const std::string bits = hf.codificar(texto);
        std::string bytes; empaquetar_bits(bits, bytes);

        if (!w_u64(os, (unsigned long long)bits.size()))  return false;
        if (!w_u64(os, (unsigned long long)bytes.size())) return false;
        if (!os.write(bytes.data(), bytes.size())) return false;
    }

    return true;
}


bool Sistema::decodificar_fabin(const std::string& ruta_entrada){
    std::ifstream is(ruta_entrada.c_str(), std::ios::binary);
    if (!is) return false;

    char magic[4];
    is.read(magic, 4);
    if (is.gcount()!=4 || std::string(magic,4)!="FAB1") return false;


    unsigned int n = 0;
    if (!r_u32(is, n)) return false;
    unsigned long long H[256];
    for (int i=0;i<256;++i) H[i]=0ULL;

    for (unsigned int i=0; i<n; ++i){
        unsigned char c=0; unsigned long long f=0;
        if (!r_u8(is, c))  return false;
        if (!r_u64(is, f)) return false;
        H[c] = f;
    }

    int freq[256];
    for (int i=0;i<256;++i)
        freq[i] = (H[i] > 0x7fffffffULL) ? 0x7fffffff : (int)H[i];

    Huffman hf;
    hf.construir(freq);
    hf.generarTablaCodigos();

    unsigned int ns = 0; if (!r_u32(is, ns)) return false;

    this->vaciar();

    for (unsigned int i=0; i<ns; ++i){
        std::string nombre;
        unsigned int ancho=0, len=0;
        unsigned char just=0;
        unsigned long long nbits=0, nbytes=0;

        if (!r_str(is, nombre)) return false;
        if (!r_u32(is, ancho))  return false;
        if (!r_u8 (is, just))   return false;
        if (!r_u32(is, len))    return false;
        if (!r_u64(is, nbits))  return false;
        if (!r_u64(is, nbytes)) return false;

       std::string bytes(nbytes, '\0');
       if (!is.read(&bytes[0], nbytes)) return false;

        const std::string bits  = desempaquetar_bits(bytes, nbits);
        std::string texto       = hf.decodificar(bits);
        if (texto.size() > len) texto.resize(len);

        std::list<Base> bases;
        for (size_t k=0; k<texto.size(); ++k) bases.push_back(Base(texto[k]));

        Secuencia s(nombre, bases, (int)ancho);
        this->agregar_secuencia(s);
    }

    return (bool)is;
}



// =====================COMPONENTE 3: GRAFOS Y DIJKSTRA =============================

static const double ESCALA_COSTO = 1000000.0;
static const double INF = 1e30;

// ------------------ Conversión de coordenadas ------------------

int Sistema::coordAId(int i, int j, int ancho) const {
    return i * ancho + j;
}

void Sistema::idACoord(int id, int ancho, int& i, int& j) const {
    i = id / ancho;
    j = id % ancho;
}

int Sistema::asciiBase(const std::string& texto, int k) const {
    if (k < 0 || k >= (int)texto.size()) return 0;
    return (int)(unsigned char)texto[k];
}

// ------------------ Construcción del grafo ---------------------

Grafo Sistema::construirGrafoDesdeSecuencia(const Secuencia& s,  int& filas, int& columnas) const
{
    Grafo g;
    std::string texto = s.comoString();
    int len = texto.size();

    columnas = s.obtenerJustificacion();
    if (columnas <= 0) columnas = len > 0 ? len : 1;

    filas = (len + columnas - 1) / columnas;

    for (int k = 0; k < len; k++)
        g.InsVertice(k);

    for (int i = 0; i < filas; i++) {
        for (int j = 0; j < columnas; j++) {

            int id = coordAId(i, j, columnas);
            if (id >= len) continue;

            int a1 = asciiBase(texto, id);

            if (j + 1 < columnas) {
                int id2 = coordAId(i, j + 1, columnas);
                if (id2 < len) {
                    int a2 = asciiBase(texto, id2);
                    int dif = abs(a1 - a2);
                    double c = 1.0 / (1.0 + dif);
                    int cInt = int(c * ESCALA_COSTO + 0.5);
                    g.InsArco(id, id2, cInt);
                }
            }

            if (i + 1 < filas) {
                int id2 = coordAId(i + 1, j, columnas);
                if (id2 < len) {
                    int a2 = asciiBase(texto, id2);
                    int dif = abs(a1 - a2);
                    double c = 1.0 / (1.0 + dif);
                    int cInt = int(c * ESCALA_COSTO + 0.5);
                    g.InsArco(id, id2, cInt);
                }
            }
        }
    }

    return g;
}

// ------------------------- DIJKSTRA -----------------------------

Ruta Sistema::dijkstra(const Grafo& g, int origen, int destino) const
{
    Ruta r;

    int n = g.OrdenGrafo();
    if (n == 0 || origen < 0 || destino < 0 ||
        origen >= n || destino >= n) return r;

    std::vector<double> dist(n, INF);
    std::vector<bool> vis(n, false);
    std::vector<int> prev(n, -1);

    dist[origen] = 0.0;

    for (int k = 0; k < n; k++) {

        int u = -1;
        double best = INF;

        for (int i = 0; i < n; i++)
            if (!vis[i] && dist[i] < best)
                best = dist[i], u = i;

        if (u == -1) break;
        if (u == destino) break;

        vis[u] = true;

        for (int v : g.sucesores(u)) {
            if (vis[v]) continue;
            int cInt = g.CostoArco(u, v);
            if (cInt < 0) continue;

            double alt = dist[u] + cInt;

            if (alt < dist[v]) {
                dist[v] = alt;
                prev[v] = u;
            }
        }
    }

    if (dist[destino] == INF)
        return r;

    std::list<int> cam;
    for (int x = destino; x != -1; x = prev[x])
        cam.push_front(x);

    r.fijarCamino(cam);
    r.fijarCosto(dist[destino] / ESCALA_COSTO);
    return r;
}

// --------------------- RUTA MAS CORTA ---------------------------

bool Sistema::ruta_mas_corta(const std::string& desc, int i, int j, int x, int y) const
{
    // Buscar secuencia por descripción
    std::list<Secuencia>::const_iterator it;
    for (it = secuencias.begin(); it != secuencias.end(); ++it) {
        if (it->obtenerDescripcion() == desc)
            break;
    }

    if (it == secuencias.end()) {
        std::cout << "La secuencia " << desc << " no existe.\n";
        return false;
    }

    const Secuencia& s = *it;
    std::string texto = s.comoString();

    int filas, columnas;
    Grafo g = construirGrafoDesdeSecuencia(s, filas, columnas);

    int idO = coordAId(i, j, columnas);
    int idD = coordAId(x, y, columnas);

    if (idO < 0 || idO >= (int)texto.size() ||
        idD < 0 || idD >= (int)texto.size()) {
        std::cout << "Posiciones invalidas.\n";
        return false;
    }

    Ruta r = dijkstra(g, idO, idD);

    if (r.esVacia()) {
        std::cout << "No existe ruta.\n";
        return false;
    }

    std::cout << "Para la secuencia " << desc
              << ", la ruta mas corta entre la base "
              << texto[idO] << " en [" << i << "," << j << "] y la base "
              << texto[idD] << " en [" << x << "," << y << "] es: ";

    bool first = true;
    std::list<int>::const_iterator itR;
    for (itR = r.obtenerCamino().begin(); itR != r.obtenerCamino().end(); ++itR) {
        int fi, fj;
        idACoord(*itR, columnas, fi, fj);
        if (!first) std::cout << " -> ";
        std::cout << texto[*itR] << " [" << fi << "," << fj << "]";
        first = false;
    }

    std::cout << ". El costo total de la ruta es: "
              << r.obtenerCosto() << ".\n";

    return true;
}


// ------------------------ BASE REMOTA ----------------------------

bool Sistema::base_remota(const std::string& desc, int i, int j) const
{
    // Buscar secuencia por descripción
    std::list<Secuencia>::const_iterator it;
    for (it = secuencias.begin(); it != secuencias.end(); ++it) {
        if (it->obtenerDescripcion() == desc)
            break;
    }

    if (it == secuencias.end()) {
        std::cout << "La secuencia " << desc << " no existe.\n";
        return false;
    }

    const Secuencia& s = *it;
    std::string texto = s.comoString();

    int filas, columnas;
    Grafo g = construirGrafoDesdeSecuencia(s, filas, columnas);

    int idO = coordAId(i, j, columnas);
    if (idO < 0 || idO >= (int)texto.size()) {
        std::cout << "Posicion invalida.\n";
        return false;
    }

    char base = texto[idO];

    double mejorCosto = -1;
    int mejorId = idO;
    Ruta mejorRuta;

    for (int k = 0; k < (int)texto.size(); k++) {
        if (texto[k] != base || k == idO) continue;

        Ruta rk = dijkstra(g, idO, k);

        if (!rk.esVacia() && rk.obtenerCosto() > mejorCosto) {
            mejorCosto = rk.obtenerCosto();
            mejorId = k;
            mejorRuta = rk;
        }
    }

    int a, b;
    idACoord(mejorId, columnas, a, b);

    std::cout << "Para la secuencia " << desc
              << ", la base remota esta ubicada en ["
              << a << "," << b << "], y la ruta es: ";

    std::list<int>::const_iterator itR;
    bool first = true;

    for (itR = mejorRuta.obtenerCamino().begin();
         itR != mejorRuta.obtenerCamino().end();
         ++itR)
    {
        int fi, fj;
        idACoord(*itR, columnas, fi, fj);
        if (!first) std::cout << " -> ";
        std::cout << texto[*itR] << " [" << fi << "," << fj << "]";
        first = false;
    }

    std::cout << ". El costo total de la ruta es: "
              << mejorRuta.obtenerCosto() << ".\n";

    return true;
}
