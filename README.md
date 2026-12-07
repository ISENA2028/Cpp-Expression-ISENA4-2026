# C++ Expression – ISENA4 – 2026

Représentation, affichage et calcul d'expressions arithmétiques en C++ / Qt, sous forme d'arbre.
Projet commun aux groupes 1 à 10, coordonné par le groupe 10 (gestion de projet).

Exemple : `(5/2 + 4) * (-3 - 20)`
- notation classique : `(((5 / 2) + 4) * (-3 - 20))`
- notation polonaise inversée : `5 2 / 4 + -3 20 - *`
- valeur : `-149.5`

## À lire avant de coder

- **[INTERFACES.md](INTERFACES.md)** : branches, règles communes, Singleton, ce que chaque groupe fournit et utilise.
- **[docs/UML.md](docs/UML.md)** : diagrammes de classes (Expression, IHM) et de séquence.

## Utiliser l'expression partagée (Singleton)

```cpp
#include "ExpressionManager.h"

ExpressionManager &em = ExpressionManager::getInstance();
em.setExpression(new Addition(new Constante(2), new Constante(3)));
em.getExpression()->afficherNotationClassique(cout);   // (2 + 3)
cout << em.calculer();                                  // 5
```

## Arborescence

```
├── CMakeLists.txt           # application Qt console + bibliothèque + tests
├── INTERFACES.md            # contrat entre les groupes
├── docs/UML.md              # modèle UML
├── include/                 # en-têtes (.h)
│   ├── Expression.h
│   ├── Constante.h
│   ├── OperateurBinaire.h
│   ├── ExpressionManager.h  # Singleton : expression courante
│   └── operateurs/          # Addition, Soustraction, Multiplication, Division
├── src/                     # implémentations (.cpp)
│   ├── main.cpp             # démonstration
│   └── operateurs/
└── tests/
    ├── test_cas_utilisation.cpp   # tests unitaires
    └── test_integration.cpp       # tests d'intégration (Singleton, scénarios des groupes)
```

## Compiler et lancer

**Qt Creator** : ouvrir `CMakeLists.txt`, choisir un kit Qt 6, puis lancer la cible `CppExpression`.
Les tests se lancent depuis *Outils > Tests* ou avec `ctest`.

**Ligne de commande** :

```sh
cmake -S . -B build -DCMAKE_PREFIX_PATH=<chemin vers Qt>/6.x/<compilateur>
cmake --build build
./build/CppExpression
cd build && ctest --output-on-failure
```
