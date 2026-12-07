#include "../include/OperateurBinaire.h"

OperateurBinaire::OperateurBinaire(Expression *opg, Expression *opd)
{
    m_operandeDroit = opd;
    m_operandeGauche = opg;
}

OperateurBinaire::~OperateurBinaire()
{
    // L'operateur possede ses operandes
    delete m_operandeGauche;
    delete m_operandeDroit;
}

void OperateurBinaire::SetOperandeGauche(Expression * val)
{
    if (val != m_operandeGauche) {
        delete m_operandeGauche;
        m_operandeGauche = val;
    }
}

void OperateurBinaire::SetOperandeDroit(Expression * val)
{
    if (val != m_operandeDroit) {
        delete m_operandeDroit;
        m_operandeDroit = val;
    }
}

Expression * OperateurBinaire::DetacherOperandeGauche()
{
    Expression *operande = m_operandeGauche;
    m_operandeGauche = nullptr;
    return operande;
}

Expression * OperateurBinaire::DetacherOperandeDroit()
{
    Expression *operande = m_operandeDroit;
    m_operandeDroit = nullptr;
    return operande;
}
