#ifndef ALBO_H
#define ALBO_H

#include "Mutante.h"
#include "Volador.h"
#include <iostream>

class Albo : public Mutante, public Volador {
public:
  Albo(const string &name, int vitalidad, int poder)
      : Criatura(name, vitalidad, poder), Mutante(name, vitalidad, poder),
        Volador(name, vitalidad, poder) {}

  void ataqueHibrido(Criatura *objetivo) {
    int dano = get_poder() + (get_poder() * 0.5);
    if (Volador *vol = dynamic_cast<Volador *>(objetivo)) {
      dano /= 2;
    }
    objetivo->recibirAtaque(dano);
    cout << get_name() << " lanza un ataque hibrido feroz causando " << dano
         << " de daño!\n";
  }

  void recibirAtaque(int cantidad) override {
    int reducido = cantidad;
    reducido -= reducido * 0.2; // Reducción del 20% por piel de mutante
    reducido -= reducido * 0.5; // Reducción del 50% por velocidad de volador
    if (reducido < 0)
      reducido = 0;

    set_vitalidad(get_vitalidad() - reducido);
    cout << get_name() << " recibe " << reducido
         << " de daño tras sus resistencias hibridas.\n";
  }

  string getTipo() const override { return "Albo (Mutante + Volador)"; }
};

#endif
