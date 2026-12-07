#ifndef EXPRESSION_MANAGER_H
#define EXPRESSION_MANAGER_H

#include <iostream>
#include <stdexcept>

#include "Expression.h"

// Singleton (groupe 10) : acces simplifie a L'expression courante du programme,
// partagee par tous les groupes (saisie, sauvegarde, IHM, grapheurs, simplification...).
//
// Utilisation :
//     ExpressionManager &em = ExpressionManager::getInstance();
//     em.setExpression(new Addition(new Constante(2), new Constante(3)));
//     if (em.aExpression()) {
//         em.getExpression()->afficherNotationClassique(cout);
//     }
//
// Le singleton POSSEDE l'expression qu'on lui donne : il la detruit quand on la
// remplace, quand on appelle vider(), ou a la fin du programme.
class ExpressionManager {
private:
    Expression *expressionCourante{nullptr};
    int totalExpressionsEvaluated{0};

    ExpressionManager() = default;
    ~ExpressionManager() { delete expressionCourante; }

public:
    ExpressionManager(const ExpressionManager&) = delete;
    ExpressionManager& operator=(const ExpressionManager&) = delete;

    static ExpressionManager& getInstance() {
        static ExpressionManager instance;
        return instance;
    }

    // --- Expression courante ---

    // Remplace l'expression courante (l'ancienne est detruite). nullptr = aucune.
    void setExpression(Expression *expression) {
        if (expression != expressionCourante) {
            delete expressionCourante;
            expressionCourante = expression;
        }
    }

    // Expression courante, ou nullptr s'il n'y en a pas. Le singleton en reste proprietaire.
    Expression* getExpression() const {
        return expressionCourante;
    }

    bool aExpression() const {
        return expressionCourante != nullptr;
    }

    // Rend l'expression a l'appelant SANS la detruire (il en devient proprietaire)
    Expression* detacherExpression() {
        Expression *expression = expressionCourante;
        expressionCourante = nullptr;
        return expression;
    }

    // Detruit l'expression courante
    void vider() {
        setExpression(nullptr);
    }

    // Calcule l'expression courante et compte le calcul.
    // Leve std::logic_error s'il n'y a pas d'expression.
    float calculer() {
        if (expressionCourante == nullptr) {
            throw std::logic_error("ExpressionManager : aucune expression courante");
        }
        float valeur = expressionCourante->calculer();
        incrementerCompteur();
        return valeur;
    }

    // --- Statistiques ---

    void incrementerCompteur() {
        totalExpressionsEvaluated++;
    }

    int getCompteur() const {
        return totalExpressionsEvaluated;
    }

    void afficherStatistiques() const {
        std::cout << "[Singleton] Evaluated expressions count: "
                  << totalExpressionsEvaluated << std::endl;
    }
};

#endif
