#include "saisie/ParseurNPI.h"

#include "Constante.h"
#include "operateurs/Addition.h"
#include "operateurs/Division.h"
#include "operateurs/Multiplication.h"
#include "operateurs/Soustraction.h"

// Decoupe une chaine en liste de mots separes par des espaces
vector<string> ParseurNPI::decouperMots(const string &texte)
{
    vector<string> mots;
    string motCourant = "";

    for (char c : texte) {
        if (c == ' ' || c == '\t' || c == '\n' || c == '\r') {
            if (!motCourant.empty()) {
                mots.push_back(motCourant);
                motCourant = "";
            }
        } else {
            motCourant += c;
        }
    }

    if (!motCourant.empty()) {
        mots.push_back(motCourant);
    }

    return mots;
}

// Verifie si un mot represente un nombre valide (ex: "5", "2.5", "-3", "_3")
bool ParseurNPI::estNombre(const string &mot)
{
    if (mot.empty()) {
        return false;
    }

    size_t debut = 0;
    if (mot[0] == '-' || mot[0] == '_') {
        debut = 1;
    }

    bool aUnChiffre = false;
    bool aUnPoint = false;

    for (size_t i = debut; i < mot.size(); i++) {
        char c = mot[i];
        if (c >= '0' && c <= '9') {
            aUnChiffre = true;
        } else if (c == '.' && !aUnPoint) {
            aUnPoint = true;
        } else {
            return false;
        }
    }

    return aUnChiffre;
}

// Supprime toutes les expressions encore dans la pile (evite les fuites memoire en cas d'erreur)
void ParseurNPI::viderPile(vector<Expression*> &pile)
{
    for (size_t i = 0; i < pile.size(); i++) {
        delete pile[i];
    }
    pile.clear();
}

// Construit l'arbre d'Expression a partir d'une liste de mots en NPI
Expression* ParseurNPI::construireExpression(const vector<string> &mots)
{
    vector<Expression*> pile;

    for (size_t i = 0; i < mots.size(); i++) {
        string mot = mots[i];

        if (mot == "+" || mot == "-" || mot == "*" || mot == "/") {
            // Il faut au moins 2 operandes dans la pile
            if (pile.size() < 2) {
                viderPile(pile);
                return nullptr;
            }

            Expression *opd = pile.back();
            pile.pop_back();
            Expression *opg = pile.back();
            pile.pop_back();

            if (mot == "+") {
                pile.push_back(new Addition(opg, opd));
            } else if (mot == "-") {
                pile.push_back(new Soustraction(opg, opd));
            } else if (mot == "*") {
                pile.push_back(new Multiplication(opg, opd));
            } else {
                pile.push_back(new Division(opg, opd));
            }
        } else if (estNombre(mot)) {
            // Compatibilite avec la notation dc ("_3" -> "-3")
            if (mot[0] == '_') {
                mot[0] = '-';
            }
            float valeur = stof(mot);
            pile.push_back(new Constante(valeur));
        } else {
            // Mot inconnu ou invalide
            viderPile(pile);
            return nullptr;
        }
    }

    // A la fin, il doit rester exactement 1 expression dans la pile
    if (pile.size() != 1) {
        viderPile(pile);
        return nullptr;
    }

    return pile[0];
}

Expression* ParseurNPI::analyser(const string &npi)
{
    vector<string> mots = decouperMots(npi);
    return construireExpression(mots);
}

Expression* ParseurNPI::lireTerminal(istream &is, ostream &os)
{
    os << "Entrez une expression en notation polonaise inversee (terminez par 'p') : ";

    vector<string> mots;
    string ligne;
    bool termine = false;

    while (!termine && getline(is, ligne)) {
        vector<string> motsLigne = decouperMots(ligne);
        for (size_t i = 0; i < motsLigne.size(); i++) {
            if (motsLigne[i] == "p") {
                termine = true;
                break;
            }
            mots.push_back(motsLigne[i]);
        }
    }

    return construireExpression(mots);
}
