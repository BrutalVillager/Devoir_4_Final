#include <iostream>
#include "arbre.h"
#include "arbrebinaire.h"

void afficherResultat(std::string nomTest, bool succes) {
    if (succes) {
        std::cout << "[SUCCES] " << nomTest << std::endl;
    }
    else {
        std::cout << "[ECHEC]  " << nomTest << std::endl;
    }
}

void testerArbre() {
    std::cout << "\n=== TESTS ARBRE ===" << std::endl;

    // --- Constructeurs ---
    Arbre a1(42);
    afficherResultat("Constructeur simple", a1.getValeur() == 42);

    int enfants[] = {1, 2, 3};
    Arbre a2(10, enfants, 3);
    afficherResultat("Constructeur avec enfants", a2.getValeur() == 10);

    // --- getValeur / setValeur ---
    a1.setValeur(99);
    afficherResultat("setValeur / getValeur", a1.getValeur() == 99);
    a1.setValeur(42);

    // --- creezEnfant ---
    a1.creezEnfant(7);
    a1.creezEnfant(15);
    a1.creezEnfant(20);
    std::vector<Arbre*>* enfantsA1 = a1.getEnfants();
    afficherResultat("creezEnfant - nombre enfants", (*enfantsA1).size() == 3);
    afficherResultat("creezEnfant - valeur enfant 0", (*(*enfantsA1)[0]).getValeur() == 7);
    afficherResultat("creezEnfant - valeur enfant 1", (*(*enfantsA1)[1]).getValeur() == 15);
    afficherResultat("creezEnfant - valeur enfant 2", (*(*enfantsA1)[2]).getValeur() == 20);
    delete enfantsA1;

    // --- ajouterEnfant ---
    Arbre* nouveauNoeud = new Arbre(99);
    a1.ajouterEnfant(nouveauNoeud);
    enfantsA1 = a1.getEnfants();
    afficherResultat("ajouterEnfant", (*enfantsA1).size() == 4);
    delete enfantsA1;

    // --- ajouterEnfant nul ---
    a1.ajouterEnfant(0);
    afficherResultat("ajouterEnfant nul - erreur", a1.a_erreur());
    a1.reinitialiserErreur();

    // --- ajouterEnfant doublon ---
    a1.ajouterEnfant(nouveauNoeud);
    afficherResultat("ajouterEnfant doublon - erreur", a1.a_erreur());
    a1.reinitialiserErreur();

    // --- retirerEnfant ---
    Arbre* noeudARetirer = new Arbre(55);
    a1.ajouterEnfant(noeudARetirer);
    a1.retirerEnfant(noeudARetirer);
    enfantsA1 = a1.getEnfants();
    afficherResultat("retirerEnfant", (*enfantsA1).size() == 4);
    delete enfantsA1;

    // --- retirerEnfant nul ---
    a1.retirerEnfant(0);
    afficherResultat("retirerEnfant nul - erreur", a1.a_erreur());
    a1.reinitialiserErreur();

    // --- getHauteur ---
    Arbre racine(1);
    racine.creezEnfant(2);
    racine.creezEnfant(3);
    std::vector<Arbre*>* enfantsRacine = racine.getEnfants();
    (*(*enfantsRacine)[0]).creezEnfant(4);
    delete enfantsRacine;
    afficherResultat("getHauteur", racine.getHauteur() == 2);

    // --- getProfondeur ---
    Arbre racine2(1);
    racine2.creezEnfant(2);
    racine2.creezEnfant(3);
    std::vector<Arbre*>* enfantsRacine2 = racine2.getEnfants();
    Arbre* enfantGauche = (*enfantsRacine2)[0];
    delete enfantsRacine2;
    afficherResultat("getProfondeur - racine", racine2.getProfondeur(&racine2) == 0);
    afficherResultat("getProfondeur - enfant", racine2.getProfondeur(enfantGauche) == 1);

    // --- getProfondeur noeud absent ---
    Arbre noeudAbsent(999);
    racine2.getProfondeur(&noeudAbsent);
    afficherResultat("getProfondeur absent - erreur", racine2.a_erreur());
    racine2.reinitialiserErreur();

    // --- getNoeudsProfondeur ---
    std::vector<Arbre*>* dfs = racine2.getNoeudsProfondeur();
    afficherResultat("getNoeudsProfondeur - taille", (*dfs).size() == 3);
    afficherResultat("getNoeudsProfondeur - premier", (*(*dfs)[0]).getValeur() == 1);
    delete dfs;

    // --- getNoeudsLargeur ---
    std::vector<Arbre*>* bfs = racine2.getNoeudsLargeur();
    afficherResultat("getNoeudsLargeur - taille", (*bfs).size() == 3);
    afficherResultat("getNoeudsLargeur - premier", (*(*bfs)[0]).getValeur() == 1);
    delete bfs;

    // --- contientProfondeur ---
    afficherResultat("contientProfondeur - present", racine2.contientProfondeur(2));
    afficherResultat("contientProfondeur - absent", !racine2.contientProfondeur(999));

    // --- contientLargeur ---
    afficherResultat("contientLargeur - present", racine2.contientLargeur(3));
    afficherResultat("contientLargeur - absent", !racine2.contientLargeur(999));

    // --- compteProfondeur ---
    racine2.creezEnfant(2);
    afficherResultat("compteProfondeur", racine2.compteProfondeur(2) == 2);

    // --- compteLargeur ---
    afficherResultat("compteLargeur", racine2.compteLargeur(2) == 2);

    // --- trouverNoeudProfondeur ---
    Arbre* trouve = racine2.trouverNoeudProfondeur(3);
    afficherResultat("trouverNoeudProfondeur - trouve", trouve != 0 && (*trouve).getValeur() == 3);
    Arbre* nonTrouve = racine2.trouverNoeudProfondeur(999);
    afficherResultat("trouverNoeudProfondeur - non trouve", nonTrouve == 0);

    // --- trouverNoeudLargeur ---
    Arbre* trouveBFS = racine2.trouverNoeudLargeur(3);
    afficherResultat("trouverNoeudLargeur - trouve", trouveBFS != 0 && (*trouveBFS).getValeur() == 3);

    // --- trouverNoeudsProfondeur ---
    std::vector<Arbre*>* tousLes2 = racine2.trouverNoeudsProfondeur(2);
    afficherResultat("trouverNoeudsProfondeur - taille", (*tousLes2).size() == 2);
    delete tousLes2;

    // --- trouverNoeudsLargeur ---
    std::vector<Arbre*>* tousLes2BFS = racine2.trouverNoeudsLargeur(2);
    afficherResultat("trouverNoeudsLargeur - taille", (*tousLes2BFS).size() == 2);
    delete tousLes2BFS;

    // --- aErreur / getMessageErreur / reinitialiserErreur ---
    Arbre errTest(1);
    errTest.ajouterEnfant(0);
    afficherResultat("aErreur", errTest.a_erreur());
    afficherResultat("getMessageErreur", errTest.getMessageErreur() != "");
    errTest.reinitialiserErreur();
    afficherResultat("reinitialiserErreur", !errTest.a_erreur());
}

