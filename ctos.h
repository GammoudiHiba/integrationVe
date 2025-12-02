
#ifndef CTOS_H
#define CTOS_H

#include <QMainWindow>
#include <QTableWidget>
#include <QSqlTableModel>
#include <QSortFilterProxyModel>
#include "employe.h"
#include "maison.h"
#include "gestionecole.h"
#include "gestionvehicule.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QTimer>
#include <QTextCursor>
#include <QScrollBar>
#include <QString>

    QT_BEGIN_NAMESPACE
namespace Ui {
class CtOS;
}
QT_END_NAMESPACE

class CtOS : public QMainWindow
{
    Q_OBJECT

public:
    CtOS(QWidget *parent = nullptr);
    ~CtOS();

private slots:
    // ---- Employés ----
    void on_BtnEmployes_2_clicked();
    void on_BtnEmployes_clicked();
    void on_pushButton_emp_ajouter_clicked();
    void on_suppr_emp_clicked();
    void on_miseajour_emp_clicked();

    // ---- Résidents ----
    void on_BtnResidents_clicked();
    void on_BtnResidents_2_clicked();

    // ---- Maisons ----
    void on_BtnMaisons_clicked();
    void on_BtnMaisons_2_clicked();
    void on_btn_ajout_M_3_clicked();
    void on_btn_annuler_M_3_clicked();
    void on_btn_supprimer_M_3_clicked();
    void on_btn_modifier_M_3_clicked();
    void on_btn_Mtrier_3_clicked();
    void on_btn_Mrechercher_3_clicked();
    void on_lineEdit_Mrechercher_3_textChanged(const QString &text);
    void on_tableWidget_4_cellDoubleClicked(int row, int column);
    void on_btn_Mexporter_3_clicked();
    void on_btn_Mestimation_3_clicked();
    void on_btn_Entrer_clicked();

    // ---- Écoles ----
    void on_BtnEcoles_clicked();
    void on_BtnEcoles_2_clicked();
    void refreshEcoleTable();
    void on_BtnAjouter_clicked();
    void on_BtnAnnuler_clicked();
    void on_BtnModifier_clicked();
    void on_BtnSupprimer_clicked();
    void on_tableView_clicked(const QModelIndex &index);

    // ---- Véhicules ----
    void on_BtnVehicules_clicked();
    void on_BtnVehicules_2_clicked();
    void on_ajoutev_clicked();
    void on_annulev_clicked();
    void on_stat_clicked();
    void on_exporter2_clicked();
    void on_trier_2_clicked();
    void on_rechercher_2_clicked();
    void on_modifier_clicked();
    void on_supprimer_clicked();
    void on_suivi_clicked();
    void on_verifier_clicked();
    void on_actualiser_clicked();
    void chargerFormulaireDepuisTable(int row, int column);

    // ---- Divers ----
    void on_pushButton_clicked();
    void on_table_doubleClicked(const QModelIndex &index);

    void on_exporter_2_clicked();

private:
    Ui::CtOS *ui;

    // ---- Employés ----
    employe empSupp;

    // ---- Maisons ----
    Maison Mmaison;
    int m_currentSelectedID = -1;
    void refreshMaisonTable();
    void chargerMaisonParId();
    QString repondreQuestionMaison(const QString& question);
    QString repondreDepuisBaseMaison(const QString& question);
    QString repondreDepuisFichiersMaison(const QString& question);
    void chargerConnaissancesMaison();
    QMap<QString, QStringList> m_connaissancesMaison;
    QMap<QString, QString> m_memoireMaison;
    QList<int> m_idsMaisons;
    QStringList m_typesMaisons;
    QStringList m_etatsMaisons;
    QStringList m_villesMaisons;
    void chargerValeursUniquesMaisons();
    void apprendreNouvelleReponseMaison(const QString& question, const QString& reponse);

    // ---- Écoles ----
    GestionEcole m_ecole;
    QSortFilterProxyModel* m_proxy_ecole = nullptr;
    EcoleRow readEcoleForm() const;
    void fillEcoleFormFromRow(int sourceRow);
    void clearEcoleForm();

    // ---- Véhicules ----
    gvehicule Vtmp;              // objet CRUD véhicule
    int selectedId = -1;         // ID du véhicule sélectionné
    QStringList diagnosticList;  // liste des véhicules à vérifier
};

#endif // CTOS_H
