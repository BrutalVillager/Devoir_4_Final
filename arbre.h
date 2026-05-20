#ifndef ARBRE_H
#define ARBRE_H

#include <iostream>
#include <vector>
#include <queue>

class Arbre
{
protected:
    bool erreur;
    std::string messageErreur;

private:
    int valeur;
    std::vector<Arbre*> enfants;
    Arbre* parent;

public:
    Arbre(int valeur);
    Arbre(int valeur, int* enfants, int tailleEnfants);
    ~Arbre();

    int getValeur();
    void setValeur(int valeur);

    void creezEnfant(int valeur);
    void ajouterEnfant(Arbre* enfant);
    void retirerEnfant(Arbre* enfant);
    std::vector<Arbre*>* getEnfants();
    int getProfondeur(Arbre* noeud);
    int getHauteur();
    std::vector<Arbre*>* getNoeudsProfondeur();
    std::vector<Arbre*>* getNoeudsLargeur();
    bool contientProfondeur(int valeur);
    bool contientLargeur(int valeur);
    int compteProfondeur(int valeur);
    int compteLargeur(int valeur);
    Arbre* trouverNoeudProfondeur(int valeur);
    Arbre* trouverNoeudLargeur(int valeur);
    std::vector<Arbre*>* trouverNoeudsProfondeur(int valeur);
    std::vector<Arbre*>* trouverNoeudsLargeur(int valeur);

    bool a_erreur();
    std::string getMessageErreur();
    void reinitialiserErreur();
};

#endif // ARBRE_H

//Mettre ListeLiee
