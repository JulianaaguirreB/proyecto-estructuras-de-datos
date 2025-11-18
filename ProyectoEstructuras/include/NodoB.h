#ifndef NODOB_H
#define NODOB_H

template <class T>
class NodoB {
private:
    T            info_;
    NodoB<T>*    izq_;
    NodoB<T>*    der_;

public:
    explicit NodoB(const T& v, NodoB<T>* l = 0, NodoB<T>* r = 0);

    const T& getInfo() const;
    T&       getInfoRef();
    void     setInfo(const T& v);

    NodoB<T>* getIzq() const;
    NodoB<T>* getDer() const;
    void      setIzq(NodoB<T>* p);
    void      setDer(NodoB<T>* p);
    bool      hasIzq() const;
    bool      hasDer() const;
};

#endif // NODOB_H
