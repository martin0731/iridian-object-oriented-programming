#ifndef MUTANTE_H
#define MUTANTE_H

#include "Criatura.h"

class Mutante : virtual public Criatura {
public:
  Mutante(const string &name, int vitalidad, int poder)
      : Criatura(name, vitalidad, poder) {}

  void recibirAtaque(int dano) override {
    int danoReducido =
        dano * 80 / 100; // Resistencia al fuego, reduce daño en un 20%
    vitalidad -= danoReducido;
    if (vitalidad < 0)
      vitalidad = 0;
  }

  string getTipo() const override { return "Mutante"; }
};

#endif