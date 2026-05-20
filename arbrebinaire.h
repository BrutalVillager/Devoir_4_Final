#ifndef ARBREBINAIRE_H
#define ARBREBINAIRE_H

#include "arbre.h"

class ArbreBinaire : public Arbre {
private:
    ArbreBinaire* gauche;
    ArbreBinaire* droite;

public:
    ArbreBinaire(int valeur);
    ArbreBinaire(int valeur, int valeurGauche, int valeurDroite);

    ~ArbreBinaire();

    ArbreBinaire* getGauche();
    ArbreBinaire* getDroite();

    void creerGauche(int valeur);
    void remplacerGauche(ArbreBinaire* gauche);

    void creerDroite(int valeur);
    void remplacerDroite(ArbreBinaire* droite);

    void creezEnfant(int valeur);
    void ajouterEnfant(Arbre* enfant);
};

#endif // ARBREBINAIRE_H
