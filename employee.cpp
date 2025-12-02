#include "employe.h"


employe::employe(){
    id_emp = 0;
    nom = "";
    prenom = "";
    tele = 0;
    poste = "";
    salaire = 0;
    mdp = "";
    mail = "";
    add = "";
    date = "";
    statut = "";


}

int employe::genererID()
{
    QSqlQuery query;
    query.prepare("SELECT MAX(ID_EMPLOYE) FROM GS_EMPLOYE");
    int newId = 1;

    if (query.exec() && query.next()) {

        int lastId = query.value(0).toInt();
        newId = lastId + 1;
    }

    return newId;
}

employe::employe(int id_emp,QString nom,QString prenom,int tele,QString poste,float salaire,QString mdp,QString mail,QString add,QString date,QString statut){


    this->id_emp = id_emp;
    this->nom = nom;
    this->prenom = prenom;
    this->tele = tele;
    this->poste = poste;
    this->salaire = salaire;
    this->mdp = mdp;
    this->mail = mail;
    this->add = add;
    this->date = date;
    this->statut = statut;
}
bool employe::ajouter(){
    QSqlQuery query;

    id_emp = genererID();

    QString res = QString::number(id_emp);
    QString res1 = QString::number(tele);
    QString res2 = QString::number(salaire);

    query.prepare("insert into GS_EMPLOYE (ID_EMPLOYE,NOM,PRENOM,TELEPHONE,POSTE,SALAIRE,MAIL,ADRESSE,STATUT,MDP,DATEBCH)""values (:ID,:NOM,:PRENOM,:TELEPHONE,:POSTE,:SALAIRE,:MAIL,:ADRESSE,:STATUT,:MDP,:DATEBCH)");

    query.bindValue(":ID",res);
    query.bindValue(":NOM",nom);
    query.bindValue(":PRENOM",prenom);
    query.bindValue(":TELEPHONE",res1);
    query.bindValue(":POSTE",poste);
    query.bindValue(":SALAIRE",res2);
    query.bindValue(":MAIL",mail);
    query.bindValue(":ADRESSE",add);
    query.bindValue(":STATUT",statut);
    query.bindValue(":MDP",mdp);
    query.bindValue(":DATEBCH",date);

    return query.exec();
}

bool employe::supp(QString idEMP){

    QSqlQuery query;


    query.prepare("Delete from GS_EMPLOYE where ID_EMPLOYE = :ids ");
    query.bindValue(":ids",idEMP);

    return query.exec();

}

QSqlQueryModel * employe::afficher(){

    QSqlQueryModel * model=new QSqlQueryModel();

    model->setQuery("select ID_EMPLOYE, NOM, PRENOM, TELEPHONE, MAIL, POSTE from SMARTCITY.GS_EMPLOYE");
    model->setHeaderData(0,Qt::Horizontal,QObject::tr("ID_EMPLOYE"));
    model->setHeaderData(1,Qt::Horizontal,QObject::tr("NOM"));
    model->setHeaderData(2,Qt::Horizontal,QObject::tr("PRENOM"));
    model->setHeaderData(3,Qt::Horizontal,QObject::tr("TELEPHONE"));
    model->setHeaderData(4,Qt::Horizontal,QObject::tr("MAIL"));
    model->setHeaderData(5,Qt::Horizontal,QObject::tr("POSTE"));
    return model;
}

bool employe::update(int id_emp,QString nom,QString prenom,int tele,QString poste,float salaire,QString mdp,QString mail,QString add,QString date,QString statut){

    QSqlQuery query;

    QString res = QString::number(id_emp);
    QString res1 = QString::number(tele);
    QString res2 = QString::number(salaire);

    query.prepare("UPDATE GS_EMPLOYE SET NOM=:NOM, PRENOM=:PRENOM, TELEPHONE=:TELEPHONE, POSTE=:POSTE, SALAIRE=:SALAIRE, MAIL=:MAIL, ADRESSE=:ADRESSE, STATUT=:STATUT, MDP=:MDP, DATEBCH=:DATEBCH WHERE ID_EMPLOYE=:ID");


    query.bindValue(":ID",res);
    query.bindValue(":NOM",nom);
    query.bindValue(":PRENOM",prenom);
    query.bindValue(":TELEPHONE",res1);
    query.bindValue(":POSTE",poste);
    query.bindValue(":SALAIRE",res2);
    query.bindValue(":MAIL",mail);
    query.bindValue(":ADRESSE",add);
    query.bindValue(":STATUT",statut);
    query.bindValue(":MDP",mdp);
    query.bindValue(":DATEBCH",date);

    return query.exec();



}


employe employe::chargerEmploye(int id)
{
    QSqlQuery query;
    query.prepare("SELECT ID_EMPLOYE, NOM, PRENOM, TELEPHONE, POSTE, SALAIRE, MAIL, ADRESSE, STATUT, MDP, DATEBCH "
                  "FROM GS_EMPLOYE WHERE ID_EMPLOYE = :id");
    query.bindValue(":id", id);

    employe Em;

    if (query.exec() && query.next())
    {
        Em = employe(
            query.value("ID_EMPLOYE").toInt(),
            query.value("NOM").toString(),
            query.value("PRENOM").toString(),
            query.value("TELEPHONE").toInt(),
            query.value("POSTE").toString(),
            query.value("SALAIRE").toFloat(),
            query.value("MAIL").toString(),
            query.value("ADRESSE").toString(),
            query.value("STATUT").toString(),
            query.value("MDP").toString(),
            query.value("DATEBCH").toString()
            );
    }

    return Em;
}