void testerArbreBinaire() {
    std::cout << "\n=== TESTS ARBRE BINAIRE ===" << std::endl;

    // --- Constructeurs ---
    ArbreBinaire b1(42);
    afficherResultat("Constructeur simple", b1.getValeur() == 42);
    afficherResultat("Constructeur simple - gauche nul", b1.getGauche() == 0);
    afficherResultat("Constructeur simple - droite nul", b1.getDroite() == 0);

    ArbreBinaire b2(10, 5, 20);
    afficherResultat("Constructeur avec enfants - valeur", b2.getValeur() == 10);
    afficherResultat("Constructeur avec enfants - gauche", (*b2.getGauche()).getValeur() == 5);
    afficherResultat("Constructeur avec enfants - droite", (*b2.getDroite()).getValeur() == 20);

    // --- creerGauche ---
    b1.creerGauche(7);
    afficherResultat("creerGauche", (*b1.getGauche()).getValeur() == 7);

    // --- creerGauche remplace l'ancien ---
    b1.creerGauche(99);
    afficherResultat("creerGauche - remplace", (*b1.getGauche()).getValeur() == 99);

    // --- creerDroite ---
    b1.creerDroite(15);
    afficherResultat("creerDroite", (*b1.getDroite()).getValeur() == 15);

    // --- creerDroite remplace l'ancien ---
    b1.creerDroite(88);
    afficherResultat("creerDroite - remplace", (*b1.getDroite()).getValeur() == 88);

    // --- remplacerGauche ---
    ArbreBinaire* nouveauGauche = new ArbreBinaire(33);
    b1.remplacerGauche(nouveauGauche);
    afficherResultat("remplacerGauche", (*b1.getGauche()).getValeur() == 33);

    // --- remplacerGauche nul ---
    b1.remplacerGauche(0);
    afficherResultat("remplacerGauche nul - erreur", b1.a_erreur());
    b1.reinitialiserErreur();

    // --- remplacerDroite ---
    ArbreBinaire* nouveauDroite = new ArbreBinaire(77);
    b1.remplacerDroite(nouveauDroite);
    afficherResultat("remplacerDroite", (*b1.getDroite()).getValeur() == 77);

    // --- remplacerDroite nul ---
    b1.remplacerDroite(0);
    afficherResultat("remplacerDroite nul - erreur", b1.a_erreur());
    b1.reinitialiserErreur();

    // --- creezEnfant - logique gauche puis droite ---
    ArbreBinaire b3(50);
    b3.creezEnfant(11);
    afficherResultat("creezEnfant - va a gauche", (*b3.getGauche()).getValeur() == 11);
    b3.creezEnfant(22);
    afficherResultat("creezEnfant - va a droite", (*b3.getDroite()).getValeur() == 22);

    // --- creezEnfant - erreur si plein ---
    b3.creezEnfant(33);
    afficherResultat("creezEnfant - erreur si plein", b3.a_erreur());
    b3.reinitialiserErreur();

    // --- ajouterEnfant - logique gauche puis droite ---
    ArbreBinaire b4(60);
    ArbreBinaire* enfantTest = new ArbreBinaire(44);
    b4.ajouterEnfant(enfantTest);
    afficherResultat("ajouterEnfant - va a gauche", (*b4.getGauche()).getValeur() == 44);

    ArbreBinaire* enfantTest2 = new ArbreBinaire(55);
    b4.ajouterEnfant(enfantTest2);
    afficherResultat("ajouterEnfant - va a droite", (*b4.getDroite()).getValeur() == 55);

    // --- ajouterEnfant - erreur si plein ---
    ArbreBinaire* enfantTest3 = new ArbreBinaire(66);
    b4.ajouterEnfant(enfantTest3);
    afficherResultat("ajouterEnfant - erreur si plein", b4.a_erreur());
    b4.reinitialiserErreur();
    delete enfantTest3;

    // --- Méthodes héritées fonctionnent sur ArbreBinaire ---
    ArbreBinaire b5(1, 2, 3);
    afficherResultat("getHauteur herite", b5.getHauteur() == 1);
    afficherResultat("contientProfondeur herite", b5.contientProfondeur(2));
    afficherResultat("contientLargeur herite", b5.contientLargeur(3));
    afficherResultat("compteProfondeur herite", b5.compteProfondeur(2) == 1);
}

int main() {
    testerArbre();
    testerArbreBinaire();
    std::cout << "\n=== TESTS TERMINES ===" << std::endl;
    return 0;
}
