#include "Albo.h"
#include "Criatura.h"
#include "JSON.h"
#include "Mapa.h"
#include "MutanteAlado.h"
#include "Nodo.h"
#include "Utilidades.h"
#include "Volador.h"
#include "json.hpp"
#include <fstream>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

using json = nlohmann::json;
using namespace std;
int main() {
  //system("chcp 65001 >nul");     only for windows 
  // Variables para gestionar el programa
  int opcion;
  Mapa *mapa = nullptr;
  vector<Criatura *> criaturasReserva; // Criaturas que aún no están en un nodo

  while (true) {
    cout << "\n======= MENÚ PRINCIPAL =======\n";
    cout << "1. Crear mapa de nodos\n";
    cout << "2. Mostrar mapa visual\n";
    cout << "3. Crear criatura\n";
    cout << "4. Colocar criatura en nodo\n";
    cout << "5. Ver detalles de un nodo\n";
    cout << "6. Simular ataque entre criaturas\n";
    cout << "7. Simular ciclo completo\n";
    cout << "8. Ver criaturas en reserva\n";
    cout << "9. Salir\n";
    cout << "10. Guardar datos\n";
    cout << "11. Cargar datos\n";
    cout << "Ingrese una opción: ";
    cin >> opcion;

    switch (opcion) {
    case 1: {
      int tamano;
      cout << "Ingrese tamaño del mapa (para un mapa NxN, ingrese N): ";
      cin >> tamano;

      // Liberar memoria del mapa anterior si existe
      if (mapa) {
        delete mapa;
      }

      // Crear nuevo mapa
      mapa = new Mapa(tamano, tamano);
      cout << "Mapa " << tamano << "x" << tamano << " creado exitosamente.\n";
      break;
    }

    case 2:
      if (!mapa) {
        cout << "Primero debe crear un mapa.\n";
      } else {
        mostrarMapaVisual(mapa);
      }
      break;

    case 3: {
      Criatura *nuevaCriatura = crearCriatura();
      criaturasReserva.push_back(nuevaCriatura);
      cout << "Criatura " << nuevaCriatura->get_name()
           << " creada y añadida a la reserva.\n";
      break;
    }

    case 4:
      if (!mapa) {
        cout << "Primero debe crear un mapa.\n";
        break;
      }

      if (criaturasReserva.empty()) {
        cout << "No hay criaturas en la reserva para colocar.\n";
        break;
      }

      {
        cout << "Criaturas disponibles en reserva:\n";
        for (size_t i = 0; i < criaturasReserva.size(); i++) {
          cout << i + 1 << ". " << criaturasReserva[i]->get_name() << " - "
               << criaturasReserva[i]->getTipo() << "\n";
        }

        int indice, x, y;
        cout << "Seleccione número de criatura a colocar: ";
        cin >> indice;

        if (indice < 1 || indice > static_cast<int>(criaturasReserva.size())) {
          cout << "Selección inválida.\n";
          break;
        }

        cout << "Ingrese coordenada X del nodo: ";
        cin >> x;
        cout << "Ingrese coordenada Y del nodo: ";
        cin >> y;

        if (x < 0 || x >= mapa->getAncho() || y < 0 || y >= mapa->getAlto()) {
          cout << "Coordenadas fuera del mapa.\n";
          break;
        }

        // Colocar criatura en el nodo y quitarla de la reserva
        Criatura *criatura = criaturasReserva[indice - 1];
        mapa->agregarCriatura(criatura, x, y);
        criaturasReserva.erase(criaturasReserva.begin() + indice - 1);
      }
      break;

    case 5:
      if (!mapa) {
        cout << "Primero debe crear un mapa.\n";
        break;
      }

      {
        int x, y;
        cout << "Ingrese coordenada X del nodo: ";
        cin >> x;
        cout << "Ingrese coordenada Y del nodo: ";
        cin >> y;

        if (x < 0 || x >= mapa->getAncho() || y < 0 || y >= mapa->getAlto()) {
          cout << "Coordenadas fuera del mapa.\n";
          break;
        }

        mostrarDetallesNodo(mapa, x, y);
      }
      break;

    case 6:
      if (!mapa) {
        cout << "Primero debe crear un mapa.\n";
        break;
      }

      {
        int x1, y1, idx1, x2, y2, idx2;

        cout << "Coordenada X del nodo del atacante: ";
        cin >> x1;
        cout << "Coordenada Y del nodo del atacante: ";
        cin >> y1;

        if (x1 < 0 || x1 >= mapa->getAncho() || y1 < 0 ||
            y1 >= mapa->getAlto()) {
          cout << "Coordenadas fuera del mapa.\n";
          break;
        }

        Nodo *nodoAtacante = mapa->getNodo(x1, y1);
        auto &criaturasAtacante = nodoAtacante->getCriaturas();

        if (criaturasAtacante.empty()) {
          cout << "No hay criaturas en este nodo para atacar.\n";
          break;
        }

        cout << "Criaturas en este nodo:\n";
        for (size_t i = 0; i < criaturasAtacante.size(); i++) {
          cout << i + 1 << ". " << criaturasAtacante[i]->get_name() << " - "
               << criaturasAtacante[i]->getTipo() << "\n";
        }

        cout << "Seleccione criatura atacante: ";
        cin >> idx1;

        if (idx1 < 1 || idx1 > static_cast<int>(criaturasAtacante.size())) {
          cout << "Selección inválida.\n";
          break;
        }

        cout << "Coordenada X del nodo del objetivo: ";
        cin >> x2;
        cout << "Coordenada Y del nodo del objetivo: ";
        cin >> y2;

        if (x2 < 0 || x2 >= mapa->getAncho() || y2 < 0 ||
            y2 >= mapa->getAlto()) {
          cout << "Coordenadas fuera del mapa.\n";
          break;
        }

        Nodo *nodoObjetivo = mapa->getNodo(x2, y2);
        auto &criaturasObjetivo = nodoObjetivo->getCriaturas();

        if (criaturasObjetivo.empty()) {
          cout << "No hay criaturas en este nodo para ser atacadas.\n";
          break;
        }

        cout << "Criaturas en el nodo objetivo:\n";
        for (size_t i = 0; i < criaturasObjetivo.size(); i++) {
          cout << i + 1 << ". " << criaturasObjetivo[i]->get_name() << " - "
               << criaturasObjetivo[i]->getTipo() << "\n";
        }

        cout << "Seleccione criatura objetivo: ";
        cin >> idx2;

        if (idx2 < 1 || idx2 > static_cast<int>(criaturasObjetivo.size())) {
          cout << "Selección inválida.\n";
          break;
        }

        // Realizar el ataque basado en el tipo de la criatura atacante
        Criatura *atacante = criaturasAtacante[idx1 - 1];
        Criatura *objetivo = criaturasObjetivo[idx2 - 1];

        cout << "\n=== ATAQUE ===\n";
        cout << atacante->get_name() << " (" << atacante->getTipo()
             << ") ataca a " << objetivo->get_name() << " ("
             << objetivo->getTipo() << ")\n";

        if (MutanteAlado *alado = dynamic_cast<MutanteAlado *>(atacante)) {
          alado->ataqueEspecial(objetivo);
        } else if (Volador *vol = dynamic_cast<Volador *>(atacante)) {
          vol->atacarConViento(objetivo);
        } else if (Albo *albo = dynamic_cast<Albo *>(atacante)) {
          albo->ataqueHibrido(objetivo);
        } else {
          int fuerza = atacante->get_poder();
          cout << atacante->get_name() << " ataca a " << objetivo->get_name()
               << " con " << fuerza << " de daño.\n";
          objetivo->recibirAtaque(fuerza);
        }

        // Mostrar vitalidad después del ataque
        cout << "\nEstado después del ataque:\n";
        cout << atacante->get_name()
             << " - Vitalidad: " << atacante->get_vitalidad() << "\n";
        cout << objetivo->get_name()
             << " - Vitalidad: " << objetivo->get_vitalidad() << "\n";

        // Si el objetivo murió, removerlo del nodo
        if (objetivo->get_vitalidad() <= 0) {
          cout << objetivo->get_name()
               << " ha muerto y será removido del nodo.\n";
          nodoObjetivo->removerCriatura(objetivo);
          delete objetivo;
        }
      }
      break;

    case 7:
      if (!mapa) {
        cout << "Primero debe crear un mapa.\n";
      } else {
        mapa->simularCiclo();
        cout << "Ciclo simulado. Verifique el estado del mapa.\n";
        mostrarMapaVisual(mapa);
      }
      break;

    case 8:
      cout << "\n=== CRIATURAS EN RESERVA ===\n";
      if (criaturasReserva.empty()) {
        cout << "No hay criaturas en la reserva.\n";
      } else {
        for (size_t i = 0; i < criaturasReserva.size(); i++) {
          cout << i + 1 << ". ";
          criaturasReserva[i]->mostrar();
          cout << "   Tipo: " << criaturasReserva[i]->getTipo() << "\n";
        }
      }
      break;

    case 9:
      cout << "Saliendo del programa...\n";

      // Liberar memoria
      if (mapa) {
        delete mapa;
      }

      for (auto criatura : criaturasReserva) {
        delete criatura;
      }

      return 0;

    default:
      cout << "Opción inválida. Intente de nuevo.\n";

    case 10: {
      string nombreArchivo;
      cout << "Ingrese nombre del archivo para guardar (ej: "
              "'estado_juego.json'): ";
      cin >> nombreArchivo;

      // Usar la nueva función para guardar todo el estado
      guardarEstadoEnJSON(mapa, criaturasReserva, nombreArchivo);
      break;
    }

    // Para el case 11 (cargar datos)
    case 11: {
      string nombreArchivo;
      cout << "Ingrese nombre del archivo para cargar: ";
      cin >> nombreArchivo;

      // Limpiar recursos anteriores si existen
      if (mapa) {
        delete mapa;
        mapa = nullptr;
      }

      for (auto criatura : criaturasReserva) {
        delete criatura;
      }
      criaturasReserva.clear();

      // Cargar el nuevo estado
      auto [nuevoMapa, nuevascriaturas] = cargarEstadoDesdeJSON(nombreArchivo);

      mapa = nuevoMapa;
      criaturasReserva = nuevascriaturas;

      if (mapa) {
        cout << "Mapa cargado con éxito. Dimensiones: " << mapa->getAncho()
             << "x" << mapa->getAlto() << "\n";
      }
      break;
    }
    }
  }

  return 0;
}