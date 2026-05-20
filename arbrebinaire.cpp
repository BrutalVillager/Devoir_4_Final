#include "arbrebinaire.h"

ArbreBinaire::ArbreBinaire(int valeur) : Arbre(valeur) {
    gauche = 0;
    droite = 0;
}

ArbreBinaire::ArbreBinaire(int valeur, int valeurGauche, int valeurDroite) : Arbre(valeur) {
    gauche = new ArbreBinaire(valeurGauche);
    droite = new ArbreBinaire(valeurDroite);

    Arbre::ajouterEnfant(gauche);
    Arbre::ajouterEnfant(droite);
}

ArbreBinaire::~ArbreBinaire() {
    gauche = 0;
    droite = 0;
}

ArbreBinaire* ArbreBinaire::getGauche() {
    return gauche;
}

ArbreBinaire* ArbreBinaire::getDroite() {
    return droite;
}

void ArbreBinaire::creerGauche(int valeur) {
    if (gauche != 0) {
        Arbre::retirerEnfant(gauche);
        gauche = 0;
    }
    gauche = new ArbreBinaire(valeur);
    Arbre::ajouterEnfant(gauche);
}

void ArbreBinaire::remplacerGauche(ArbreBinaire* nouveauGauche) {
    if (nouveauGauche == 0) {
        erreur = true;
        messageErreur = "remplacerGauche: pointeur nul recu.";
    }
    else {
        if (gauche != 0) {
            Arbre::retirerEnfant(gauche);
            gauche = 0;
        }
        gauche = nouveauGauche;
        Arbre::ajouterEnfant(gauche);
    }
}

void ArbreBinaire::creerDroite(int valeur) {
    if (droite != 0) {
        Arbre::retirerEnfant(droite);
        droite = 0;
    }
    droite = new ArbreBinaire(valeur);
    Arbre::ajouterEnfant(droite);
}

void ArbreBinaire::remplacerDroite(ArbreBinaire* nouveauDroite) {
    if (nouveauDroite == 0) {
        erreur = true;
        messageErreur = "remplacerDroite: pointeur nul recu.";
    }
    else {
        if (droite != 0) {
            Arbre::retirerEnfant(droite);
            droite = 0;
        }
        droite = nouveauDroite;
        Arbre::ajouterEnfant(droite);
    }
}

void ArbreBinaire::creezEnfant(int valeur) {
    if (gauche == 0) {
        creerGauche(valeur);
    }
    else if (droite == 0) {
        creerDroite(valeur);
    }
    else {
        erreur = true;
        messageErreur = "creezEnfant: les deux enfants sont deja occupes.";
    }
}

void ArbreBinaire::ajouterEnfant(Arbre* enfant) {
    if (enfant == 0) {
        erreur = true;
        messageErreur = "ajouterEnfant: pointeur nul recu.";
    }
    else if (gauche == 0) {
        gauche = (ArbreBinaire*)enfant;
        Arbre::ajouterEnfant(enfant);
    }
    else if (droite == 0) {
        droite = (ArbreBinaire*)enfant;
        Arbre::ajouterEnfant(enfant);
    }
    else {
        erreur = true;
        messageErreur = "ajouterEnfant: les deux enfants sont deja occupes.";
    }
}
