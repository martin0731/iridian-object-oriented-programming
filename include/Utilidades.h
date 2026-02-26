#ifndef UTILIDADES_H
#define UTILIDADES_H
#include "Albo.h"
#include "Criatura.h"
#include "Mapa.h"
#include "Mutante.h"
#include "MutanteAlado.h"
#include "Nodo.h"
#include "Regenerador.h"
#include "Volador.h"
#include "json.hpp"
#include <iostream>
#include <string>
#include <vector>

using json = nlohmann::json;
using namespace std;

// Función para mostrar el mapa visualmente en consola
void mostrarMapaVisual(Mapa *mapa) {
  int ancho = mapa->getAncho();
  int alto = mapa->getAlto();

  cout << "\nEstado actual del mapa:\n";

  // Imprimir línea superior del mapa
  for (int x = 0; x < ancho; x++) {
    cout << "+-------";
  }
  cout << "+\n";

  // Imprimir cada fila del mapa
  for (int y = 0; y < alto; y++) {
    // Primera línea: contenido de los nodos
    for (int x = 0; x < ancho; x++) {
      Nodo *nodo = mapa->getNodo(x, y);
      cout << "| [ " << nodo->getCriaturas().size() << " ] ";
    }
    cout << "|\n";

    // Línea divisoria entre filas
    for (int x = 0; x < ancho; x++) {
      cout << "+-------";
    }
    cout << "+\n";
  }
}

// Función para mostrar información detallada de un nodo específico
void mostrarDetallesNodo(Mapa *mapa, int x, int y) {
  Nodo *nodo = mapa->getNodo(x, y);
  if (!nodo) {
    cout << "Coordenadas inválidas." << endl;
    return;
  }

  cout << "\n=== Detalles del Nodo (" << x << "," << y << ") ===\n";
  nodo->mostrarInfo();

  cout << "Criaturas en este nodo:\n";
  auto &criaturas = nodo->getCriaturas();
  if (criaturas.empty()) {
    cout << "  [Nodo vacío]\n";
  } else {
    int i = 1;
    for (auto criatura : criaturas) {
      cout << i << ". ";
      criatura->mostrar();
      i++;
    }
  }
}

// Función para crear diferentes tipos de criaturas
Criatura *crearCriatura() {
  string nombre;
  int vitalidad, poder;
  int tipo;

  cout << "\nTipos de criaturas disponibles:\n";
  cout << "1. Mutante\n";
  cout << "2. Mutante Alado\n";
  cout << "3. Regenerador\n";
  cout << "4. Volador\n";
  cout << "5. Albo (Híbrido Mutante-Volador)\n";
  cout << "Seleccione tipo de criatura: ";
  cin >> tipo;

  cout << "Nombre de la criatura: ";
  cin >> nombre;
  cout << "Vitalidad: ";
  cin >> vitalidad;
  cout << "Poder: ";
  cin >> poder;

  switch (tipo) {
  case 1:
    return new Mutante(nombre, vitalidad, poder);
  case 2:
    return new MutanteAlado(nombre, vitalidad, poder);
  case 3:
    return new Regenerador(nombre, vitalidad, poder);
  case 4:
    return new Volador(nombre, vitalidad, poder);
  case 5:
    return new Albo(nombre, vitalidad, poder);
  default:
    cout << "Opción inválida, creando un Mutante por defecto.\n";
    return new Mutante(nombre, vitalidad, poder);
  }
}

#endif // UTILIDADES_H
