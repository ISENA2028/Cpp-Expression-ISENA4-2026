# Interfaces entre les groupes

Document maintenu par le **groupe 10 (gestion de projet)**. Toute modification d'une interface
publique (un `.h` utilisé par un autre groupe) doit être signalée au groupe 10 **avant** d'être poussée.

| Groupe | Sujet |
|---|---|
| 1 | Entrée de l'expression dans un terminal (NPI) |
| 2 | Sauvegarde et chargement |
| 3 | IHM (menus) |
| 4 | Entrée de l'expression dans une interface graphique |
| 5 | Grapheur 2D |
| 6 | Les variables |
| 7 | Simplifications |
| 8 | Extension des opérateurs |
| 9 | Grapheur 3D |
| 10 | Gestion de projet, Singleton, intégration |

## 1. Organisation Git

- Une branche par groupe et par itération : `groupeN/iteration1`, puis `groupeN/iteration2`.
  Les anciennes branches (`group1`, `groupe8/Neil`, ...) sont conservées, mais on travaille maintenant sur les nouvelles.
- On ne pousse **jamais** directement sur `main` : en fin d'itération, ouvrez une **pull request**
  `groupeN/iterationX -> main`. Le groupe 10 la relit, la teste et l'intègre.
- Avant d'ouvrir la PR, récupérez `main` dans votre branche (`git merge origin/main`) et vérifiez que
  **tout compile et que `ctest` passe**.
- Livraison pour la notation : un tag par groupe et par itération. Les tags Git étant communs à tout le
  dépôt, on les préfixe par le groupe : `groupeN-v1` (fin d'itération 1) et `groupeN-v2` (fin d'itération 2).
  ```sh
  git tag groupe6-v1 && git push origin groupe6-v1
  ```
- Ne commitez pas les dossiers de build (`build/`, `*.user`) : ils sont dans `.gitignore`.

## 2. Organisation du code

- Les en-têtes vont dans `include/`, les sources dans `src/`, avec un sous-dossier par groupe si besoin
  (ex. `include/variables/`, `src/variables/`). Les nouveaux opérateurs vont dans `include/operateurs/`.
- Le **modèle** (classes Expression, variables, opérateurs, parseur, sauvegarde, simplification) est en
  C++ standard, **sans Qt**, et s'ajoute à la bibliothèque `expression` du `CMakeLists.txt`.
- Les **interfaces graphiques** (groupes 3, 4, 5, 9) utilisent Qt Widgets / Charts / Graphs ; elles
  seront intégrées comme cibles séparées dans le `CMakeLists.txt` à l'intégration.
- Un test par fonctionnalité dans `tests/` (voir `tests/test_cas_utilisation.cpp` comme modèle).

## 3. Règles communes sur les expressions (à respecter par tous)

- Une expression se crée avec **`new`** : `new Addition(new Constante(2), new Constante(3))`.
- Un opérateur **possède** ses opérandes : il les détruit dans son destructeur.
- Un nœud n'a **qu'un seul parent** : ne mettez jamais le même pointeur à deux endroits de l'arbre
  (une variable qui apparaît deux fois = deux nœuds `Variable` qui portent le même nom).
- Les expressions ne se copient pas (constructeur de copie supprimé).
- Pour modifier un arbre (groupe 7) :
  - `SetOperandeGauche(e)` / `SetOperandeDroit(e)` remplacent un opérande et **détruisent** l'ancien ;
  - `DetacherOperandeGauche()` / `DetacherOperandeDroit()` retirent un opérande **sans** le détruire.

Interface de base (`include/Expression.h`) :

```cpp
class Expression {
public:
    virtual void afficherNotationClassique(ostream &os = cout) = 0;
    virtual void afficherNotationPolonaiseInversee(ostream &os = cout) = 0;
    virtual float calculer() = 0;
};
```

## 4. Le Singleton : l'expression courante (groupe 10)

`include/ExpressionManager.h` : tous les groupes accèdent à **la même** expression par lui.

```cpp
ExpressionManager &em = ExpressionManager::getInstance();

em.setExpression(e);        // dépose une expression (l'ancienne est détruite)
em.getExpression();         // l'expression courante, ou nullptr
em.aExpression();           // y a-t-il une expression ?
em.calculer();              // valeur (lève std::logic_error si aucune expression)
em.detacherExpression();    // reprend l'expression sans la détruire
em.vider();                 // détruit l'expression courante
```

Le Singleton **possède** l'expression : ne faites jamais `delete em.getExpression()`.

| Qui | Utilisation du Singleton |
|---|---|
| Groupes 1 et 4 (saisie) | `setExpression(...)` avec l'expression saisie |
| Groupe 2 (sauvegarde) | sauvegarde `getExpression()`, chargement → `setExpression(...)` |
| Groupe 3 (IHM) | affichages et calcul sur `getExpression()` |
| Groupes 5 et 9 (grapheurs) | lisent `getExpression()`, font varier les variables, appellent `calculer()` |
| Groupe 7 (simplification) | remplace l'expression par sa version simplifiée |

## 5. Format texte commun : la notation polonaise inversée (NPI)

Utilisé par la saisie terminal (groupe 1), la saisie graphique (groupe 4) et les fichiers (groupe 2).
C'est exactement ce que produit `afficherNotationPolonaiseInversee()`.

