// Rôle: Inclut l'en-tête de la classe de gestion des véhicules (déclarations de gvehicule)
#include "gestionvehicule.h"
// Rôle: Accès aux requêtes SQL paramétrées
#include <QSqlQuery>
// Rôle: Accès aux informations d'erreurs SQL
#include <QSqlError>
// Rôle: Outils de débogage (qDebug)
#include <QDebug>
// Rôle: Accès au gestionnaire de base de données actuel
#include <QSqlDatabase>
// Rôle: Boîtes de dialogue pour retours utilisateur
#include <QMessageBox>
// Rôle: Widget tableau pour afficher les résultats
#include <QTableWidget>




// Rôle: Constructeur de gvehicule, initialise tous les attributs avec les valeurs passées
// Constructeur
gvehicule::gvehicule(int id, QString immat, QString km, QString type, QString etat, int id_res) {
    // Rôle: Assigne l'identifiant du véhicule
    this->ID_VEHICULE = id;
    // Rôle: Assigne l'immatriculation
    this->IMMATRICULATION = immat;
    // Rôle: Assigne le kilométrage (stocké en texte)
    this->KILOMMETRAGE = km;
    // Rôle: Assigne le type (Voiture/Bus/Camion)
    this->TYPE = type;
    // Rôle: Assigne l'état (en service, à réparer, etc.)
    this->ETAT = etat;
    // Rôle: Assigne l'identifiant du résident propriétaire
    this->ID_RESIDENT = id_res;
}

// Rôle: Ajoute un véhicule en base de données après vérifications
// Ajouter
bool gvehicule::ajouter() {
    // Rôle: Crée une requête SQL liée à la base par défaut
    QSqlQuery query(QSqlDatabase::database());

    // Rôle: Vérifie que le résident associé existe réellement
    // Vérifier que le résident existe
    QSqlQuery check(QSqlDatabase::database());
    // Rôle: Prépare une requête de comptage par ID_RESIDENT
    check.prepare("SELECT COUNT(*) FROM GS_RESIDENT WHERE ID_RESIDENT = :id_res");
    // Rôle: Lie la valeur de l'identifiant résident
    check.bindValue(":id_res", ID_RESIDENT);
    // Rôle: Exécute la requête et valide la présence dans GS_RESIDENT
    if (!check.exec() || !check.next() || check.value(0).toInt() == 0) {
        // Rôle: Informe l'utilisateur si le résident n'existe pas
        QMessageBox::warning(nullptr, "Erreur",
                             "ID_RESIDENT " + QString::number(ID_RESIDENT) + " inexistant !");
        // Rôle: Annule l'ajout
        return false;
    }

    // Rôle: Prépare l'insertion du véhicule avec séquence pour ID_VEHICULE
    query.prepare("INSERT INTO GS_VEHICULE "
                  "(ID_VEHICULE, IMMATRICULATION, KILOMMETRAGE, TYPE, ETAT, ID_RESIDENT) "
                  "VALUES (SEQ_VEHICULE.NEXTVAL, :immat, :km, :type, :etat, :id_res)");

    // Rôle: Lie l'immatriculation
    query.bindValue(":immat", IMMATRICULATION);
    // Rôle: Lie le kilométrage
    query.bindValue(":km", KILOMMETRAGE);
    // Rôle: Lie le type
    query.bindValue(":type", TYPE);
    // Rôle: Lie l'état
    query.bindValue(":etat", ETAT);
    // Rôle: Lie l'ID du résident
    query.bindValue(":id_res", ID_RESIDENT);

    // Rôle: Exécute l'insertion et teste l'erreur
    if (!query.exec()) {
        // Rôle: Affiche une erreur détaillée si l'insertion échoue
        QMessageBox::critical(nullptr, "Ajout",
                              "Échec de l'ajout : " + query.lastError().text());
        // Rôle: Retourne échec
        return false;
    }
    // Rôle: Retourne succès
    return true;
}

// Rôle: Met à jour un véhicule existant identifié par id
// Modifier
bool gvehicule::modifier(int id) {
    // Rôle: Crée une requête SQL sur la base courante
    QSqlQuery query(QSqlDatabase::database());

    // Rôle: Prépare la mise à jour des colonnes du véhicule ciblé par ID
    query.prepare("UPDATE GS_VEHICULE SET IMMATRICULATION = :immat, KILOMMETRAGE = :km, "
                  "TYPE = :type, ETAT = :etat, ID_RESIDENT = :id_res "
                  "WHERE ID_VEHICULE = :id");

    // Rôle: Lie la nouvelle immatriculation
    query.bindValue(":immat", IMMATRICULATION);
    // Rôle: Lie le nouveau kilométrage
    query.bindValue(":km", KILOMMETRAGE);
    // Rôle: Lie le type
    query.bindValue(":type", TYPE);
    // Rôle: Lie l'état
    query.bindValue(":etat", ETAT);
    // Rôle: Lie l'ID du résident
    query.bindValue(":id_res", ID_RESIDENT);
    // Rôle: Lie l'identifiant de la ligne à modifier
    query.bindValue(":id", id);

    // Rôle: Exécute la requête de mise à jour et gère l'erreur éventuelle
    if (!query.exec()) {
        // Rôle: Journalise l'erreur SQL pour débogage
        qDebug() << "Erreur SQL modifier :" << query.lastError().text();
        // Rôle: Signale l'échec
        return false;
    }
    // Rôle: Signale le succès
    return true;
}

