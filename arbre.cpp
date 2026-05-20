#include "arbre.h"

Arbre::Arbre(int valeur) {
    this->valeur = valeur;
    erreur = false;
    messageErreur = "";
}

Arbre::Arbre(int valeur, int* enfants, int tailleEnfants) {
    this->valeur = valeur;
    erreur = false;
    messageErreur = "";

    for (int i = 0; i < tailleEnfants; i++) {
        creezEnfant(enfants[i]);
    }
}

Arbre::~Arbre() {
    for (int i = 0; i < (int)enfants.size(); i++) {
        delete enfants[i];
    }
    enfants.clear();
}

int Arbre::getValeur() {
    return valeur;
}

void Arbre::setValeur(int nouvelleValeur) {
    valeur = nouvelleValeur;
}

void Arbre::creezEnfant(int valeur) {
    Arbre* nouvelEnfant = new Arbre(valeur);
    enfants.push_back(nouvelEnfant);
}

void Arbre::ajouterEnfant(Arbre* enfant) {
    if (enfant == 0) {
        erreur = true;
        messageErreur = "ajouterEnfant: le noeud recu est nul.";
    }
    else {
        bool dejaPresent = false;

        for (int i = 0; i < (int)enfants.size() and !dejaPresent; i++) {
            if (enfants[i] == enfant) {
                dejaPresent = true;
            }
        }

        if (dejaPresent) {
            erreur = true;
            messageErreur = "ajouterEnfant: cet enfant est deja present.";
        }
        else {
            enfants.push_back(enfant);
        }
    }
}

void Arbre::retirerEnfant(Arbre* enfant) {
    if (enfant == 0) {
        erreur = true;
        messageErreur = "ajouterEnfant: le noeud recu est nul.";
    }
    for (int i = 0; i < (int)enfants.size(); i++) {
        if (enfants[i] == enfant) {
            enfants.erase(enfants.begin() + i);
        }
    }
    erreur = true;
    messageErreur = "Erreur!!! Noeud non trouvé!";
}


std::vector<Arbre*>* Arbre::getEnfants() {
    std::vector<Arbre*>* copie = new std::vector<Arbre*>();

    for (int i = 0; i < (int)enfants.size(); i++) {
        (*copie).push_back(enfants[i]);
    }
    return copie;
}

int Arbre::getProfondeur(Arbre* noeud) {
    int resultat = 0;

    if (noeud == 0) {
        erreur = true;
        messageErreur = "getProfondeur: noeud nul recu.";
    }

    else if (noeud == this) {
        resultat = 0;
    }

    else {
        bool trouve = false;

        for (int i = 0; i < enfants.size() and !trouve; i++) {
            int profondeurEnfant = (*enfants[i]).getProfondeur(noeud);

            if (!(*enfants[i]).a_erreur()) {
                resultat = profondeurEnfant + 1;
                trouve = true;
            }

            else {
                (*enfants[i]).reinitialiserErreur();
            }
        }

        if (!trouve) {
            erreur = true;
            messageErreur = "getProfondeur: noeud absent de cet arbre.";
        }
    }
    return resultat;
}

int Arbre::getHauteur() {
    int maxHauteur = 0;

    for (int i = 0; i < enfants.size(); i++) {
        int hauteurEnfant = (*enfants[i]).getHauteur();

        if (hauteurEnfant > maxHauteur) {
            maxHauteur = hauteurEnfant;
        }
    }

    if (!enfants.empty()) {
        maxHauteur = maxHauteur + 1;
    }

    return maxHauteur;
}

std::vector<Arbre*>* Arbre::getNoeudsProfondeur() {
    std::vector<Arbre*>* liste = new std::vector<Arbre*>();

    (*liste).push_back(this);

    for (int i = 0; i < enfants.size(); i++) {
        std::vector<Arbre*>* sousListe = (*enfants[i]).getNoeudsProfondeur();

        for (int j = 0; j < (*sousListe).size(); j++) {
            (*liste).push_back((*sousListe)[j]);
        }
        delete sousListe;
    }
    return liste;
}

std::vector<Arbre*>* Arbre::getNoeudsLargeur() {
    std::vector<Arbre*>* liste = new std::vector<Arbre*>();
    std::queue<Arbre*> file;

    file.push(this);

    while (!file.empty()) {
        Arbre* courant = file.front();
        file.pop();

        (*liste).push_back(courant);

        for (int i = 0; i < (*courant).enfants.size(); i++) {
            file.push((*courant).enfants[i]);
        }
    }
    return liste;
}

bool Arbre::contientProfondeur(int valeur) {
    return compteProfondeur(valeur) > 0;  // si compte > 0, il est présent
}

bool Arbre::contientLargeur(int valeur) {
    bool trouve = false;
    std::vector<Arbre*>* liste = getNoeudsLargeur();

    for (int i = 0; i < (*liste).size() and !trouve; i++) {
        if ((*(*liste)[i]).getValeur() == valeur) {
            trouve = true;
        }
    }
    delete liste;
    return trouve;
}

int Arbre::compteProfondeur(int valeur) {
    int compte = 0;
    std::vector<Arbre*>* liste = getNoeudsProfondeur();

    for (int i = 0; i < (*liste).size(); i++) {
        if ((*(*liste)[i]).getValeur() == valeur) {
            compte++;
        }
    }
    delete liste;
    return compte;
}

int Arbre::compteLargeur(int valeur) {
    int compte = 0;
    std::vector<Arbre*>* liste = getNoeudsLargeur();

    for (int i = 0; i < (*liste).size(); i++) {
        if ((*(*liste)[i]).getValeur() == valeur) {
            compte++;
        }
    }
    delete liste;
    return compte;
}

Arbre* Arbre::trouverNoeudProfondeur(int valeur) {
    Arbre* resultat = 0;
    std::vector<Arbre*>* liste = getNoeudsProfondeur();

    for (int i = 0; i < (*liste).size() and resultat == 0; i++) {
        if ((*(*liste)[i]).getValeur() == valeur) {
            resultat = (*liste)[i];
        }
    }
    delete liste;
    return resultat;
}

Arbre* Arbre::trouverNoeudLargeur(int valeur) {
    Arbre* resultat = 0;
    std::vector<Arbre*>* liste = getNoeudsLargeur();

    for (int i = 0; i < (*liste).size() and resultat == 0; i++) {
        if ((*(*liste)[i]).getValeur() == valeur) {
            resultat = (*liste)[i];
        }
    }
    delete liste;
    return resultat;
}

std::vector<Arbre*>* Arbre::trouverNoeudsProfondeur(int valeur) {
    std::vector<Arbre*>* resultat = new std::vector<Arbre*>();
    std::vector<Arbre*>* liste = getNoeudsProfondeur();

    for (int i = 0; i < (*liste).size(); i++) {
        if ((*(*liste)[i]).getValeur() == valeur) {
            (*resultat).push_back((*liste)[i]);
        }
    }
    delete liste;
    return resultat;
}

std::vector<Arbre*>* Arbre::trouverNoeudsLargeur(int valeur) {
    std::vector<Arbre*>* resultat = new std::vector<Arbre*>();
    std::vector<Arbre*>* liste = getNoeudsLargeur();

    for (int i = 0; i < (*liste).size(); i++) {
        if ((*(*liste)[i]).getValeur() == valeur) {
            (*resultat).push_back((*liste)[i]);
        }
    }
    delete liste;
    return resultat;
}

bool Arbre::a_erreur() {
    return erreur;
}

std::string Arbre::getMessageErreur() {
    return messageErreur;
}

void Arbre::reinitialiserErreur() {
    erreur = false;
    messageErreur = "";
}
