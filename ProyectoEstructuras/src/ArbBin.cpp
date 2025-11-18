#include "ArbBin.h"
#include <cassert>
#include "NodoH.h"

template <class T>
NodoB<T>* ArbBin<T>::copiaProfunda(NodoB<T>* p){
    if(!p) return nullptr;
    NodoB<T>* q = new NodoB<T>(p->getInfo());
    q->setIzq( copiaProfunda(p->getIzq()) );
    q->setDer( copiaProfunda(p->getDer()) );
    return q;
}

template <class T>
void ArbBin<T>::imprimirRec(std::ostream& os, NodoB<T>* p,int nivel, int indent, char sep){
    if(!p) return;
    for(int i=0;i<nivel*indent;++i) os << sep;
    os << p->getInfo() << "\n";
    imprimirRec(os, p->getIzq(), nivel+1, indent, sep);
    imprimirRec(os, p->getDer(), nivel+1, indent, sep);
}

template <class T>
ArbBin<T>::ArbBin(): raiz(nullptr) {}

template <class T>
ArbBin<T>::ArbBin(NodoB<T>* NodePtr): raiz(NodePtr) {}

template <class T>
ArbBin<T>::~ArbBin(){ DestroyTree(); }

template <class T>
ArbBin<T>::ArbBin(const ArbBin& o): raiz(copiaProfunda(o.raiz)) {}

template <class T>
ArbBin<T>& ArbBin<T>::operator=(const ArbBin& o){
    if(this!=&o){
        DestroyTree();
        raiz = copiaProfunda(o.raiz);
    }
    return *this;
}

template <class T>
bool ArbBin<T>::IsEmpty() const { return raiz==nullptr; }

template <class T>
T ArbBin<T>::GetInfo() const { assert(!IsEmpty()); return raiz->getInfo(); }

template <class T>
void ArbBin<T>::SetInfo(const T& v){
    if (IsEmpty()) {
        raiz = new NodoB<T>(v);
    } else {
        raiz->setInfo(v);
    }
}

template <class T>
ArbBin<T> ArbBin<T>::GetIzqArbBin() const {
    return ArbBin<T>(copiaProfunda(raiz?raiz->getIzq():nullptr));
}

template <class T>
ArbBin<T> ArbBin<T>::GetDerArbBin() const {
    return ArbBin<T>(copiaProfunda(raiz?raiz->getDer():nullptr));
}

template <class T>
void ArbBin<T>::AgregaIzq(const T& v){
    if(IsEmpty()) raiz = new NodoB<T>(v);
    else if(!raiz->getIzq()) raiz->setIzq(new NodoB<T>(v));
    else raiz->getIzq()->setInfo(v);
}

template <class T>
void ArbBin<T>::AgregaDer(const T& v){
    if(IsEmpty()) raiz = new NodoB<T>(v);
    else if(!raiz->getDer()) raiz->setDer(new NodoB<T>(v));
    else raiz->getDer()->setInfo(v);
}

template <class T>
void ArbBin<T>::CuelgaSubarbolIzq(const ArbBin& sub, bool& ok){
    ok=false;
    if(IsEmpty()) return;
    if(raiz->getIzq()) return;
    raiz->setIzq( copiaProfunda(sub.raiz) );
    ok=true;
}

template <class T>
void ArbBin<T>::CuelgaSubarbolDer(const ArbBin& sub, bool& ok){
    ok=false;
    if(IsEmpty()) return;
    if(raiz->getDer()) return;
    raiz->setDer( copiaProfunda(sub.raiz) );
    ok=true;
}

template <class T>
void ArbBin<T>::DescuelgaSubarbolIzq(ArbBin& out, bool& ok){
    ok=false;
    if(IsEmpty() || !raiz->getIzq()) return;
    out.DestroyTree();
    out.raiz = copiaProfunda(raiz->getIzq());
    DestroyTree( raiz->getIzq() );
    ok=true;
}

template <class T>
void ArbBin<T>::DescuelgaSubarbolDer(ArbBin& out, bool& ok){
    ok=false;
    if(IsEmpty() || !raiz->getDer()) return;
    out.DestroyTree();
    out.raiz = copiaProfunda(raiz->getDer());
    DestroyTree( raiz->getDer() );
    ok=true;
}


