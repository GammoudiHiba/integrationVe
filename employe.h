#ifndef EMPLOYE_H
#define EMPLOYE_H
#include <QString>
#include <QSqlQuery>
#include <QSqlQueryModel>



class employe {

private:
    int id_emp;
    QString nom;
    QString prenom;
    int tele;
    QString poste;
    float salaire;
    QString mdp;
    QString mail;
    QString add;
    QString date;
    QString statut;

public:
    employe();
    employe(int,QString,QString,int,QString,float,QString,QString,QString,QString,QString);
    int genererID();
    bool ajouter();
    QSqlQueryModel * afficher();
    bool supp(QString);
    bool update(int,QString,QString,int,QString,float,QString,QString,QString,QString,QString);
    employe chargerEmploye(int);

    int getid() const { return id_emp; }
    QString getnom() const { return nom; }
    QString getprenom() const { return prenom; }
    int gettele() const { return tele; }
    QString getposte() const { return poste; }
    float getsalaire() const { return salaire; }
    QString getmail() const { return mail; }
    QString getadd() const { return add; }
    QString getstatut() const { return statut; }
    QString getmdp() const { return mdp; }
    QString getdate() const { return date; }




};




#endif // EMPLOYE_H
