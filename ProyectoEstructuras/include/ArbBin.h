#ifndef ARBBIN_H
#define ARBBIN_H

#include <iostream>
#include "NodoB.h"

template <class T>
class ArbBin {
private:
    NodoB<T>* raiz;

protected:
    explicit ArbBin(NodoB<T>* NodePtr);
    void DestroyTree(NodoB<T>* &p);

    void Preorder (NodoB<T>* p, void (*Visit)(T)) const;
    void Inorder  (NodoB<T>* p, void (*Visit)(T)) const;
    void Posorder (NodoB<T>* p, void (*Visit)(T)) const;

private:
    static NodoB<T>* copiaProfunda(NodoB<T>* p);
    static void imprimirRec(std::ostream& os, NodoB<T>* p,
                            int nivel, int indent, char sep);

public:
    ArbBin();
    ~ArbBin();
    ArbBin(const ArbBin& o);
    ArbBin& operator=(const ArbBin& o);

    bool IsEmpty() const;
    T    GetInfo() const;
    void SetInfo(const T& v);

    ArbBin GetIzqArbBin() const;
    ArbBin GetDerArbBin() const;

    void AgregaIzq(const T& v);
    void AgregaDer(const T& v);

    void CuelgaSubarbolIzq(const ArbBin& sub, bool& ok);
    void CuelgaSubarbolDer(const ArbBin& sub, bool& ok);
    void DescuelgaSubarbolIzq(ArbBin& out, bool& ok);
    void DescuelgaSubarbolDer(ArbBin& out, bool& ok);

    void ImprimirArbBin(std::ostream& os = std::cout,
                        int indent = 2, char sep = ' ') const;

    void PreorderT(void (*Visit)(T)) const;
    void InorderT (void (*Visit)(T)) const;
    void PosorderT(void (*Visit)(T)) const;


    void Preorder() const;
    void Inorder()  const;
    void Posorder() const;

    void DestroyTree();
    void DestroyTree(NodoB<T>*);
};

#endif // ARBBIN_H
