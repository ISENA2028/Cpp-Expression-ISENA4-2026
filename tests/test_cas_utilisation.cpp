// Tests des cas d'utilisation du projet Expression.
// Lancer avec `ctest` (ou directement l'exécutable tests_expression).

#include <cmath>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

#include "../include/Constante.h"
#include "../include/operateurs/Addition.h"
#include "../include/operateurs/Division.h"
#include "../include/operateurs/Multiplication.h"
#include "../include/operateurs/Soustraction.h"
#include "../include/ExpressionManager.h"

using namespace std;

static int nbEchecs = 0;
static int nbTests = 0;

static void verifier(bool condition, const string &nom)
{
    nbTests++;
    if (condition) {
        cout << "[OK]    " << nom << endl;
    } else {
        cout << "[ECHEC] " << nom << endl;
        nbEchecs++;
    }
}

static void verifierTexte(const string &obtenu, const string &attendu, const string &nom)
{
    verifier(obtenu == attendu, nom + " -> \"" + obtenu + "\"" +
                                    (obtenu == attendu ? "" : " (attendu \"" + attendu + "\")"));
}

static void verifierValeur(float obtenu, float attendu, const string &nom)
{
    verifier(std::fabs(obtenu - attendu) < 1e-5f, nom + " -> " + to_string(obtenu));
}

static string classique(Expression &e)
{
    ostringstream os;
    e.afficherNotationClassique(os);
    return os.str();
}

static string polonaise(Expression &e)
{
    ostringstream os;
    e.afficherNotationPolonaiseInversee(os);
    return os.str();
}

int main()
{
    // Cas 1 à 3 : création (avec new : chaque opérateur possède ses opérandes)
    Constante c1(2);
    Addition *add1 = new Addition(new Constante(2), new Constante(3));
    Multiplication *mul1 = new Multiplication(add1, new Constante(5));

    // Cas 4 à 6 : affichage notation classique
    verifierTexte(classique(c1), "2", "Cas 4 : afficher 2");
    verifierTexte(classique(*add1), "(2 + 3)", "Cas 5 : afficher 2+3");
    verifierTexte(classique(*mul1), "((2 + 3) * 5)", "Cas 6 : afficher (2+3)*5");

    // Cas 7 à 9 : calcul
    verifierValeur(c1.calculer(), 2, "Cas 7 : calculer 2");
    verifierValeur(add1->calculer(), 5, "Cas 8 : calculer 2+3");
    verifierValeur(mul1->calculer(), 25, "Cas 9 : calculer (2+3)*5");

    // Notation polonaise inversée
    verifierTexte(polonaise(c1), "2", "NPI : 2");
    verifierTexte(polonaise(*add1), "2 3 +", "NPI : 2+3");
    verifierTexte(polonaise(*mul1), "2 3 + 5 *", "NPI : (2+3)*5");

    delete mul1; // détruit aussi add1 et les constantes

    // Exemple du sujet : (5/2 + 4) * (-3 - 20)
    Multiplication sujet(
        new Addition(new Division(new Constante(5), new Constante(2)), new Constante(4)),
        new Soustraction(new Constante(-3), new Constante(20)));

    verifierTexte(classique(sujet), "(((5 / 2) + 4) * (-3 - 20))", "Sujet : notation classique");
    verifierTexte(polonaise(sujet), "5 2 / 4 + -3 20 - *", "Sujet : notation polonaise inversée");
    verifierValeur(sujet.calculer(), -149.5f, "Sujet : valeur");

    // Division par zéro
    Division divZero(new Constante(5), new Constante(0));
    bool exceptionLevee = false;
    try {
        divZero.calculer();
    } catch (const runtime_error &) {
        exceptionLevee = true;
    }
    verifier(exceptionLevee, "Division par zéro lève une exception");

    // Singleton ExpressionManager
    ExpressionManager &managerA = ExpressionManager::getInstance();
    ExpressionManager &managerB = ExpressionManager::getInstance();
    verifier(&managerA == &managerB, "Singleton : getInstance() renvoie toujours le meme objet");

    // afficherStatistiques() ecrit sur cout : on capture la sortie pour la verifier
    ostringstream capture;
    streambuf *ancienBuffer = cout.rdbuf(capture.rdbuf());
    managerA.afficherStatistiques();
    managerA.incrementerCompteur();
    managerB.afficherStatistiques();
    cout.rdbuf(ancienBuffer);
    verifier(capture.str() ==
             "[Singleton] Evaluated expressions count: 0\n"
             "[Singleton] Evaluated expressions count: 1\n",
             "Singleton : le compteur est partage entre les acces");

    cout << endl << (nbTests - nbEchecs) << "/" << nbTests << " tests réussis" << endl;
    return nbEchecs == 0 ? 0 : 1;
}
