// Tests d'integration (groupe 10) : utilisation de l'expression partagee via le
// Singleton ExpressionManager, comme le feront les differents groupes.
// A completer a chaque integration d'iteration (v1, v2).
// Lancer avec `ctest` (ou directement l'executable tests_integration).

#include <cmath>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

#include "../include/Constante.h"
#include "../include/ExpressionManager.h"
#include "../include/operateurs/Addition.h"
#include "../include/operateurs/Division.h"
#include "../include/operateurs/Multiplication.h"
#include "../include/operateurs/Soustraction.h"

using namespace std;

static int nbEchecs = 0;
static int nbTests = 0;

static void verifier(bool condition, const string &nom)
{
    nbTests++;
    cout << (condition ? "[OK]    " : "[ECHEC] ") << nom << endl;
    if (!condition) {
        nbEchecs++;
    }
}

static bool egal(float a, float b)
{
    return std::fabs(a - b) < 1e-5f;
}

static string classique(Expression *e)
{
    ostringstream os;
    e->afficherNotationClassique(os);
    return os.str();
}

// Expression "espion" : compte ses destructions pour verifier la gestion memoire
static int nbDestructions = 0;
class ExpressionEspion : public Constante
{
    public:
        ExpressionEspion(float v) : Constante(v) {}
        ~ExpressionEspion() override { nbDestructions++; }
};

int main()
{
    ExpressionManager &manager = ExpressionManager::getInstance();

    // --- Etat initial ---
    verifier(!manager.aExpression(), "Au depart, aucune expression courante");
    verifier(manager.getExpression() == nullptr, "getExpression() renvoie nullptr sans expression");
    bool exceptionLevee = false;
    try {
        manager.calculer();
    } catch (const logic_error &) {
        exceptionLevee = true;
    }
    verifier(exceptionLevee, "calculer() sans expression leve une exception");

    // --- Un groupe depose une expression, un autre la recupere ---
    Expression *saisie = new Addition(new Constante(2), new Constante(3));
    manager.setExpression(saisie);
    verifier(ExpressionManager::getInstance().getExpression() == saisie,
             "L'expression deposee est celle recuperee ailleurs");
    int compteurAvant = manager.getCompteur();
    verifier(egal(manager.calculer(), 5), "calculer() via le Singleton : 2 + 3 = 5");
    verifier(manager.getCompteur() == compteurAvant + 1, "calculer() incremente le compteur");

    // --- Remplacer l'expression detruit l'ancienne (et tout son arbre) ---
    nbDestructions = 0;
    manager.setExpression(new Addition(new ExpressionEspion(1), new ExpressionEspion(2)));
    manager.setExpression(new Constante(7));
    verifier(nbDestructions == 2, "Remplacer l'expression detruit l'ancien arbre");

    manager.setExpression(manager.getExpression());
    verifier(manager.aExpression() && egal(manager.calculer(), 7),
             "Redonner la meme expression ne la detruit pas");

    // --- detacherExpression rend l'expression sans la detruire ---
    nbDestructions = 0;
    manager.setExpression(new ExpressionEspion(9));
    Expression *recuperee = manager.detacherExpression();
    verifier(nbDestructions == 0 && !manager.aExpression(),
             "detacherExpression() ne detruit pas et vide le Singleton");
    delete recuperee;
    verifier(nbDestructions == 1, "L'appelant devient proprietaire de l'expression detachee");

    // --- vider() detruit l'expression courante ---
    nbDestructions = 0;
    manager.setExpression(new ExpressionEspion(4));
    manager.vider();
    verifier(nbDestructions == 1 && !manager.aExpression(), "vider() detruit l'expression courante");

    // --- Scenario groupe 7 (simplification) : (10 + 30) * x -> 40 * x ---
    Multiplication *racine = new Multiplication(new Addition(new Constante(10), new Constante(30)),
                                                new Constante(2));
    manager.setExpression(racine);
    float valeurSousArbre = racine->GetOperandeGauche()->calculer();
    racine->SetOperandeGauche(new Constante(valeurSousArbre)); // l'ancienne addition est detruite
    verifier(classique(manager.getExpression()) == "(40 * 2)",
             "Simplification d'un sous-arbre dans l'expression partagee");

    // --- Detacher un operande pour le remonter : (a + 0) -> a ---
    nbDestructions = 0;
    Addition *plusZero = new Addition(new ExpressionEspion(6), new Constante(0));
    Expression *a = plusZero->DetacherOperandeGauche();
    delete plusZero;
    verifier(nbDestructions == 0, "DetacherOperandeGauche() ne detruit pas l'operande");
    manager.setExpression(a);
    verifier(egal(manager.calculer(), 6), "L'operande detache devient l'expression courante");

    // --- Scenario groupe 2 (sauvegarde) : ecrire l'expression en NPI dans un flux ---
    manager.setExpression(new Multiplication(
        new Addition(new Division(new Constante(5), new Constante(2)), new Constante(4)),
        new Soustraction(new Constante(-3), new Constante(20))));
    ostringstream fichier; // remplace un ofstream dans le test
    manager.getExpression()->afficherNotationPolonaiseInversee(fichier);
    verifier(fichier.str() == "5 2 / 4 + -3 20 - *", "Sauvegarde en NPI de l'expression partagee");
    verifier(egal(manager.calculer(), -149.5f), "Valeur de l'exemple du sujet via le Singleton");

    manager.vider();

    cout << endl << (nbTests - nbEchecs) << "/" << nbTests << " tests d'integration reussis" << endl;
    return nbEchecs == 0 ? 0 : 1;
}