- Les éléments sont séparés par **un espace**.
- Constante : nombre flottant, avec un `-` collé pour les négatifs : `5`, `2.5`, `-3`.
- Variable : un nom commençant par une lettre, qui n'est pas un nom d'opérateur : `x`, `y`, `vitesse`.
- Opérateurs binaires : `+` `-` `*` `/` et `^` (puissance).
- Opérateurs unaires (groupe 8) : `inv` (inverse), `neg` (opposé), `abs`, `ln`, `sq` (carré), `sqrt`.
- Exemple : `(5/2 + 4) * (-3 - 20)` ↔ `5 2 / 4 + -3 20 - *`
- Saisie terminal uniquement : l'utilisateur termine sa saisie par `p`.

## 6. Ce que chaque groupe fournit et utilise

Les noms ci-dessous sont des **propositions** : un groupe peut les changer en prévenant le groupe 10
et les groupes qui les utilisent.

### Groupe 6 : Variables (utilisé par 1, 2, 4, 5, 7, 9)

```cpp
// include/variables/Variable.h : feuille de l'arbre, comme Constante
class Variable : public Expression {
public:
    Variable(const string &nom);
    string getNom() const;
    float calculer() override;   // lit la valeur dans la table des symboles
};

// include/variables/TableSymboles.h (itération 2)
class TableSymboles {
public:
    static TableSymboles& getInstance();
    void setValeur(const string &nom, float valeur);
    float getValeur(const string &nom) const;   // exception si la variable n'existe pas
    bool existe(const string &nom) const;
};
```

Les grapheurs ont besoin de savoir quelles variables contient une expression : le groupe 6 ajoute
à `Expression` une méthode virtuelle `virtual void listerVariables(set<string> &noms)`
(vide par défaut, récursive dans les opérateurs). **Changement de la classe de base : à faire avec le groupe 10.**

### Groupe 8 : Extension des opérateurs (utilisé par 1, 2, 4, 7)

- `include/OperateurUnaire.h` : classe de base sur le modèle d'`OperateurBinaire` (possède son opérande,
  `GetOperande()`, `SetOperande()`, `DetacherOperande()`).
- Opérateurs unaires : `Inverse`, `Oppose`, `ValeurAbsolue`, `Logarithme`, `Carre`, `RacineCarree`.
- Opérateur binaire : `Puissance` (hérite d'`OperateurBinaire`).
- Symboles NPI : voir la section 5.

### Groupe 1 : Saisie dans un terminal (utilisé par 2 et 4)

```cpp
// include/saisie/ParseurNPI.h
class ParseurNPI {
public:
    // Construit l'expression à partir d'une chaîne NPI ("5 2 / 4 +"). Renvoie une expression créée avec new.
    static Expression* analyser(const string &npi);
    // Lit les éléments un par un sur le flux jusqu'à "p" (saisie terminal).
    static Expression* lireTerminal(istream &is = cin, ostream &os = cout);
};
```

Le parseur est **réutilisé** par le groupe 2 (chargement d'un fichier) et le groupe 4 (saisie graphique).

### Groupe 2 : Sauvegarde et chargement (utilisé par 3)

```cpp
// include/fichiers/Sauvegarde.h
class Sauvegarde {
public:
    static void sauvegarder(const string &cheminFichier);  // expression du Singleton, en NPI
    static void charger(const string &cheminFichier);      // ParseurNPI puis setExpression()
};
```

### Groupe 7 : Simplifications (utilisé par 3)

```cpp
// include/simplification/Simplificateur.h
class Simplificateur {
public:
    // Prend possession de e, renvoie l'expression simplifiée (créée/réutilisée avec new)
    static Expression* simplifier(Expression *e);
    static void simplifierExpressionCourante();  // via le Singleton
};
```

### Groupes 3, 4, 5, 9 : interfaces graphiques

- **Groupe 3 (IHM)** : `MainWindow` avec les menus *Fichier* (Sauvegarder, Charger, Quitter),
  *Édition* (Saisie, Affichage classique, Affichage NPI, Valeur, Graphe 2D, Graphe 3D) et
  *Outils* (Simplifier). Chaque action appelle la fonction du groupe concerné.
- **Groupe 4** : un widget de saisie qui construit l'expression (via `ParseurNPI` en itération 2)
  et la dépose dans le Singleton.
- **Groupes 5 et 9** : un widget `Grapheur2D` / `Grapheur3D` (modèle MVC) qui lit l'expression du
  Singleton, vérifie qu'elle contient 1 (2D) ou 2 (3D) variables, et la trace.
  Le groupe 3 les ouvre depuis le menu *Édition*.

## 7. Dépendances et ordre d'intégration

```mermaid
flowchart LR
    G10[10 Singleton + Expression] --> G6[6 Variables]
    G10 --> G8[8 Opérateurs]
    G6 --> G1[1 Saisie terminal]
    G8 --> G1
    G1 --> G2[2 Sauvegarde]
    G1 --> G4[4 Saisie graphique]
    G6 --> G5[5 Grapheur 2D]
    G6 --> G9[9 Grapheur 3D]
    G6 --> G7[7 Simplification]
    G2 --> G3[3 IHM]
    G4 --> G3
    G5 --> G3
    G9 --> G3
    G7 --> G3
```

Ordre d'intégration dans `main` : **6 et 8** → **1** → **2, 4, 7** → **5, 9** → **3**.
