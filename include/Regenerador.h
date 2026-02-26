#ifndef REGENERADOR_H
#define REGENERADOR_H

#include "Criatura.h"

class Regenerador : public Criatura {
public:
  Regenerador(const string &name, int vitalidad, int poder)
      : Criatura(name, vitalidad, poder) {}

  void recibirAtaque(int dano) override {
    int danoRecibido = dano;
    vitalidad -= danoRecibido;
    if (vitalidad < 0)
      vitalidad = 0;

    // Solo regenera si sigue vivo (vitalidad > 0)
    if (vitalidad > 0) {
      // Regeneración: Recupera el 50% del daño recibido
      int recuperacion = danoRecibido / 2;
      vitalidad += recuperacion;
      if (vitalidad > get_vitalidad())
        vitalidad = get_vitalidad(); // No supera la vitalidad inicial
    }
  }

  string getTipo() const override { return "Regenerador"; }
};

#endif
