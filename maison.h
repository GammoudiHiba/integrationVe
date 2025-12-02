#ifndef MAISON_H
#define MAISON_H

#include <QString>
#include <QTableWidget>
#include <QGraphicsScene>
#include<QSqlRecord>
#include <QString>
#include <QTableWidget>
#include <QtCharts/QChartView>
#include <QtCharts/QChart>
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarSet>
#include <QtCharts/QBarCategoryAxis>
#include <QtCharts/QValueAxis>



class Maison
{
    QString adresse;
    QString surface;
    QString type;
    QString nbr_pieces;
    QString annee_constr;
    QString etat;
    QString occup;
    int id;
    QGraphicsScene *sceneStatistiquesMaison = nullptr;
    QChartView *chartViewMaison = nullptr;

    // Dans maison.h, en haut (après les #include)
    struct InfoMaisonSurface {
        int id;
        QString adresse;
        QString surface;
    };
public:
    Maison();
    Maison(
        const QString &adresse,
        const QString &surface,
        const QString &type,
        const QString &nbr_pieces,
        const QString &annee_constr,
        const QString &etat,
        const QString &occup
        );


    // Getters
    QString getAdresse() const { return adresse; }
    QString getSurface() const { return surface; }
    QString getType() const { return type; }
    QString getNbr_pieces() const { return nbr_pieces; }
    QString getAnnee_constr() const { return annee_constr; }
    QString getEtat() const { return etat; }
    QString getOccup() const { return occup; }
    int getID() const { return id; }

    // Setters
    void setAdresse(const QString &a) { adresse = a; }
    void setSurface(const QString &s) { surface = s; }
    void setType(const QString &t) { type = t; }
    void setNbr_pieces(const QString &n) { nbr_pieces = n; }
    void setAnnee_constr(const QString &a) { annee_constr = a; }
    void setEtat(const QString &e) { etat = e; }
    void setOccup(const QString &o) { occup = o; }
    void setID(int i) { id = i; }

    // Database operations
    bool ajouter();
    static bool supprimer(int id);
    static bool chargerDonnees(QTableWidget *table);
    static bool modifier(int id, const QString &adresse, const QString &surface,
                         const QString &type, const QString &nbr_pieces,
                         const QString &annee_constr, const QString &etat,
                         const QString &occup);

    static void trier(QTableWidget *table, const QString &type);
    void rechercherParAdresseSQL(QTableWidget *table, const QString &adresseRecherche);

    void StatistiquesParType(QGraphicsView *graphicsView);
     // estimation

    static bool chargerMaisonParId(int id, QString& type, int& nbPieces);
    // Fonctions pour l'assistant
    static QList<int> chargerIdsMaisons();
    static QStringList chargerTypesMaisons();
    static QStringList chargerEtatsMaisons();
    static QStringList chargerVillesMaisons();
    static QSqlRecord rechercherMaisonParId(int id);
    static QList<QPair<int, QString>> rechercherMaisonsParType(const QString &type);
    static QList<QPair<int, QString>> rechercherMaisonsParVille(const QString &ville);
    static QList<QPair<int, QString>> rechercherMaisonsParEtat(const QString &etat);
    static QList<QPair<int, QString>> rechercherMaisonsOccupees(bool occupee);
    static QList<QPair<int, QString>> rechercherMaisonsParAnnee(int annee);
    static QList<InfoMaisonSurface> rechercherMaisonsParSurface(const QString &operateur, int valeur);
    static QList<QPair<int, QString>> rechercherMaisonsParPieces(int nb);

    static int compterTotalMaisons();
    static int compterMaisonsNonOccupees();

};

#endif // MAISON_H
