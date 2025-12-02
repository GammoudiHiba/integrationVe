#include "maison.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QObject>
#include <QSqlRecord>
#include <QtCharts/QChartView>
#include <QtCharts/QChart>
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarSet>
#include <QtCharts/QBarCategoryAxis>
#include <QtCharts/QValueAxis>

Maison::Maison()
{
}

Maison::Maison(const QString &adresse, const QString &surface, const QString &type,
               const QString &nbr_pieces, const QString &annee_constr, const QString &etat,
               const QString &occup)
    : adresse(adresse), surface(surface), type(type),
    nbr_pieces(nbr_pieces), annee_constr(annee_constr),
    etat(etat), occup(occup)
{
}

bool Maison::ajouter()
{
    QSqlQuery query;
    query.prepare("INSERT INTO MAISON (ADRESSE, SURFACE, TYPE_M, NB_PIECES, "
                  "ANNEE_CONSTR, ETAT_M, OCCUPATION) "
                  "VALUES (:adresse, :surface, :type, :nbr_pieces, :annee_constr, :etat, :occup)");

    query.bindValue(":adresse", adresse);
    query.bindValue(":surface", surface);
    query.bindValue(":type", type);
    query.bindValue(":nbr_pieces", nbr_pieces);
    query.bindValue(":annee_constr", annee_constr);
    query.bindValue(":etat", etat);
    query.bindValue(":occup", occup);



    if (!query.exec()) {
        qDebug() << "Erreur SQL Maison:" << query.lastError().text();
        return false;
    }
    return true;
}

bool Maison::supprimer(int id)
{
    QSqlQuery query;
    query.prepare("DELETE FROM MAISON WHERE ID_MAISON = :id");
    query.bindValue(":id", id);

    if (!query.exec()) {
        qDebug() << "Erreur suppression Maison:" << query.lastError().text();
        return false;
    }
    return true;
}

bool Maison::modifier(int id, const QString &adresse, const QString &surface,
                      const QString &type, const QString &nbr_pieces,
                      const QString &annee_constr, const QString &etat,
                      const QString &occup)
{
    QSqlQuery query;
    query.prepare("UPDATE MAISON SET "
                  "ADRESSE = :adresse, "
                  "SURFACE = :surface, "
                  "TYPE_M = :type, "
                  "NB_PIECES = :nbr_pieces, "
                  "ANNEE_CONSTR = :annee_constr, "
                  "ETAT_M = :etat, "
                  "OCCUPATION = :occup "
                  "WHERE ID_MAISON = :id");

    query.bindValue(":id", id);
    query.bindValue(":adresse", adresse);
    query.bindValue(":surface", surface);
    query.bindValue(":type", type);
    query.bindValue(":nbr_pieces", nbr_pieces);
    query.bindValue(":annee_constr", annee_constr);
    query.bindValue(":etat", etat);
    query.bindValue(":occup", occup);

    if (!query.exec()) {
        qDebug() << "Erreur SQL modifier Maison:" << query.lastError().text();
        return false;
    }
    return true;
}
bool Maison::chargerDonnees(QTableWidget *table)
{
    if (!table) return false;

    table->setRowCount(0);
    table->setColumnCount(8);
    table->setHorizontalHeaderLabels({
        QObject::tr("ID"), QObject::tr("Adresse"), QObject::tr("Surface"),
        QObject::tr("Type"), QObject::tr("Nb pieces"), QObject::tr("Annee construction"),
        QObject::tr("État"), QObject::tr("Occupée")
    });

    QSqlQuery query("SELECT ID_MAISON, ADRESSE, SURFACE, TYPE_M, NB_PIECES, "
                    "ANNEE_CONSTR, ETAT_M, OCCUPATION "
                    "FROM MAISON ORDER BY ID_MAISON");

    while (query.next()) {
        int row = table->rowCount();
        table->insertRow(row);
        for (int col = 0; col < 8; ++col) {
            QString value = query.value(col).toString();

            table->setItem(row, col, new QTableWidgetItem(value));
        }
    }

    table->resizeColumnsToContents();
    return true;
}

