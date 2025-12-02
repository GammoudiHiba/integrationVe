// gvehicule.h → Déclaration de la classe gvehicule (gestion des véhicules)
#ifndef GESTIONVEHICULE_H   // Rôle: Directive de préprocesseur pour éviter les inclusions multiples
#define GESTIONVEHICULE_H   // Rôle: Définit le macro GESTIONVEHICULE_H

#include <QString>          // Rôle: Permet d'utiliser le type QString
#include <QSqlQueryModel>   // Rôle: Modèle SQL pour afficher des données dans Qt
#include <QSqlQuery>        // Rôle: Permet d'exécuter des requêtes SQL
#include <QSqlError>        // Rôle: Permet de gérer et afficher les erreurs SQL
#include <QDebug>           // Rôle: Outil de débogage (affichage console)
#include <QTableWidget>     // Rôle: Widget tableau Qt pour afficher les résultats

// Rôle: Définition de la classe gvehicule pour gérer les opérations CRUD sur les véhicules
class gvehicule
{
    // Rôle: Attributs privés de la classe
    int ID_VEHICULE;        // Rôle: Identifiant unique du véhicule
    int ID_RESIDENT;        // Rôle: Identifiant du résident propriétaire
    QString IMMATRICULATION; // Rôle: Immatriculation du véhicule
    QString KILOMMETRAGE;    // Rôle: Kilométrage du véhicule
    QString TYPE;            // Rôle: Type du véhicule (Voiture, Bus, Camion)
    QString ETAT;            // Rôle: État du véhicule (en service, à réparer, etc.)
    bool ordreDecroissant = false; // Rôle: Indique l'ordre de tri (false = ASC, true = DESC)

public:
    gvehicule() {}  // Rôle: Constructeur par défaut (vide)
    gvehicule(int id, QString im, QString km, QString type, QString etat, int id_res);
    // Rôle: Constructeur paramétré pour initialiser un véhicule avec ses attributs

    // Getters → Méthodes pour accéder aux attributs privés
    int getIdVehicule() { return ID_VEHICULE; }          // Rôle: Retourne l'ID du véhicule
    int getIdResident() { return ID_RESIDENT; }          // Rôle: Retourne l'ID du résident
    QString getImmatriculation() { return IMMATRICULATION; } // Rôle: Retourne l'immatriculation
    QString getKm() { return KILOMMETRAGE; }             // Rôle: Retourne le kilométrage
    QString getType() { return TYPE; }                   // Rôle: Retourne le type
    QString getEtat() { return ETAT; }                   // Rôle: Retourne l'état

    // Setters → Méthodes pour modifier les attributs privés
    void setImmatriculation(QString im) { IMMATRICULATION = im; } // Rôle: Modifie l'immatriculation
    void setKm(QString k) { KILOMMETRAGE = k; }                   // Rôle: Modifie le kilométrage
    void setType(QString t) { TYPE = t; }                         // Rôle: Modifie le type
    void setEtat(QString e) { ETAT = e; }                         // Rôle: Modifie l'état
    void setIdResident(int idr) { ID_RESIDENT = idr; }            // Rôle: Modifie l'ID du résident

    // Méthodes CRUD et utilitaires
    bool ajouter();                                // Rôle: Ajoute un véhicule en base
    void afficher(QTableWidget *tab);              // Rôle: Affiche les véhicules dans un tableau
    bool supprimer(QString IMMATRICULATION);       // Rôle: Supprime un véhicule par immatriculation
    void trier(QString critere, QTableWidget *tab); // Rôle: Trie les véhicules selon un critère
    void rechercher(QString champ, QString valeur, QTableWidget *tab); // Rôle: Recherche filtrée
    bool modifier(int id);                         // Rôle: Modifie un véhicule par son ID
    void modifier(int id, QTableWidget *tab);      // Rôle: Modifie et rafraîchit le tableau

};

#endif // GESTIONVEHICULE_H   // Rôle: Termine la directive d'inclusion conditionnelle

