// Tests unitaires du ParseurNPI (groupe 1).
// Lancer avec `ctest` (ou directement l'executable tests_parseur_npi).

#include <cmath>
#include <iostream>
#include <sstream>
#include <string>

#include "ExpressionManager.h"
#include "saisie/ParseurNPI.h"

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
    // --- analyser() : constante seule ---
    {
        Expression *e = ParseurNPI::analyser("42.5");
        verifier(e != nullptr, "analyser : constante flottante non nulle");
        if (e != nullptr) {
            verifierValeur(e->calculer(), 42.5f, "analyser : constante 42.5");
            delete e;
        }
    }

    // --- analyser() : exemple du sujet (5/2 + 4) * (-3 - 20) ---
    {
        Expression *e = ParseurNPI::analyser("5 2 / 4 + -3 20 - *");
        verifier(e != nullptr, "analyser : exemple du sujet non nul");
        if (e != nullptr) {
            verifierTexte(classique(*e), "(((5 / 2) + 4) * (-3 - 20))", "analyser : notation classique");
            verifierTexte(polonaise(*e), "5 2 / 4 + -3 20 - *", "analyser : notation NPI");
            verifierValeur(e->calculer(), -149.5f, "analyser : valeur -149.5");
            delete e;
        }
    }

    // --- lireTerminal() : saisie terminee par 'p' ---
    {
        istringstream entree("5 2 / 4 + -3 20 - * p");
        ostringstream sortie;
        Expression *e = ParseurNPI::lireTerminal(entree, sortie);
        verifier(e != nullptr, "lireTerminal : exemple du sujet non nul");
        if (e != nullptr) {
            verifierTexte(classique(*e), "(((5 / 2) + 4) * (-3 - 20))", "lireTerminal : notation classique");
            verifierTexte(polonaise(*e), "5 2 / 4 + -3 20 - *", "lireTerminal : notation NPI");
            verifierValeur(e->calculer(), -149.5f, "lireTerminal : valeur -149.5");
            delete e;
        }
    }

    // --- lireTerminal() : compatibilite notation dc (_20 _3) ---
    {
        istringstream entree("5 2 / 4 + _20 _3 + * p");
        ostringstream sortie;
        Expression *e = ParseurNPI::lireTerminal(entree, sortie);
        verifier(e != nullptr, "lireTerminal (dc) : expression non nulle");
        if (e != nullptr) {
            verifierValeur(e->calculer(), -149.5f, "lireTerminal (dc) : valeur -149.5");
            delete e;
        }
    }

    // --- Integration avec le Singleton ExpressionManager ---
    {
        ExpressionManager &manager = ExpressionManager::getInstance();
        Expression *e = ParseurNPI::analyser("34 20 30 + *");
        manager.setExpression(e);
        verifier(manager.aExpression(), "Singleton : expression saisie deposee");
        verifierValeur(manager.calculer(), 1700.0f, "Singleton : calcul 34 * (20 + 30) = 1700");
        manager.vider();
    }

    // --- Cas d'erreur (doivent renvoyer nullptr sans fuite memoire) ---
    verifier(ParseurNPI::analyser("") == nullptr, "Erreur : chaine vide");
    verifier(ParseurNPI::analyser("   ") == nullptr, "Erreur : espaces uniquement");
    verifier(ParseurNPI::analyser("5 +") == nullptr, "Erreur : operande manquant");
    verifier(ParseurNPI::analyser("+") == nullptr, "Erreur : operateur seul");
    verifier(ParseurNPI::analyser("5 2") == nullptr, "Erreur : operateur manquant (2 valeurs restantes)");
    verifier(ParseurNPI::analyser("5 2 + 3") == nullptr, "Erreur : operande en trop");
    verifier(ParseurNPI::analyser("5 abc +") == nullptr, "Erreur : token invalide");
    verifier(ParseurNPI::analyser("5 2abc +") == nullptr, "Erreur : nombre mal forme");

    cout << endl << (nbTests - nbEchecs) << "/" << nbTests << " tests ParseurNPI reussis" << endl;
    return nbEchecs == 0 ? 0 : 1;
}