// Rôle: Supprime un véhicule par son immatriculation (clé logique)
// Retourne vrai si succès, faux sinon
bool gvehicule::supprimer(QString immat) {
    // Rôle: Crée une requête SQL
    QSqlQuery query(QSqlDatabase::database());
    // Rôle: Prépare la suppression par IMMATRICULATION
    query.prepare("DELETE FROM GS_VEHICULE WHERE IMMATRICULATION = :immat");
    // Rôle: Lie l'immatriculation cible
    query.bindValue(":immat", immat);

    // Rôle: Exécute la suppression et vérifie l'erreur
    if (!query.exec()) {
        // Rôle: Journalise l'erreur SQL en cas d'échec
        qDebug() << "Erreur SQL supprimer :" << query.lastError().text();
        // Rôle: Retourne échec
        return false;
    }

    // Rôle: Effectue un COMMIT explicite (nécessaire en Oracle si autocommit off)
    // COMMIT pour Oracle
    QSqlQuery commit(QSqlDatabase::database());
    // Rôle: Exécute la commande COMMIT
    if (!commit.exec("COMMIT")) {
        // Rôle: Journalise l'erreur de commit
        qDebug() << "Erreur COMMIT :" << commit.lastError().text();
        // Rôle: Retourne échec
        return false;
    }

    // Rôle: Journalise la réussite de la suppression
    qDebug() << "Suppression réussie pour :" << immat;
    // Rôle: Retourne succès
    return true;
}







// Rôle: Remplit un QTableWidget avec la liste des véhicules
// Afficher
void gvehicule::afficher(QTableWidget* table) {
    // Rôle: Crée la requête SQL
    QSqlQuery query(QSqlDatabase::database());
    // Rôle: Prépare la sélection des colonnes utiles
    query.prepare("SELECT ID_VEHICULE, IMMATRICULATION, KILOMMETRAGE, TYPE, ETAT, ID_RESIDENT FROM GS_VEHICULE");

    // Rôle: Exécute la requête et vérifie l'erreur
    if (!query.exec()) { qDebug() << "Erreur SQL afficher :" << query.lastError().text(); return; }

    // Rôle: Définit le nombre de colonnes à 6 dans le tableau
    table->setColumnCount(6);
    // Rôle: Définit les en-têtes des colonnes
    QStringList headers = {"ID_VEHICULE", "MATRICULE", "KM", "TYPE", "ETAT", "ID_RESIDENT"};
    // Rôle: Applique les libellés d'en-tête
    table->setHorizontalHeaderLabels(headers);
    // Rôle: Réinitialise le tableau (0 lignes)
    table->setRowCount(0);

    // Rôle: Compteur de la ligne à insérer
    int row = 0;
    // Rôle: Parcourt les résultats de la requête
    while (query.next()) {
        // Rôle: Insère une nouvelle ligne dans le tableau
        table->insertRow(row);
        // Rôle: Remplit chaque colonne de la ligne avec la valeur SQL correspondante
        // Colonne 0: ID, 1: IMMATRICULATION, 2: KM, 3: TYPE, 4: ETAT, 5: ID_RESIDENT
        for (int col = 0; col < 6; col++) {
            // Rôle: Crée et assigne un QTableWidgetItem avec le texte de la colonne SQL
            table->setItem(row, col, new QTableWidgetItem(query.value(col).toString()));
        }
        // Rôle: Incrémente l'index de ligne
        row++;
    }
}



