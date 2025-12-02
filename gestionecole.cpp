#include "gestionecole.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

GestionEcole::GestionEcole() {
    m_model = new QSqlTableModel(nullptr, QSqlDatabase::database());
    m_model->setTable("GESTIONECOLE");
    m_model->setEditStrategy(QSqlTableModel::OnManualSubmit);
    m_model->select();

    m_model->setHeaderData(0, Qt::Horizontal, "ID");
    m_model->setHeaderData(1, Qt::Horizontal, "Nom");
    m_model->setHeaderData(2, Qt::Horizontal, "Type");
    m_model->setHeaderData(3, Qt::Horizontal, "Adresse");
    m_model->setHeaderData(4, Qt::Horizontal, "Effectif");
    m_model->setHeaderData(5, Qt::Horizontal, "Statut");
}

// ======================= AJOUTER =======================
bool GestionEcole::ajouter(const EcoleRow& e) {
    QSqlQuery q;
    q.prepare("INSERT INTO GESTIONECOLE "
              "(ID, NOM, TYPE, ADRESSE, EFFECTIF_ACTUEL, STATUT) "
              "VALUES (:id, :nom, :type, :adresse, :effectif, :statut)");
    q.bindValue(":id", e.id);
    q.bindValue(":nom", e.nom);
    q.bindValue(":type", e.type);
    q.bindValue(":adresse", e.adresse);
    q.bindValue(":effectif", e.effectif);
    q.bindValue(":statut", e.statut);

    if (!q.exec()) {
        qDebug() << "[ajouter]" << q.lastError().text();
        return false;
    }
    m_model->select();
    return true;
}

// ======================= AFFICHER =======================
QSqlTableModel* GestionEcole::afficher() {
    return m_model;
}

// ======================= MODIFIER =======================
bool GestionEcole::modifier() {
    if (!m_model) return false;
    if (!m_model->submitAll()) {
        qDebug() << "[modifier]" << m_model->lastError().text();
        m_model->revertAll();
        return false;
    }
    m_model->select();
    return true;
}

// ======================= SUPPRIMER =======================
bool GestionEcole::supprimer(int row) {
    if (!m_model) return false;
    int id = m_model->index(row, 0).data().toInt();

    QSqlQuery q;
    q.prepare("DELETE FROM GESTIONECOLE WHERE ID = :id");
    q.bindValue(":id", id);

    if (!q.exec()) {
        qDebug() << "[supprimer]" << q.lastError().text();
        return false;
    }
    m_model->select();
    return true;
}
