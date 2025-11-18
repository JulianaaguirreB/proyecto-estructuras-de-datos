#include "NodoH.h"

NodoH::NodoH(){
this->simbolo_='\0';
this->frecuencia_=0;
}
NodoH::NodoH(char s, int f){
this->simbolo_=s;
this->frecuencia_=f;
}

char NodoH::getSimbolo() const { return simbolo_; }
void NodoH::setSimbolo(char s) { simbolo_ = s; }

int  NodoH::getFrecuencia() const { return frecuencia_; }
void NodoH::setFrecuencia(int f)  { frecuencia_ = f; }

bool NodoH::esInterno() const { return simbolo_ == '\0'; }
