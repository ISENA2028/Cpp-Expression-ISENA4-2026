#ifndef PARSEURNPI_H
#define PARSEURNPI_H

#include <iostream>
#include <string>
#include <vector>

#include "Expression.h"

using namespace std;

// Parseur d'expressions en Notation Polonaise Inversee (NPI) - Groupe 1.
// Reutilise par le groupe 2 (chargement de fichier) et le groupe 4 (saisie graphique).
class ParseurNPI
{
    public:
        // Construit l'expression a partir d'une chaine NPI (ex. "5 2 / 4 +").
        // Renvoie une expression creee avec new, ou nullptr si l'entree est invalide.
        static Expression* analyser(const string &npi);

        // Lit les elements sur le flux jusqu'a "p" (saisie terminal).
        // Renvoie une expression creee avec new, ou nullptr si l'entree est invalide.
        static Expression* lireTerminal(istream &is = cin, ostream &os = cout);

    private:
        static vector<string> decouperMots(const string &texte);
        static bool estNombre(const string &mot);
        static Expression* construireExpression(const vector<string> &mots);
        static void viderPile(vector<Expression*> &pile);
};

#endif // PARSEURNPI_H
