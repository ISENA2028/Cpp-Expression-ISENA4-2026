#ifndef EXPRESSION_H
#define EXPRESSION_H

#include <iostream>
using namespace std;

// Classe de base abstraite de tous les noeuds de l'arbre d'expression.
//
// Regle de propriete (voir INTERFACES.md) :
//   - une expression se cree avec new ;
//   - un operateur possede ses operandes et les detruit dans son destructeur ;
//   - un noeud n'a qu'un seul parent (ne jamais mettre le meme pointeur a deux endroits).
class Expression
{
    public:
        Expression();
        virtual ~Expression();

        // Pas de copie : deux copies se partageraient les memes operandes
        Expression(const Expression &) = delete;
        Expression& operator=(const Expression &) = delete;

        virtual void afficherNotationClassique(ostream &os = cout) = 0;
        virtual void afficherNotationPolonaiseInversee(ostream &os = cout) = 0;
        virtual float calculer() = 0;

    protected:

    private:
};

#endif // EXPRESSION_H
