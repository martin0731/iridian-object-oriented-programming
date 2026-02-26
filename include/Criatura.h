#ifndef CRIATURA_H
#define CRIATURA_H

#include <iostream>
#include <string>
using namespace std;

class Criatura {
protected:
  string name;
  int vitalidad;
  int poder;

public:
  Criatura(const string &name, int vit, int pow)
      : name(name), vitalidad(vit), poder(pow) {}
  virtual ~Criatura() {}

  string get_name() const { return name; }
  int get_vitalidad() const { return vitalidad; }
  int get_poder() const { return poder; }

  virtual void recibirAtaque(int dano) = 0;
  virtual string getTipo() const = 0;
  virtual void mostrar() const {
    cout << name << " | Vitalidad: " << vitalidad << " | Poder: " << poder
         << endl;
  }
  void set_vitalidad(int v) { vitalidad = v; }
};

#endif