void Maison::trier(QTableWidget *table, const QString &typeSelectionne)
{
    if (!table) return;

    table->setRowCount(0); // vider le tableau

    // -------------------------
    // 1️⃣ MAISON DU TYPE SELECTIONNÉ
    // -------------------------
    QSqlQuery query1;
    query1.prepare("SELECT ID_MAISON, ADRESSE, SURFACE, TYPE_M, NB_PIECES, "
                   "ANNEE_CONSTR, ETAT_M, OCCUPATION "
                   "FROM MAISON WHERE TYPE_M = :type "
                   "ORDER BY ID_MAISON");
    query1.bindValue(":type", typeSelectionne);
    query1.exec();

    while (query1.next()) {
        int row = table->rowCount();
        table->insertRow(row);
        for (int col = 0; col < 8; ++col)
            table->setItem(row, col, new QTableWidgetItem(query1.value(col).toString()));
    }

    // -------------------------
    // TROUVER LES AUTRES TYPES DISTINCTS
    // -------------------------
    QSqlQuery queryTypes;
    queryTypes.prepare("SELECT DISTINCT TYPE_M FROM MAISON WHERE TYPE_M != :type");
    queryTypes.bindValue(":type", typeSelectionne);
    queryTypes.exec();

    QStringList autresTypes;
    while (queryTypes.next()) {
        autresTypes.append(queryTypes.value(0).toString());
    }

    // -------------------------
    // AFFICHER CHAQUE TYPE ENSEMBLE (groupé)
    // -------------------------
    for (const QString &t : autresTypes) {
        QSqlQuery queryGroup;
        queryGroup.prepare("SELECT ID_MAISON, ADRESSE, SURFACE, TYPE_M, NB_PIECES, "
                           "ANNEE_CONSTR, ETAT_M, OCCUPATION "
                           "FROM MAISON WHERE TYPE_M = :t "
                           "ORDER BY ID_MAISON");
        queryGroup.bindValue(":t", t);
        queryGroup.exec();

        while (queryGroup.next()) {
            int row = table->rowCount();
            table->insertRow(row);
            for (int col = 0; col < 8; ++col)
                table->setItem(row, col, new QTableWidgetItem(queryGroup.value(col).toString()));
        }
    }

    table->resizeColumnsToContents();
}


void Maison::rechercherParAdresseSQL(QTableWidget *table, const QString &adresseRecherche)
{
    if (!table) return;

    table->setRowCount(0); // vider le tableau

    if (adresseRecherche.isEmpty()) {
        // Ne rien afficher si le champ est vide
        return;
    }

    QSqlQuery query;
    query.prepare("SELECT ID_MAISON, ADRESSE, SURFACE, TYPE_M, NB_PIECES, "
                  "ANNEE_CONSTR, ETAT_M, OCCUPATION "
                  "FROM MAISON WHERE ADRESSE LIKE :adresse ORDER BY ID_MAISON");
    query.bindValue(":adresse", "%" + adresseRecherche + "%"); // recherche partielle

    if (!query.exec()) {
        qDebug() << "Erreur SQL recherche Maison:" << query.lastError().text();
        return;
    }

    while (query.next()) {
        int row = table->rowCount();
        table->insertRow(row);
        for (int col = 0; col < 8; ++col) {
            table->setItem(row, col, new QTableWidgetItem(query.value(col).toString()));
        }
    }

    table->resizeColumnsToContents();
}


