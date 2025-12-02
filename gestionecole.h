#pragma once
#include <QSqlTableModel>
#include <QString>

struct EcoleRow {
    int id{};
    QString nom, type, adresse, statut;
    int effectif{};
};

class GestionEcole {
public:
    GestionEcole();                        // initialise le modèle

    // Fonctions CRUD exigées :
    bool ajouter(const EcoleRow& e);       // INSERT
    QSqlTableModel* afficher();            // SELECT (modèle pour TableView)
    bool modifier();                       // commit modifications inline
    bool supprimer(int row);               // DELETE via ligne sélectionnée

private:
    QSqlTableModel* m_model = nullptr;     // modèle principal relié au TableView
};
