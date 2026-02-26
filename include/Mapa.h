// Mapa.h
#ifndef MAPA_H
#define MAPA_H

#include "Nodo.h"
#include <iostream>
#include <random>
#include <vector>
using namespace std;

class Mapa {
private:
  vector<vector<Nodo *>> grid;
  int ancho;
  int alto;
  mt19937 generador; // Generador de números aleatorios

public:
  Mapa(int ancho, int alto) : ancho(ancho), alto(alto) {
    // Inicializar generador de números aleatorios con semilla aleatoria
    random_device rd;
    generador.seed(rd());

    // Crear grid de nodos
    grid.resize(alto);
    for (int y = 0; y < alto; y++) {
      grid[y].resize(ancho, nullptr);
      for (int x = 0; x < ancho; x++) {
        // Nombre genérico para el nodo
        string nombre = "Nodo(" + to_string(x) + "," + to_string(y) + ")";

        // Generar un tipo aleatorio para el nodo
        TipoNodo tipo = generarTipoAleatorio();

        // Crear nodo
        grid[y][x] = new Nodo(nombre, tipo, x, y);
      }
    }
  }

  ~Mapa() {
    // Liberar memoria
    for (int y = 0; y < alto; y++) {
      for (int x = 0; x < ancho; x++) {
        delete grid[y][x];
      }
    }
  }

  // Generar un tipo aleatorio para los nodos
  TipoNodo generarTipoAleatorio() {
    uniform_int_distribution<int> dist(0, 4);
    int tipoIndex = dist(generador);
    return static_cast<TipoNodo>(tipoIndex);
  }

  // Obtener un nodo específico
  Nodo *getNodo(int x, int y) const {
    if (x >= 0 && x < ancho && y >= 0 && y < alto) {
      return grid[y][x];
    }
    return nullptr;
  }

  // Simular un ciclo básico (versión simplificada)
  void simularCiclo() {
    cout << "\n====== SIMULANDO CICLO EN EL MAPA ======\n" << endl;

    // Simplemente notificar que se está realizando un ciclo
    for (int y = 0; y < alto; y++) {
      for (int x = 0; x < ancho; x++) {
        Nodo *nodo = grid[y][x];
        if (!nodo->getCriaturas().empty()) {
          cout << "Procesando nodo " << nodo->getNombre() << " con "
               << nodo->getCriaturas().size() << " criaturas." << endl;
        }
      }
    }

    cout << "\n====== FIN DEL CICLO ======\n" << endl;
  }

  // Añadir una criatura a un nodo específico
  void agregarCriatura(Criatura *criatura, int x, int y) {
    if (x >= 0 && x < ancho && y >= 0 && y < alto) {
      grid[y][x]->agregarCriatura(criatura);
    }
  }

  // Mostrar estado del mapa
  void mostrarEstado() {
    cout << "\n==== ESTADO DEL MAPA ====\n" << endl;

    for (int y = 0; y < alto; y++) {
      for (int x = 0; x < ancho; x++) {
        Nodo *nodo = grid[y][x];
        nodo->mostrarInfo();
        cout << "-----------------------" << endl;
      }
    }
  }

  // Dimensiones del mapa
  int getAncho() const { return ancho; }
  int getAlto() const { return alto; }
};

#endif // MAPA_H