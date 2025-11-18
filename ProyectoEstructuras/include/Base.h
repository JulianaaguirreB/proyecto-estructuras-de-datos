#ifndef BASE_H
#define BASE_H
#include <string>

class Base
{
   private:
       char codigo;

       bool esCodigo(char c) const;
   public:
       Base();
       Base(char codigo);


       char obtenerCodigo()const;
       void fijarCodigo(char c);


       bool esMascara() const;
       bool esIndeterminada() const;

       std::string to_string() const;
};

#endif // BASE_H
