#ifndef JSON_H
#define JSON_H
#include "Albo.h"
#include "Criatura.h"
#include "Mapa.h"
#include "Mutante.h"
#include "MutanteAlado.h"
#include "Nodo.h"
#include "Regenerador.h"
#include "Volador.h"
#include "json.hpp"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using json = nlohmann::json;
using namespace std;

void guardarEstadoEnJSON(const Mapa *mapa,
                         const vector<Criatura *> &criaturasReserva,
                         const string &archivo) {
  json j;

  // Guardar información del mapa
  if (mapa) {
    j["mapa"]["ancho"] = mapa->getAncho();
    j["mapa"]["alto"] = mapa->getAlto();
    j["mapa"]["nodos"] = json::array();

    // Guardar cada nodo y sus criaturas
    for (int y = 0; y < mapa->getAlto(); y++) {
      for (int x = 0; x < mapa->getAncho(); x++) {
        Nodo *nodo = mapa->getNodo(x, y);
        if (!nodo)
          continue;

        json j_nodo;
        j_nodo["nombre"] = nodo->getNombre();
        j_nodo["posX"] = nodo->getPosX();
        j_nodo["posY"] = nodo->getPosY();
        j_nodo["tipo"] = static_cast<int>(nodo->getTipo());
        j_nodo["activo"] = nodo->estaActivo();
        j_nodo["criaturas"] = json::array();

        // Guardar las criaturas en este nodo
        for (auto &criatura : nodo->getCriaturas()) {
          if (!criatura)
            continue;

          json j_criatura;
          j_criatura["nombre"] = criatura->get_name();
          j_criatura["vitalidad"] = criatura->get_vitalidad();
          j_criatura["poder"] = criatura->get_poder();
          j_criatura["tipo"] = criatura->getTipo();

          j_nodo["criaturas"].push_back(j_criatura);
        }

        j["mapa"]["nodos"].push_back(j_nodo);
      }
    }
  }

  // Guardar criaturas en reserva
  j["reserva"] = json::array();
  for (const auto &criatura : criaturasReserva) {
    if (!criatura)
      continue;

    json j_criatura;
    j_criatura["nombre"] = criatura->get_name();
    j_criatura["vitalidad"] = criatura->get_vitalidad();
    j_criatura["poder"] = criatura->get_poder();
    j_criatura["tipo"] = criatura->getTipo();

    j["reserva"].push_back(j_criatura);
  }

  try {
    // Abrir el archivo en modo escritura
    std::ofstream file(archivo);
    if (!file.is_open()) {
      cout << "Error: No se pudo abrir el archivo " << archivo
           << " para escritura.\n";
      return;
    }

    // Escribir el JSON al archivo con formato legible
    file << std::setw(4) << j << std::endl;

    if (file.good()) {
      cout << "Estado completo del juego guardado exitosamente en " << archivo
           << "\n";
    } else {
      cout << "Hubo un error al escribir en el archivo.\n";
    }

    file.close();
  } catch (std::exception &e) {
    cout << "Error al guardar el archivo: " << e.what() << "\n";
  }
}

// Función para crear una criatura según su tipo
Criatura *crearCriaturaPorTipo(const string &nombre, int vitalidad, int poder,
                               const string &tipo) {
  if (tipo == "Mutante") {
    return new Mutante(nombre, vitalidad, poder);
  } else if (tipo == "Mutante Alado") {
    return new MutanteAlado(nombre, vitalidad, poder);
  } else if (tipo == "Regenerador") {
    return new Regenerador(nombre, vitalidad, poder);
  } else if (tipo == "Volador") {
    return new Volador(nombre, vitalidad, poder);
  } else if (tipo == "Albo (Mutante + Volador)") {
    return new Albo(nombre, vitalidad, poder);
  } else {
    cout << "Tipo de criatura desconocido: " << tipo
         << ", creando Mutante por defecto\n";
    return new Mutante(nombre, vitalidad, poder);
  }
}

// Función mejorada para cargar todo el estado del juego desde JSON
pair<Mapa *, vector<Criatura *>> cargarEstadoDesdeJSON(const string &archivo) {
  Mapa *mapa = nullptr;
  vector<Criatura *> criaturasReserva;

  try {
    std::ifstream file(archivo);
    if (!file.is_open()) {
      cout << "No se pudo abrir el archivo: " << archivo << "\n";
      return {mapa, criaturasReserva};
    }

    json j;
    file >> j;

    cout << "\nCargando estado del juego desde " << archivo << "...\n";

    // Cargar el mapa y sus nodos
    if (j.contains("mapa") && j["mapa"].contains("ancho") &&
        j["mapa"].contains("alto")) {
      int ancho = j["mapa"]["ancho"];
      int alto = j["mapa"]["alto"];

      // Crear nuevo mapa
      mapa = new Mapa(ancho, alto);
      cout << "Mapa " << ancho << "x" << alto << " creado.\n";

      // Cargar los nodos si existen
      if (j["mapa"].contains("nodos") && j["mapa"]["nodos"].is_array()) {
        // Reinicializar nodos con su tipo correcto
        for (const auto &j_nodo : j["mapa"]["nodos"]) {
          int x = j_nodo["posX"];
          int y = j_nodo["posY"];
          string nombre = j_nodo["nombre"];
          TipoNodo tipo = static_cast<TipoNodo>(j_nodo["tipo"].get<int>());
          bool activo = j_nodo["activo"];

          // Obtener nodo existente y actualizar sus propiedades
          Nodo *nodo = mapa->getNodo(x, y);
          if (nodo) {
            // Actualizar propiedades del nodo
            nodo->setTipo(tipo);
            if (activo)
              nodo->activar();
            else
              nodo->desactivar();

            // Cargar criaturas en este nodo
            if (j_nodo.contains("criaturas") &&
                j_nodo["criaturas"].is_array()) {
              for (const auto &j_criatura : j_nodo["criaturas"]) {
                string nombre = j_criatura["nombre"];
                int vitalidad = j_criatura["vitalidad"];
                int poder = j_criatura["poder"];
                string tipo = j_criatura["tipo"];

                Criatura *criatura =
                    crearCriaturaPorTipo(nombre, vitalidad, poder, tipo);
                if (criatura) {
                  nodo->agregarCriatura(criatura);
                }
              }
            }
          }
        }
      }
    }

    // Cargar criaturas en reserva
    if (j.contains("reserva") && j["reserva"].is_array()) {
      for (const auto &j_criatura : j["reserva"]) {
        string nombre = j_criatura["nombre"];
        int vitalidad = j_criatura["vitalidad"];
        int poder = j_criatura["poder"];
        string tipo = j_criatura["tipo"];

        Criatura *criatura =
            crearCriaturaPorTipo(nombre, vitalidad, poder, tipo);
        if (criatura) {
          criaturasReserva.push_back(criatura);
        }
      }

      cout << "Se cargaron " << criaturasReserva.size()
           << " criaturas en la reserva.\n";
    }

  } catch (json::exception &e) {
    cout << "Error al parsear JSON: " << e.what() << "\n";
  } catch (std::exception &e) {
    cout << "Error general al cargar: " << e.what() << "\n";
  }

  return {mapa, criaturasReserva};
}

#endif // JSON_H
