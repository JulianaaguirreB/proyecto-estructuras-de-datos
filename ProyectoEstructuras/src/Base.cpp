#include "Base.h"
#include <string>

Base::Base()
{
    this->codigo='X';
}

Base::Base(char codigo)
{
    fijarCodigo(codigo);
}

char Base::obtenerCodigo() const{
return codigo;
}

void Base::fijarCodigo(char c){
  if (esCodigo(c)) codigo = c;
    else codigo = 'X';
}


bool Base::esMascara() const{
return codigo=='X';
}
bool Base::esIndeterminada() const{
return codigo=='-';
}


bool Base::esCodigo(char c) const {
    switch(c) {
        case 'A': case 'C': case 'G': case 'T': case 'U':
        case 'R': case 'Y': case 'K': case 'M': case 'S':
        case 'W': case 'B': case 'D': case 'H': case 'V':
        case 'N': case 'X': case '-':
            return true;
        default:
            return false;
    }
}

std::string Base::to_string() const {
    return std::string(1, codigo);
}

