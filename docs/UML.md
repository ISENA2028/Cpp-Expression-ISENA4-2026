# Modèle UML

Modèle maintenu par le groupe 10, mis à jour à chaque intégration.
Légende : les classes marquées `<<à venir>>` sont celles prévues dans [INTERFACES.md](../INTERFACES.md)
et pas encore intégrées dans `main`.

## Diagramme de classes : Expression

```mermaid
classDiagram
    class Expression {
        <<abstract>>
        +afficherNotationClassique(ostream&)*
        +afficherNotationPolonaiseInversee(ostream&)*
        +calculer() float*
    }
    class Constante {
        -float m_valeur
        +Getvaleur() float
        +Setvaleur(float)
    }
    class OperateurBinaire {
        <<abstract>>
        #Expression* m_operandeGauche
        #Expression* m_operandeDroit
        +GetOperandeGauche() Expression*
        +SetOperandeGauche(Expression*)
        +DetacherOperandeGauche() Expression*
        +GetOperandeDroit() Expression*
        +SetOperandeDroit(Expression*)
        +DetacherOperandeDroit() Expression*
    }
    class OperateurUnaire {
        <<abstract, à venir>>
        #Expression* m_operande
    }
    class Variable {
        <<à venir>>
        -string m_nom
        +getNom() string
    }
    class TableSymboles {
        <<singleton, à venir>>
        +getInstance()$ TableSymboles&
        +setValeur(string, float)
        +getValeur(string) float
        +existe(string) bool
    }
    class ExpressionManager {
        <<singleton>>
        -Expression* expressionCourante
        -int totalExpressionsEvaluated
        +getInstance()$ ExpressionManager&
        +setExpression(Expression*)
        +getExpression() Expression*
        +aExpression() bool
        +detacherExpression() Expression*
        +vider()
        +calculer() float
        +getCompteur() int
        +afficherStatistiques()
    }

    Expression <|-- Constante
    Expression <|-- Variable
    Expression <|-- OperateurBinaire
    Expression <|-- OperateurUnaire
    OperateurBinaire *-- "2" Expression : possède
    OperateurUnaire *-- "1" Expression : possède
    OperateurBinaire <|-- Addition
    OperateurBinaire <|-- Soustraction
    OperateurBinaire <|-- Multiplication
    OperateurBinaire <|-- Division
    OperateurBinaire <|-- Puissance
    OperateurUnaire <|-- Inverse
    OperateurUnaire <|-- Oppose
    OperateurUnaire <|-- ValeurAbsolue
    OperateurUnaire <|-- Logarithme
    OperateurUnaire <|-- Carre
    OperateurUnaire <|-- RacineCarree
    ExpressionManager *-- "0..1" Expression : expression courante
    Variable ..> TableSymboles : lit la valeur
```

## Diagramme de classes : IHM et services

```mermaid
classDiagram
    class MainWindow {
        <<QMainWindow, groupe 3>>
        -QMenu* menuFichier
        -QMenu* menuEdition
        -QMenu* menuOutils
        +sauvegarder()
        +charger()
        +saisir()
        +afficherClassique()
        +afficherNPI()
        +afficherValeur()
        +afficherGraphe2D()
        +afficherGraphe3D()
        +simplifier()
    }
    class SaisieWidget {
        <<QWidget, groupe 4>>
    }
    class Grapheur2D {
        <<QWidget + QChart, groupe 5>>
    }
    class Grapheur3D {
        <<QWidget + Q3DSurface, groupe 9>>
    }
    class ParseurNPI {
        <<groupe 1>>
        +analyser(string)$ Expression*
        +lireTerminal(istream&, ostream&)$ Expression*
    }
    class Sauvegarde {
        <<groupe 2>>
        +sauvegarder(string)$
        +charger(string)$
    }
    class Simplificateur {
        <<groupe 7>>
        +simplifier(Expression*)$ Expression*
        +simplifierExpressionCourante()$
    }
    class ExpressionManager {
        <<singleton, groupe 10>>
    }

    MainWindow ..> Sauvegarde : Fichier
    MainWindow ..> SaisieWidget : Édition > Saisie
    MainWindow ..> Grapheur2D : Édition > Graphe 2D
    MainWindow ..> Grapheur3D : Édition > Graphe 3D
    MainWindow ..> Simplificateur : Outils
    MainWindow ..> ExpressionManager : affichages, valeur
    SaisieWidget ..> ParseurNPI
    Sauvegarde ..> ParseurNPI : chargement
    SaisieWidget ..> ExpressionManager : setExpression
    Sauvegarde ..> ExpressionManager
    Simplificateur ..> ExpressionManager
    Grapheur2D ..> ExpressionManager : getExpression
    Grapheur3D ..> ExpressionManager : getExpression
```

## Diagramme de séquence : saisie, affichage et calcul (implémenté dans `src/main.cpp`)

```mermaid
sequenceDiagram
    actor Utilisateur
    participant Main as main / IHM
    participant EM as ExpressionManager
    participant Mul as Multiplication
    participant Add as Addition
    participant C as Constantes

    Utilisateur->>Main: lance le programme
    Main->>Mul: new Multiplication(new Constante(34), new Addition(...))
    Main->>EM: getInstance()
    Main->>EM: setExpression(mul)
    Main->>EM: getExpression()
    EM-->>Main: mul
    Main->>Mul: afficherNotationClassique(cout)
    Mul->>C: afficherNotationClassique(cout)
    Mul->>Add: afficherNotationClassique(cout)
    Add->>C: afficherNotationClassique(cout)
    Main->>EM: calculer()
    EM->>Mul: calculer()
    Mul->>C: calculer()
    Mul->>Add: calculer()
    Add->>C: calculer()
    Add-->>Mul: 50
    Mul-->>EM: 1700
    EM-->>Main: 1700 (compteur + 1)
    Main->>EM: setExpression(nouvelle)
    EM->>Mul: delete (détruit tout l'arbre)
```

## Diagramme de séquence : chargement d'un fichier (itération 2)

```mermaid
sequenceDiagram
    actor Utilisateur
    participant IHM as MainWindow
    participant S as Sauvegarde
    participant P as ParseurNPI
    participant EM as ExpressionManager

    Utilisateur->>IHM: Fichier > Charger
    IHM->>S: charger(chemin)
    S->>S: lit la ligne NPI du fichier
    S->>P: analyser("5 2 / 4 + -3 20 - *")
    P-->>S: expression (new)
    S->>EM: setExpression(expression)
    Utilisateur->>IHM: Édition > Valeur
    IHM->>EM: calculer()
    EM-->>IHM: -149.5
```