// Rôle: Trie l'affichage selon un critère et alterne ASC/DESC à chaque appel
/*void gvehicule::trier(QString critere, QTableWidget* table) {
    QStringList champsValides = {"ID_VEHICULE", "IMMATRICULATION", "KILOMMETRAGE",
                                 "TYPE", "ETAT", "ID_RESIDENT"};
    if (!champsValides.contains(critere)) {
        qDebug() << "Critère invalide :" << critere;
        return;
    }
    QString ordre = ordreDecroissant ? "DESC" : "ASC";
    QSqlQuery query(QSqlDatabase::database());
    if (critere == "KILOMMETRAGE") {
        query.prepare("SELECT * FROM GS_VEHICULE ORDER BY TO_NUMBER(KILOMMETRAGE)" + ordre);
    }
    else if (critere == "TYPE") {
        query.prepare("SELECT * FROM GS_VEHICULE ORDER BY TYPE" +  ordre);
    }
    else if (critere == "ETAT") {
        query.prepare("SELECT * FROM GS_VEHICULE ORDER BY ETAT" + ordre);
    }
    QString sql = "SELECT ID_VEHICULE, IMMATRICULATION, KILOMMETRAGE, TYPE, ETAT, ID_RESIDENT "
                  "FROM GS_VEHICULE ORDER BY " + critere + " ASC";
    query.prepare(sql);

    if (!query.exec()) {
        qDebug() << "Erreur SQL trier :" << query.lastError().text();
        return;
    }

    table->setRowCount(0);
    int row = 0;
    while (query.next()) {
        table->insertRow(row);
        for (int col = 0; col < 6; col++) {
            table->setItem(row, col, new QTableWidgetItem(query.value(col).toString()));
        }
        row++;
    }
    ordreDecroissant = !ordreDecroissant;
}*/
// Rôle: Version active du tri: génère SQL selon critère et ordre, remplit le tableau, et bascule l'ordre
void gvehicule::trier(QString critere, QTableWidget* table) {
    // Rôle: Vérifie que le critère demandé fait partie des colonnes autorisées
    QStringList champsValides = {"ID_VEHICULE", "IMMATRICULATION", "KILOMMETRAGE",
                                 "TYPE", "ETAT", "ID_RESIDENT"};
    // Rôle: Si critère invalide, log et abandon
    if (!champsValides.contains(critere)) {
        qDebug() << "Critère invalide :" << critere;
        return;
    }

    // Rôle: Détermine l'ordre de tri (DESC si ordreDecroissant vrai, sinon ASC)
    QString ordre = ordreDecroissant ? "DESC" : "ASC";
    // Rôle: Crée l'objet requête
    QSqlQuery query(QSqlDatabase::database());
    // Rôle: Contiendra la chaîne SQL finale
    QString sql;

    // Rôle: Pour le kilométrage, convertit la colonne en numérique pour tri correct
    if (critere == "KILOMMETRAGE") {
        sql = "SELECT ID_VEHICULE, IMMATRICULATION, KILOMMETRAGE, TYPE, ETAT, ID_RESIDENT "
              "FROM GS_VEHICULE ORDER BY TO_NUMBER(KILOMMETRAGE) " + ordre;
    } else {
        // Rôle: Pour les autres colonnes, tri direct sur le critère
        sql = "SELECT ID_VEHICULE, IMMATRICULATION, KILOMMETRAGE, TYPE, ETAT, ID_RESIDENT "
              "FROM GS_VEHICULE ORDER BY " + critere + " " + ordre;
    }

    // Rôle: Exécute la requête SQL et vérifie l'erreur
    if (!query.exec(sql)) {
        qDebug() << "Erreur SQL trier :" << query.lastError().text();
        return;
    }

    // Rôle: Vide le tableau existant
    table->setRowCount(0);
    // Rôle: Initialise l'index de ligne
    int row = 0;
    // Rôle: Parcourt les résultats et insère les lignes
    while (query.next()) {
        // Rôle: Ajoute une ligne au tableau
        table->insertRow(row);
        // Rôle: Remplit les 6 colonnes avec les valeurs de la requête
        for (int col = 0; col < 6; col++) {
            table->setItem(row, col, new QTableWidgetItem(query.value(col).toString()));
        }
        // Rôle: Passe à la ligne suivante
        row++;
    }

    // Rôle: Inverse l'état de l'ordre pour que le prochain appel bascule (ASC<->DESC)
    // Inverser l'ordre pour le prochain clic
    ordreDecroissant = !ordreDecroissant;
}


// Rôle: Recherche filtrée sur un champ, rempli le tableau avec les résultats
// Rechercher
void gvehicule::rechercher(QString champ, QString valeur, QTableWidget* table) {
    // Rôle: Vérifie que le champ demandé est valide
    QStringList champsValides = {"ID_VEHICULE", "IMMATRICULATION", "KILOMMETRAGE",
                                 "TYPE", "ETAT", "ID_RESIDENT"};
    // Rôle: Si champ invalide, log et abandon
    if (!champsValides.contains(champ)) {
        qDebug() << "Champ invalide :" << champ;
        return;
    }

    // Rôle: Crée une requête SQL
    QSqlQuery query(QSqlDatabase::database());
    // Rôle: Construit la requête de recherche insensible à la casse via UPPER + LIKE
    QString sql = "SELECT ID_VEHICULE, IMMATRICULATION, KILOMMETRAGE, TYPE, ETAT, ID_RESIDENT "
                  "FROM GS_VEHICULE WHERE UPPER(" + champ + ") LIKE UPPER(:valeur)";
    // Rôle: Prépare la requête paramétrée
    query.prepare(sql);
    // Rôle: Lie la valeur recherchée avec des jokers %
    query.bindValue(":valeur", "%" + valeur + "%");

    // Rôle: Exécute la requête et vérifie l'erreur
    if (!query.exec()) {
        qDebug() << "Erreur SQL rechercher :" << query.lastError().text();
        return;
    }

    // Rôle: Réinitialise le tableau
    table->setRowCount(0);
    // Rôle: Index de ligne
    int row = 0;
    // Rôle: Parcourt et insère toutes les lignes résultats
    while (query.next()) {
        // Rôle: Ajoute la ligne
        table->insertRow(row);
        // Rôle: Remplit les 6 colonnes de la ligne
        for (int col = 0; col < 6; col++) {
            table->setItem(row, col, new QTableWidgetItem(query.value(col).toString()));
        }
        // Rôle: Incrémente la ligne
        row++;
    }
}
