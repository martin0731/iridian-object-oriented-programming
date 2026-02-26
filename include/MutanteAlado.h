#ifndef MUTANTEALADO_H
#define MUTANTEALADO_H

#include "Mutante.h"

class MutanteAlado : public Mutante {
public:
  MutanteAlado(const string &name, int vitalidad, int poder)
      : Criatura(name, vitalidad, poder), Mutante(name, vitalidad, poder) {}

  void ataqueEspecial(Criatura *objetivo) {
    int dano = get_poder() + (get_poder() * 50 / 100); // 50% de daño adicional
    objetivo->recibirAtaque(dano);
    cout << get_name() << " lanza un ataque aéreo potenciado de " << dano
         << " de daño!\n";
  }

  string getTipo() const override { return "Mutante Alado"; }
};

#endif
