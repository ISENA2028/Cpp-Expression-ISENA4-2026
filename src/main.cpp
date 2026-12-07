// Application Qt en console : demonstration des classes Expression et du Singleton.

#include <QCoreApplication>

#include <iostream>

using namespace std;

#include "../include/Constante.h"
#include "../include/ExpressionManager.h" // Singleton : acces a l'expression courante
#include "../include/operateurs/Addition.h"
#include "../include/operateurs/Division.h"
#include "../include/operateurs/Multiplication.h"
#include "../include/operateurs/Soustraction.h"

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    // Les expressions se creent avec new : chaque operateur possede ses operandes
    // Cas d'utilisation : creation de 34 * (20 + 30)
    Expression *expression = new Multiplication(
        new Constante(34),
        new Addition(new Constante(20), new Constante(30)));

    // L'expression est confiee au Singleton : tous les groupes y accedent par lui
    ExpressionManager &manager = ExpressionManager::getInstance();
    manager.setExpression(expression);

    // N'importe ou dans le programme, on recupere la meme expression
    Expression *courante = ExpressionManager::getInstance().getExpression();

    cout << "Notation classique          : ";
    courante->afficherNotationClassique(cout);
    cout << endl;

    cout << "Notation polonaise inversee : ";
    courante->afficherNotationPolonaiseInversee(cout);
    cout << endl;

    cout << "Valeur                      : " << manager.calculer() << endl;

    // Exemple du sujet : (5/2 + 4) * (-3 - 20). L'ancienne expression est detruite.
    manager.setExpression(new Multiplication(
        new Addition(new Division(new Constante(5), new Constante(2)), new Constante(4)),
        new Soustraction(new Constante(-3), new Constante(20))));

    cout << endl << "Exemple du sujet            : ";
    manager.getExpression()->afficherNotationClassique(cout);
    cout << " = " << manager.calculer() << endl;

    manager.afficherStatistiques();

    // Pas d'app.exec() : programme console qui se termine apres la demonstration
    return 0;
}
