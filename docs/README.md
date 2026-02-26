# 🌌 The Scars of the Iridian Valley

## 📖 Introduction
**The Scars of the Iridian Valley** is a simulation project that models a dynamic ecosystem inhabited by special creatures. Each creature possesses unique abilities that affect how they attack, defend, and survive within the world of the Valley. The system uses advanced object-oriented programming concepts such as multiple inheritance, composition, and aggregation to represent the relationships between the elements of the environment.

## 🎯 Object-Oriented Programming Concepts Applied

### Inheritance
- **Objective:** Create class hierarchies that allow code reuse and establish "is-a" relationships.
- **Implementation:** The `Mutant`, `Volador`, and `Regenerador` classes inherit from the abstract base class `Criatura`, inheriting common attributes and methods while implementing their specific behaviors.

### Multiple Inheritance
- **Objective:** Allow a class to inherit characteristics from multiple parent classes.
- **Implementation:** The `Albo` class inherits from both `Mutante` and `Volador`, combining the fire resistance of mutants with the aerial abilities of flyers.

### Virtual Inheritance
- **Objective:** Solve the diamond problem that arises with multiple inheritance.
- **Implementation:** Virtual inheritance is used in the inheritance chain to ensure that `Criatura` is only instantiated once in the `Albo` class, avoiding attribute duplication.

### Polymorphism
- **Objective:** Allow objects of different classes to respond to the same message in specific ways.
- **Implementation:** Virtual methods such as `recibirAtaque()` and `calcularDanio()` are overridden in each derived class, allowing the program to call the appropriate method based on the actual object type at runtime.

### Abstraction
- **Objective:** Hide complex implementation details and show only essential features.
- **Implementation:** The `Criatura` class is abstract, defining the interface that all creatures must implement without specifying how they do it.

### Encapsulation
- **Objective:** Protect data and control access to it.
- **Implementation:** Attributes like `vitalidad`, `poder`, and `nombre` are private or protected, accessed only through public getter and setter methods.

### Composition
- **Objective:** Model "has-a" relationships where the part cannot exist without the whole.
- **Implementation:** The `Mapa` class contains a matrix of `Nodo` objects. If the map is destroyed, all nodes are destroyed with it.

### Aggregation
- **Objective:** Model "has-a" relationships where the part can exist independently.
- **Implementation:** The `Nodo` class contains a vector of pointers to `Criatura`. Creatures can exist independently and can be moved between nodes.

### Association
- **Objective:** Model relationships between independent classes.
- **Implementation:** The `Mapa` class uses `Criatura` objects to place them in nodes, but both classes maintain their independence.

---


## 🚀 How to Run

### 📋 Prerequisites
- C++17 compatible compiler (GCC, Clang, or MSVC)
- CMake 3.10 or higher
- Git (optional, for cloning)

---

### 🛠️ Steps to Compile and Run

#### 1️⃣ Clone the repository
```bash
git clone https://github.com/martin0731/poo-proyecto.git
cd poo-proyecto
```

#### 2️⃣ Build the project with CMake
```bash
mkdir build
cd build
cmake ..
cmake --build .
```

#### 3️⃣ Run the executable

**On Linux / Mac**
```bash
./intento_criatura
```

**On Windows**
```powershell
.\intento_criatura.exe
```
---

## Creatures and Special Abilities

### 🧟 Mutant
- **Special Ability:** Fire Resistance
- **Description:** Mutants have reinforced skin that resists fire.
- **Effect:** All normal attacks are reduced by 20%.
  - *Example:* If they receive 100 damage, they only suffer 80.

---

### 🧬 Winged Mutant
- **Special Ability:** Enhanced Aerial Attack
- **Description:** A subspecies of Mutant that has developed wings.
- **Effect:** Their special attack deals 50% more damage than their base power.
  - *Example:* If their power is 40, their special attack deals 60.

---

### 🧬 Regenerator
- **Special Ability:** Instinctive Healing
- **Description:** Upon receiving damage, their cells automatically regenerate tissue.
- **Effect:** They heal 50% of the damage received, without exceeding their initial vitality.
  - *Example:* If they receive 100 damage, they lose 100 but then recover 50.

---

### 🕊️ Flyer
- **Special Ability:** Slashing Wind
- **Description:** Can launch wind gusts from a distance.
- **Effect:**
  - Special attack damage = power + 50%.
  - If the target is another Flyer, damage is halved.
  - Additionally, they receive 50% less damage in defense thanks to their speed.

---

### 🧬🕊️ Albo
- **Special Ability:** Fierce Hybrid Attack
- **Description:** The Albo combines the resistant skin of a Mutant with the slashing agility of a Flyer.
- **Effect:**
  - Special attack damage = power + 50%.
    - If the target is a Flyer, damage is halved.
  - Hybrid Defense:
    - Receives 20% less damage thanks to their Mutant resistance.
    - Then receives 50% less of the remaining damage thanks to their Flyer speed.
  - *Example of damage received:*
    - Receives an attack of 100.
    - Reduced to 80 by Mutant resistance.
    - Then reduced to 40 by Flyer agility.
    - The Albo loses 40 vitality.

---

## Terrain and Game Distribution

### 🏝️ Node
- **Function:** Basic unit of the map representing a location.
- **Content:** Can contain multiple creatures and a terrain type.
- **Attributes:**
  - Node type (`WARM`, `FERTILE`, `DRY`, `LETHAL`, `CORRUPT`).
  - Coordinates (`posX`, `posY`) indicating its location on the map.
- **Interaction:**
  - Creatures can be added or removed.
  - The node type can affect the abilities or state of the creatures.

---

### 🗺️ Map
- **Function:** Represents the game world as a grid of nodes.
- **Structure:** Two-dimensional matrix of nodes, where each cell is a `Node`.
- **Attributes:**
  - Dimensions (`width`, `height`).
  - Random generator that assigns types to each node at the start.
- **Interaction:**
  - Allows placing creatures at specific coordinates.
  - Manages the simulation of behavior in each game cycle.
  - Can display the general state of the ecosystem and its creatures.

---

## Class Relationships (UML Diagram)

### Map
- **Strong Composition:** Map contains a matrix (`vector<vector<Node*>>`) of pointers to `Node`, representing a two-dimensional structure.
- **Simple Association:** Map uses `Creature` to add it to a `Node`, maintaining independence between objects.

### Node
- **Aggregation:** Node has a `vector<Creature*>`, storing pointers to creatures without being their exclusive owner.
- **Enum class:** Manages node types using `NodeType`.

### Creature
- **Abstract class:** Defines pure virtual methods such as `receiveAttack()` and `getType()`.
- **Attributes:** `name`, `vitality`, `power`.
- **Common methods:** Display information and getters.

### Mutant
- **Public and virtual inheritance** from `Creature`.
- **Overridden methods:** `receiveAttack()` and `getType()`.
- **Multiple Inheritance:** Public virtual inheritance is used to avoid duplication of `Creature` in combinations like `Albo`.

---

## Credits

### Development Team

| Role | Name | GitHub |
|------|------|--------|
| **Technical Lead & Developer** | Juan José López Valencia | [@crigrii](https://github.com/crigrii) |
| **Quality Assurance, Documentation & Developer** | Martín Estrada Agudelo | [@martin0731](https://github.com/martin0731) |

### Repository
LINK: [https://github.com/martin0731/poo-proyecto.git](https://github.com/martin0731/poo-proyecto.git)