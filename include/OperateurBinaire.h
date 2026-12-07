#ifndef OPERATEURBINAIRE_H
#define OPERATEURBINAIRE_H

#include "Expression.h"


// Operateur a deux operandes. Il POSSEDE ses operandes : ils sont detruits
// avec lui. Les operandes doivent donc etre crees avec new.
class OperateurBinaire : public Expression
{
    public:
        OperateurBinaire(Expression *opg, Expression *opd);
        virtual ~OperateurBinaire();

        Expression * GetOperandeGauche() { return m_operandeGauche; }
        Expression * GetOperandeDroit() { return m_operandeDroit; }

        // Remplace un operande : l'ancien est detruit
        void SetOperandeGauche(Expression * val);
        void SetOperandeDroit(Expression * val);

        // Retire un operande SANS le detruire et le rend a l'appelant
        // (utile pour deplacer un sous-arbre, ex. simplification "a + 0" -> "a")
        Expression * DetacherOperandeGauche();
        Expression * DetacherOperandeDroit();

    protected:

        Expression * m_operandeGauche;
        Expression * m_operandeDroit;
};

#endif // OPERATEURBINAIRE_H