// Statistiques responsive pour chartView_3
void Maison::StatistiquesParType(QGraphicsView *graphicsView)
{
    if (!graphicsView)
        return;

    // 1️⃣ Lire les stats depuis la base
    QSqlQuery query("SELECT TYPE_M, COUNT(*) FROM MAISON GROUP BY TYPE_M");
    QMap<QString, int> statistiquesParTypeMaison;

    while (query.next()) {
        statistiquesParTypeMaison[query.value(0).toString()] =
            query.value(1).toInt();
    }

    if (statistiquesParTypeMaison.isEmpty())
        return;

    QStringList labels = statistiquesParTypeMaison.keys();


    // 2️⃣ Construire le graphique
    QBarSet *set = new QBarSet("Nombre de maisons");
    for (const QString &type : labels) {
        *set << statistiquesParTypeMaison.value(type, 0);
    }

    QBarSeries *series = new QBarSeries();
    series->append(set);


    // 3️⃣ Construire la chart
    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Statistiques des maisons par Type");
    chart->setAnimationOptions(QChart::SeriesAnimations);
    chart->legend()->setVisible(false);

    // Axe X (types)
    QBarCategoryAxis *axisX = new QBarCategoryAxis();
    axisX->append(labels);
    chart->addAxis(axisX, Qt::AlignBottom);
    series->attachAxis(axisX);

    // Axe Y (nombre)
    QValueAxis *axisY = new QValueAxis();
    axisY->setTitleText("Nombre de maisons");
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);


    // 4️⃣ Scene + ChartView responsive
    if (!sceneStatistiquesMaison) {
        sceneStatistiquesMaison = new QGraphicsScene();
        graphicsView->setScene(sceneStatistiquesMaison);
    }

    if (!chartViewMaison) {
        chartViewMaison = new QChartView();
        chartViewMaison->setRenderHint(QPainter::Antialiasing);
        chartViewMaison->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

        sceneStatistiquesMaison->addWidget(chartViewMaison);  // Ajouter UNE SEULE FOIS
    }

    // Mettre à jour la chart existante
    chartViewMaison->setChart(chart);

    // Nettoyer la scène (mais NE PAS supprimer le widget)
    sceneStatistiquesMaison->setSceneRect(graphicsView->rect());
    chartViewMaison->resize(graphicsView->size());
}

//estimation
bool Maison::chargerMaisonParId(int id, QString& type, int& nbPieces)
{
    QSqlQuery query;
    query.prepare("SELECT "
                  "CASE TYPE_M "
                  "WHEN 'Apprtmnt' THEN 'Apprtmnt' "
                  "ELSE TYPE_M END AS TYPE_M, "
                  "NB_PIECES "
                  "FROM MAISON WHERE ID_MAISON = :id");
    query.bindValue(":id", id);

    if (!query.exec() || !query.next()) {
        return false;
    }

    type = query.value(0).toString();
    nbPieces = query.value(1).toInt();
    return true;
}
// ============= FONCTIONS POUR assistant =============

QList<int> Maison::chargerIdsMaisons()
{
    QList<int> ids;
    QSqlQuery q("SELECT ID_MAISON FROM MAISON");
    while (q.next()) {
        ids.append(q.value(0).toInt());
    }
    return ids;
}

QStringList Maison::chargerTypesMaisons()
{
    QStringList types;
    QSqlQuery q("SELECT DISTINCT TYPE_M FROM MAISON");
    while (q.next()) {
        QString t = q.value(0).toString();
        if (!types.contains(t, Qt::CaseInsensitive))
            types.append(t);
    }
    return types;
}

QStringList Maison::chargerEtatsMaisons()
{
    QStringList etats;
    QSqlQuery q("SELECT DISTINCT ETAT_M FROM MAISON");
    while (q.next()) {
        QString e = q.value(0).toString();
        if (!etats.contains(e, Qt::CaseInsensitive))
            etats.append(e);
    }
    return etats;
}

QStringList Maison::chargerVillesMaisons()
{
    QStringList villes;
    QSqlQuery q("SELECT ADRESSE FROM MAISON");
    while (q.next()) {
        QString adr = q.value(0).toString().trimmed();
        QStringList parts = adr.split(',');
        QString ville = parts.size() > 1 ? parts.last().trimmed() : adr;
        if (!villes.contains(ville, Qt::CaseInsensitive))
            villes.append(ville);
    }
    return villes;
}

QSqlRecord Maison::rechercherMaisonParId(int id)
{
    QSqlQuery q;
    q.prepare("SELECT ID_MAISON, ADRESSE, TYPE_M, ETAT_M, NB_PIECES, OCCUPATION, SURFACE, ANNEE_CONSTR FROM MAISON WHERE ID_MAISON = ?");
    q.addBindValue(id);
    if (q.exec() && q.next()) {
        return q.record();
    }
    return QSqlRecord();
}

QList<QPair<int, QString>> Maison::rechercherMaisonsParType(const QString &type)
{
    QList<QPair<int, QString>> result;
    QSqlQuery q;
    q.prepare("SELECT ID_MAISON, ADRESSE FROM MAISON WHERE TYPE_M = ?");
    q.addBindValue(type);
    if (q.exec()) {
        while (q.next()) {
            result.append({q.value(0).toInt(), q.value(1).toString()});
        }
    }
    return result;
}

