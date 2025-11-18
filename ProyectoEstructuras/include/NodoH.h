#ifndef NODOH_H
#define NODOH_H

class NodoH {
private:
    char simbolo_;
    int  frecuencia_;

public:

    NodoH();
    NodoH(char s, int f);

    char getSimbolo() const;
    void setSimbolo(char s);

    int  getFrecuencia() const;
    void setFrecuencia(int f);

    bool esInterno() const;
};

#endif // NODOH_H