template <class T>
void ArbBin<T>::ImprimirArbBin(std::ostream& os, int indent, char sep) const{
    imprimirRec(os, raiz, 0, indent, sep);
}

template <class T>
void ArbBin<T>::Preorder (NodoB<T>* p, void (*Visit)(T)) const{
    if(!p) return;
    Visit(p->getInfo());
    Preorder(p->getIzq(), Visit);
    Preorder(p->getDer(), Visit);
}

template <class T>
void ArbBin<T>::Inorder  (NodoB<T>* p, void (*Visit)(T)) const{
    if(!p) return;
    Inorder(p->getIzq(), Visit);
    Visit(p->getInfo());
    Inorder(p->getDer(), Visit);
}

template <class T>
void ArbBin<T>::Posorder (NodoB<T>* p, void (*Visit)(T)) const{
    if(!p) return;
    Posorder(p->getIzq(), Visit);
    Posorder(p->getDer(), Visit);
    Visit(p->getInfo());
}

template <class T>
void ArbBin<T>::PreorderT(void (*Visit)(T)) const { Preorder(raiz, Visit); }

template <class T>
void ArbBin<T>::InorderT (void (*Visit)(T)) const { Inorder (raiz, Visit); }

template <class T>
void ArbBin<T>::PosorderT(void (*Visit)(T)) const { Posorder(raiz, Visit); }

template <class T>
void ArbBin<T>::Preorder() const  { Preorder(raiz, [](T x){ std::cout<<x<<' '; }); std::cout<<"\n"; }

template <class T>
void ArbBin<T>::Inorder()  const  { Inorder (raiz, [](T x){ std::cout<<x<<' '; }); std::cout<<"\n"; }

template <class T>
void ArbBin<T>::Posorder() const  { Posorder(raiz, [](T x){ std::cout<<x<<' '; }); std::cout<<"\n"; }

template <class T>
void ArbBin<T>::DestroyTree(NodoB<T>* p) {
    if (!p) return;
    DestroyTree(p->getIzq());   // r-value → entra en esta misma (por valor)
    DestroyTree(p->getDer());
    delete p;
}

template <class T>
void ArbBin<T>::DestroyTree(NodoB<T>* &p) {
    if (!p) return;
    this->DestroyTree(static_cast<NodoB<T>*>(p)); // fuerza sobrecarga por valor
    p = nullptr;
}

template <class T>
void ArbBin<T>::DestroyTree(){
    this->DestroyTree(static_cast<NodoB<T>*>(raiz)); // usa la de valor
    raiz = nullptr;
}

template<>
void ArbBin<NodoH>::imprimirRec(std::ostream& os, NodoB<NodoH>* p,
                                int nivel, int indent, char sep){
    if(!p) return;
    for(int i=0;i<nivel*indent;++i) os << sep;

    const NodoH& info = p->getInfo();
    if (info.esInterno()) {
        os << "{•, f=" << info.getFrecuencia() << "}\n";
    } else {
        os << "{'" << info.getSimbolo() << "', f=" << info.getFrecuencia() << "}\n";
    }

    imprimirRec(os, p->getIzq(), nivel+1, indent, sep);
    imprimirRec(os, p->getDer(), nivel+1, indent, sep);
}

template<>
void ArbBin<NodoH>::Preorder() const {
    Preorder(raiz, [](NodoH x){
        if (x.esInterno()) std::cout << "{•, f=" << x.getFrecuencia() << "} ";
        else               std::cout << "{'" << x.getSimbolo() << "', f=" << x.getFrecuencia() << "} ";
    });
    std::cout << "\n";
}

template<>
void ArbBin<NodoH>::Inorder() const {
    Inorder(raiz, [](NodoH x){
        if (x.esInterno()) std::cout << "{•, f=" << x.getFrecuencia() << "} ";
        else               std::cout << "{'" << x.getSimbolo() << "', f=" << x.getFrecuencia() << "} ";
    });
    std::cout << "\n";
}

template<>
void ArbBin<NodoH>::Posorder() const {
    Posorder(raiz, [](NodoH x){
        if (x.esInterno()) std::cout << "{•, f=" << x.getFrecuencia() << "} ";
        else               std::cout << "{'" << x.getSimbolo() << "', f=" << x.getFrecuencia() << "} ";
    });
    std::cout << "\n";
}

/*template class ArbBin<char>;
template class ArbBin<int>;*/
template class ArbBin<NodoH>;

