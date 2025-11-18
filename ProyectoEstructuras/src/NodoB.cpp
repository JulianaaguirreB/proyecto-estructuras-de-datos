// Implementación de la plantilla NodoB<T> y
// **instanciación explícita** para T = NodoH.
#include "NodoB.h"
#include "NodoH.h"

template <class T>
NodoB<T>::NodoB(const T& v, NodoB<T>* l, NodoB<T>* r) {
    this->info_=v;
    this->izq_=l;
    this->der_=r;
}

template <class T>
const T& NodoB<T>::getInfo() const { return info_; }

template <class T>
T& NodoB<T>::getInfoRef() { return info_; }

template <class T>
void NodoB<T>::setInfo(const T& v) { info_ = v; }

template <class T>
NodoB<T>* NodoB<T>::getIzq() const { return izq_; }

template <class T>
NodoB<T>* NodoB<T>::getDer() const { return der_; }

template <class T>
void NodoB<T>::setIzq(NodoB<T>* p) { izq_ = p; }

template <class T>
void NodoB<T>::setDer(NodoB<T>* p) { der_ = p; }

template <class T>
bool NodoB<T>::hasIzq() const { return izq_ != 0; }

template <class T>
bool NodoB<T>::hasDer() const { return der_ != 0; }

template class NodoB<NodoH>;

//template class NodoB<int>;
//template class NodoB<char>;
