#ifndef ARBRE_H
#define ARBRE_H

#include <iostream>
#include <vector>
#include <queue>

/**
 * @class Arbre
 * @brief Représente un arbre n-aire dont chaque noeud contient une valeur entière.
 */
class Arbre
{
protected:
    bool erreur; // Indique si une erreur s'est produite
    std::string messageErreur; // Description de l'erreur

private:
    int valeur; // Valeur (entière) stockée dans un noeud
    std::vector<Arbre*> enfants; // Pointeurs vers les noeuds enfants
    Arbre* parent; // Pointeur vers le noeud parent

public:

    /**
     * @brief Construit un noeud avec la valeur donnée
     * @param valeur Valeur (entière) stockée dans un noeud
     */
    Arbre(int valeur);

    /**
     * @brief Construit un noeud avec la valeur donnée et crée ses enfants immédiats.
     * @param valeur Valeur entière à stocker dans le noeud.
     * @param enfants Tableau des valeurs à donner aux enfants directs.
     * @param tailleEnfants  Nombre d'éléments dans le tableau enfants.
     */
    Arbre(int valeur, int* enfants, int tailleEnfants);

    /**
     * @brief Détruit le noeud et toute sa descendance.
     */
    ~Arbre();


    /**
     * @brief Retourne la valeur stockée dans ce noeud.
     * @return Valeur entière du noeud.
     */
    int getValeur();

    /**
     * @brief Remplace la valeur stockée dans ce noeud.
     * @param valeur Nouvelle valeur entière.
     */
    void setValeur(int valeur);


    /**
     * @brief Crée un nouveau noeud enfant avec la valeur donnée et l'ajoute à ce noeud.
     * @param valeur Valeur entière du nouvel enfant à créer.
     */
    void creezEnfant(int valeur);

    /**
     * @brief Rattache un noeud existant comme enfant direct de ce noeud.
     * @param enfant Pointeur vers le noeud à ajouter.
     */
    void ajouterEnfant(Arbre* enfant);

    /**
     * @brief Enlève un enfant direct de ce noeud sans le détruire.
     * @param enfant Pointeur vers le noeud à enlever.
     */
    void retirerEnfant(Arbre* enfant);

    /**
     * @brief Retourne une copie de la liste des enfants.
     * @return Pointeur vers un nouveau vecteur contenant les enfants.
     */
    std::vector<Arbre*>* getEnfants();

    /**
     * @brief Calcule la profondeur d'un noeud donné par rapport à ce noeud (racine).
     * @param noeud Pointeur vers le noeud dont on cherche la profondeur.
     * @return Profondeur du noeud (ou 0 en cas d'erreur).
     */
    int getProfondeur(Arbre* noeud);

    /**
     * @brief Calcule la hauteur du "sous-arbre" attaché à ce noeud.
     * @return Hauteur du "sous-arbre".
     */
    int getHauteur();

    /**
     * @brief Retourne tous les noeuds du "sous-arbre" en ordre de parcours en profondeur.
     * @return Pointeur vers un vecteur de noeuds dans l'ordre profondeur d'abord.
     */
    std::vector<Arbre*>* getNoeudsProfondeur();

    /**
     * @brief Retourne tous les noeuds du "sous-arbre" en ordre de parcours en largeur.
     * @return Pointeur vers un vecteur de noeuds dans l'ordre largeur d'abord.
     */
    std::vector<Arbre*>* getNoeudsLargeur();

    /**
     * @brief Vérifie si la valeur donnée est présente dans le "sous-arbre"(parcours profondeur).
     * @param valeur Valeur entière à rechercher.
     * @return true si au moins un noeud contient cette valeur, false sinon.
     */
    bool contientProfondeur(int valeur);

    /**
     * @brief Vérifie si la valeur donnée est présente dans le "sous-arbre" (parcours largeur).
     * @param valeur Valeur entière à rechercher.
     * @return true si au moins un noeud contient cette valeur, false sinon.
     */
    bool contientLargeur(int valeur);

    /**
     * @brief Compte le nombre de noeuds ayant la valeur donnée (parcours profondeur).
     * @param valeur Valeur entière à compter.
     * @return Nombre d'occurrences de la valeur dans le "sous-arbre" .
     */
    int compteProfondeur(int valeur);

    /**
     * @brief Compte le nombre de noeuds ayant la valeur donnée (parcours Largeur).
     * @param valeur Valeur entière à compter.
     * @return Nombre d'occurrences de la valeur dans le "sous-arbre".
     */
    int compteLargeur(int valeur);

    /**
     * @brief Retourne le premier noeud trouvé ayant la valeur donnée (parcours profondeur).
     * @param valeur Valeur entière à rechercher.
     * @return Pointeur vers le premier noeud correspondant (ou nullptr si absent).
     */
    Arbre* trouverNoeudProfondeur(int valeur);

    /**
     * @brief Retourne le premier noeud trouvé ayant la valeur donnée (parcours largeur).
     * @param valeur Valeur entière à rechercher.
     * @return Pointeur vers le premier noeud correspondant (ou nullptr si absent).
     */
    Arbre* trouverNoeudLargeur(int valeur);

    /**
     * @brief Retourne tous les noeuds ayant la valeur donnée (parcours profondeur).
     * @param valeur Valeur entière à rechercher.
     * @return Pointeur vers un vecteur de tous les noeuds correspondants.
     */
    std::vector<Arbre*>* trouverNoeudsProfondeur(int valeur);

    /**
     * @brief Retourne tous les noeuds ayant la valeur donnée (parcours largeur).
     * @param valeur Valeur entière à rechercher.
     * @return Pointeur vers un vecteur de tous les noeuds correspondants.
     */
    std::vector<Arbre*>* trouverNoeudsLargeur(int valeur);


    /**
     * @brief Indique si une erreur s'est produite lors du dernier appel.
     * @return true si le drapeau d'erreur est actif (false sinon).
     */
    bool a_erreur();

    /**
     * @brief Retourne le message décrivant la dernière erreur survenue.
     * @return Chaîne de caractères du message d'erreur (vide si aucune erreur).
     */
    std::string getMessageErreur();

    /**
     * @brief Réinitialise le drapeau d'erreur et efface le message d'erreur.
     */
    void reinitialiserErreur();
};

#endif // ARBRE_H

//Mettre ListeLiee
