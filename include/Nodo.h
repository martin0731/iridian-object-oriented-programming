// Nodo.h
#ifndef NODO_H
#define NODO_H

#include "Criatura.h"
#include <iostream>
#include <string>
#include <vector>
using namespace std;

enum class TipoNodo { CALIDO, FERTIL, SECO, LETAL, CORRUPTO };

class Nodo {
private:
  vector<Criatura *> criaturas;
  TipoNodo tipo;
  string nombre;
  int posX;
  int posY;
  bool activo;

public:
  Nodo(string nombre, TipoNodo tipo = TipoNodo::FERTIL, int x = 0, int y = 0)
      : nombre(nombre), tipo(tipo), posX(x), posY(y), activo(true) {}

  void agregarCriatura(Criatura *criatura) {
    criaturas.push_back(criatura);
    cout << criatura->get_name() << " ha sido agregado al nodo " << nombre
         << endl;
  }

  bool removerCriatura(Criatura *criatura) {
    for (auto it = criaturas.begin(); it != criaturas.end(); ++it) {
      if (*it == criatura) {
        criaturas.erase(it);
        cout << criatura->get_name() << " ha sido removido del nodo " << nombre
             << endl;
        return true;
      }
    }
    return false;
  }

  vector<Criatura *> &getCriaturas() { return criaturas; }

  string getNombre() const { return nombre; }
  TipoNodo getTipo() const { return tipo; }
  void setTipo(TipoNodo nuevoTipo) { tipo = nuevoTipo; }
  int getPosX() const { return posX; }
  int getPosY() const { return posY; }
  bool estaActivo() const { return activo; }
  void activar() { activo = true; }
  void desactivar() { activo = false; }

  string getTipoTexto() const {
    switch (tipo) {
    case TipoNodo::CALIDO:
      return "Cálido";
    case TipoNodo::FERTIL:
      return "Fértil";
    case TipoNodo::SECO:
      return "Seco";
    case TipoNodo::LETAL:
      return "Letal";
    case TipoNodo::CORRUPTO:
      return "Corrupto";
    default:
      return "Desconocido";
    }
  }

  void mostrarInfo() const {
    cout << "Nodo: " << nombre << " (" << getPosX() << "," << getPosY() << ")"
         << endl;
    cout << "Tipo: " << getTipoTexto() << endl;
    cout << "Estado: " << (activo ? "Activo" : "Inactivo") << endl;
    cout << "Número de criaturas: " << criaturas.size() << endl;
  }
};

#endif // NODO_H