#ifndef VOLADOR_H
#define VOLADOR_H

#include "Criatura.h"

class Volador : virtual public Criatura {
public:
  Volador(const string &name, int vitalidad, int poder)
      : Criatura(name, vitalidad, poder) {}

  void recibirAtaque(int dano) override {
    // Sufre un 50% menos de daño gracias a su velocidad
    int danoReducido = dano * 50 / 100;
    vitalidad -= danoReducido;
    if (vitalidad < 0)
      vitalidad = 0;
  }

  void atacarConViento(Criatura *objetivo) {
    int dano = get_poder() + (get_poder() * 50 / 100); // 50% de daño adicional
    if (dynamic_cast<Volador *>(objetivo)) {
      // Si el objetivo es otro Volador, el daño se reduce a la mitad
      dano = dano / 2;
    }
    objetivo->recibirAtaque(dano);
    cout << get_name() << " lanza un viento cortante de " << dano
         << " de daño!\n";
  }

  string getTipo() const override { return "Volador"; }
};

#endif
