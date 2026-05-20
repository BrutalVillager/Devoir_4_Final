#ifndef ARBREBINAIRE_H
#define ARBREBINAIRE_H

#include "arbre.h"

/**
 * @class ArbreBinaire
 * @brief Spécialisation d'Arbre limitant chaque noeud à au plus deux enfants.
 */
class ArbreBinaire : public Arbre {
private:
    ArbreBinaire* gauche; // Enfant gauche (nullptr si absent)
    ArbreBinaire* droite; // Enfant droite (nullptr si absent)

public:

    /**
     * @brief Construit un noeud feuille binaire avec la valeur donnée.
     * @param valeur Valeur entière à stocker dans le noeud.
     */
    ArbreBinaire(int valeur);

    /**
     * @brief Construit un noeud binaire avec ses deux enfants immédiats.
     * @param valeur Valeur entière à stocker dans ce noeud.
     * @param valeurGauche Valeur du noeud enfant gauche à créer.
     * @param valeurDroite Valeur du noeud enfant droit à créer.
     */
    ArbreBinaire(int valeur, int valeurGauche, int valeurDroite);


    /**
     * @brief Détruit ce noeud.
     */
    ~ArbreBinaire();


    /**
     * @brief Retourne l'enfant gauche de ce noeud.
     * @return Pointeur vers l'enfant gauche, ou nullptr s'il est absent.
     */
    ArbreBinaire* getGauche();

    /**
     * @brief Retourne l'enfant droit de ce noeud.
     * @return Pointeur vers l'enfant droit, ou nullptr s'il est absent.
     */
    ArbreBinaire* getDroite();


    /**
     * @brief Crée un nouvel enfant gauche avec la valeur donnée.
     * @param valeur Valeur entière du nouvel enfant gauche.
     */
    void creerGauche(int valeur);

    /**
     * @brief Remplace l'enfant gauche par un noeud existant.
     * @param gauche Pointeur vers le noeud à affecter comme enfant gauche.
     */
    void remplacerGauche(ArbreBinaire* gauche);


    /**
     * @brief Crée un nouvel enfant droit avec la valeur donnée.
     * @param valeur Valeur entière du nouvel enfant droit.
     */
    void creerDroite(int valeur);

    /**
     * @brief Remplace l'enfant droit par un noeud existant.
     * @param droite Pointeur vers le noeud à affecter comme enfant droit.
     */
    void remplacerDroite(ArbreBinaire* droite);


    /**
     * @brief Crée un enfant en remplissant d'abord le slot gauche, puis le droit.
     * @param valeur Valeur entière du nouvel enfant à créer.
     */
    void creezEnfant(int valeur);

    /**
     * @brief Rattache un noeud existant comme enfant, gauche en priorité.
     * @param enfant Pointeur vers le noeud à ajouter.
     */
    void ajouterEnfant(Arbre* enfant);
};

#endif // ARBREBINAIRE_H