QList<QPair<int, QString>> Maison::rechercherMaisonsParVille(const QString &ville)
{
    QList<QPair<int, QString>> result;
    QSqlQuery q;
    q.prepare("SELECT ID_MAISON, ADRESSE FROM MAISON WHERE ADRESSE LIKE ?");
    q.addBindValue("%" + ville + "%");
    if (q.exec()) {
        while (q.next()) {
            result.append({q.value(0).toInt(), q.value(1).toString()});
        }
    }
    return result;
}

QList<QPair<int, QString>> Maison::rechercherMaisonsParEtat(const QString &etat)
{
    QList<QPair<int, QString>> result;
    QSqlQuery q;
    q.prepare("SELECT ID_MAISON, ADRESSE FROM MAISON WHERE UPPER(ETAT_M) LIKE UPPER(?)");
    q.addBindValue("%" + etat.toUpper() + "%");
    if (q.exec()) {
        while (q.next()) {
            result.append({q.value(0).toInt(), q.value(1).toString()});
        }
    }
    return result;
}

QList<QPair<int, QString>> Maison::rechercherMaisonsOccupees(bool occupee)
{
    QList<QPair<int, QString>> result;
    QSqlQuery q;
    if (occupee) {
        q.prepare("SELECT ID_MAISON, ADRESSE FROM MAISON WHERE UPPER(OCCUPATION) LIKE UPPER('%oui%') OR OCCUPATION = '1' OR OCCUPATION = 'true'");
    } else {
        q.prepare("SELECT ID_MAISON, ADRESSE FROM MAISON WHERE UPPER(OCCUPATION) LIKE UPPER('%non%') OR OCCUPATION = '0' OR OCCUPATION = 'false' OR OCCUPATION = ''");
    }
    if (q.exec()) {
        while (q.next()) {
            result.append({q.value(0).toInt(), q.value(1).toString()});
        }
    }
    return result;
}

QList<QPair<int, QString>> Maison::rechercherMaisonsParAnnee(int annee)
{
    QList<QPair<int, QString>> result;
    QSqlQuery q;
    q.prepare("SELECT ID_MAISON, ADRESSE FROM MAISON WHERE ANNEE_CONSTR = ?");
    q.addBindValue(QString::number(annee));
    if (q.exec()) {
        while (q.next()) {
            result.append({q.value(0).toInt(), q.value(1).toString()});
        }
    }
    return result;
}

QList<QPair<int, QString>> Maison::rechercherMaisonsParPieces(int nb)
{
    QList<QPair<int, QString>> result;
    QSqlQuery q;
    q.prepare("SELECT ID_MAISON, ADRESSE FROM MAISON WHERE NB_PIECES = ?");
    q.addBindValue(nb);
    if (q.exec()) {
        while (q.next()) {
            result.append({q.value(0).toInt(), q.value(1).toString()});
        }
    }
    return result;
}

QList<Maison::InfoMaisonSurface> Maison::rechercherMaisonsParSurface(const QString &operateur, int valeur)
{
    QList<Maison::InfoMaisonSurface> result;
    QString op = "=";
    if (operateur == "<" || operateur == "inférieure à") op = "<";
    else if (operateur == ">" || operateur == "supérieure à") op = ">";

    QSqlQuery q;
    q.prepare(QString("SELECT ID_MAISON, ADRESSE, SURFACE FROM MAISON WHERE CAST(SUBSTR(SURFACE, 1, INSTR(SURFACE || ' ', ' ')) AS INTEGER) %1 ?").arg(op));
    q.addBindValue(valeur);
    if (q.exec()) {
        while (q.next()) {
            Maison::InfoMaisonSurface m;
            m.id = q.value(0).toInt();
            m.adresse = q.value(1).toString();
            m.surface = q.value(2).toString();
            result.append(m);
        }
    }
    return result;
}
int Maison::compterTotalMaisons()
{
    QSqlQuery q("SELECT COUNT(*) FROM MAISON");
    if (q.exec() && q.next()) return q.value(0).toInt();
    return 0;
}

int Maison::compterMaisonsNonOccupees()
{
    QSqlQuery q("SELECT COUNT(*) FROM MAISON WHERE UPPER(OCCUPATION) LIKE UPPER('%non%') OR OCCUPATION = '0' OR OCCUPATION = 'false' OR OCCUPATION = ''");
    if (q.exec() && q.next()) return q.value(0).toInt();
    return 0;
}
