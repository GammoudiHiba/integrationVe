#include "ctos.h"
#include "ui_ctos.h"
#include "employe.h"
#include "maison.h"
#include "gestionecole.h"
#include <QMessageBox>
#include <QTableWidgetItem>
#include <QAbstractItemView>
#include <QRegularExpression>
#include <QCoreApplication>
#include <QDebug>
#include <QSqlError>
#include <QPrinter>
#include <QPainter>
#include <QFileDialog>

// chat
#include <QtCharts/QChartView>
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarSet>
#include <QtCharts/QBarCategoryAxis>
#include <QtCharts/QValueAxis>
#include <QtCharts/QChart>
#include <QGraphicsScene>
#include <QPainter>
// autres includes existants...
#include <QtCharts>
#include <QString>

//assistant
#include <QRandomGenerator>
#include <QFile>
#include <QTextStream>

// DEBUT GS-EMPLOYE

void CtOS::on_pushButton_emp_ajouter_clicked(){


    QString nom=ui->lineEdit_nom_emp->text();
    QString prenom=ui->lineEdit_pr_emp->text();
    int tele=ui->lineEdit_tele_emp->text().toInt();
    QString poste=ui->lineEdit_pst_emp->text();
    float salaire=ui->lineEdit_slr_emp->text().toFloat();
    QString mdp=ui->lineEdit_mdp_emp->text();
    QString mail=ui->lineEdit_m_emp->text();
    QString add=ui->lineEdit_add_emp->text();
    QString date=ui->lineEdit_dt_emp->text();
    QString statut=ui->Statut->currentText();

    employe emp(0,nom,prenom,tele,poste,salaire,mdp,mail,add,date,statut);

    bool test=emp.ajouter();



    if(test){
        ui->table->setModel(empSupp.afficher());
        QMessageBox::information(nullptr,QObject::tr("ok"),QObject::tr("ajout effectue \n ""click cancel to exit"), QMessageBox::Cancel);

    }else
        QMessageBox::critical(nullptr,QObject::tr("not ok"),QObject::tr("ajout non effectue \n ""click cancel to exit"), QMessageBox::Cancel);


}


void CtOS::on_suppr_emp_clicked(){

    QString id_SUPP=ui->lineEdit_10_emp->text();

    bool tests=empSupp.supp(id_SUPP);

    if(tests){
        ui->table->setModel(empSupp.afficher());
        QMessageBox::information(nullptr,QObject::tr("ok"),QObject::tr("supp effectue \n ""click cancel to exit"), QMessageBox::Cancel);

    }else
        QMessageBox::critical(nullptr,QObject::tr("not ok"),QObject::tr("supp non effectue \n ""click cancel to exit"), QMessageBox::Cancel);


}


void CtOS::on_miseajour_emp_clicked(){

    int id_emp=ui->lineEdit_10_emp->text().toInt();
    QString nom=ui->lineEdit_nom_emp->text();
    QString prenom=ui->lineEdit_pr_emp->text();
    int tele=ui->lineEdit_tele_emp->text().toInt();
    QString poste=ui->lineEdit_pst_emp->text();
    float salaire=ui->lineEdit_slr_emp->text().toFloat();
    QString mdp=ui->lineEdit_mdp_emp->text();
    QString mail=ui->lineEdit_m_emp->text();
    QString add=ui->lineEdit_add_emp->text();
    QString date=ui->lineEdit_dt_emp->text();
    QString statut=ui->Statut->currentText();

    employe emupdate;
    bool test=emupdate.update(id_emp,nom,prenom,tele,poste,salaire,mdp,mail,add,date,statut);

    if(test){
        ui->table->setModel(empSupp.afficher());
        QMessageBox::information(nullptr,QObject::tr("ok"),QObject::tr("update effectue \n ""click cancel to exit"), QMessageBox::Cancel);

    }else
        QMessageBox::critical(nullptr,QObject::tr("not ok"),QObject::tr("update non effectue \n ""click cancel to exit"), QMessageBox::Cancel);


}


void CtOS::on_table_doubleClicked(const QModelIndex &index)
{
    int row = index.row();
    int id = ui->table->model()->data(ui->table->model()->index(row, 0)).toInt();

    employe Em;
    Em = Em.chargerEmploye(id);


    ui->lineEdit_10_emp->setText(QString::number(Em.getid()));
    ui->lineEdit_nom_emp->setText(Em.getnom());
    ui->lineEdit_pr_emp->setText(Em.getprenom());
    ui->lineEdit_tele_emp->setText(QString::number(Em.gettele()));
    ui->lineEdit_pst_emp->setText(Em.getposte());
    ui->lineEdit_slr_emp->setText(QString::number(Em.getsalaire()));
    ui->lineEdit_m_emp->setText(Em.getmail());
    ui->lineEdit_add_emp->setText(Em.getadd());
    ui->Statut->setCurrentText(Em.getstatut());
    ui->lineEdit_mdp_emp->setText(Em.getmdp());
    ui->lineEdit_dt_emp->setText(Em.getdate());
}




// FIN GS-EMPLOYE


///////////////////////////////////////////////////////////// DEBUT PARTIE MAISON///////////////////////////////////////////////////////////////////////////////////

void CtOS::refreshMaisonTable()
{
    Maison::chargerDonnees(ui->tableWidget_4);
    m_currentSelectedID = -1;
    Mmaison.StatistiquesParType(ui->chartView_3);
    // Rendre le tableau en lecture seule
    ui->tableWidget_4->setEditTriggers(QAbstractItemView::NoEditTriggers);
}

void CtOS::on_btn_ajout_M_3_clicked()
{
    QString adresse = ui->lineEdit_Madresse_3->text().simplified();
    QString surfaceStr = ui->lineEdit_Msurface_3->text().trimmed(); // ← pour validation
    QString surfaceUnit = ui->lineEdit_M2->text().trimmed();
    QString surface = surfaceStr + " " + surfaceUnit; // ← affectation, pas déclaration

    // Nettoyer manuellement : supprimer espaces au début/fin
    surfaceStr = surfaceStr.trimmed();

    QString type = ui->comboBox_Mtype_3->currentText();
    QString pieces = QString::number(ui->spinBox_Mpieces_3->value());
    QString etat = ui->comboBox_Metat_3->currentText();
    QString annee = ui->comboBox_Mannee_3->currentText();
    QString occup;

    // === Contrôle occupation ===
    if (ui->checkBox_Moui_3->isChecked() && ui->checkBox_Mnon_3->isChecked()) {
        QMessageBox::critical(this, "Erreur", "Vous ne pouvez pas sélectionner les deux !");
        return;
    }
    if (ui->checkBox_Moui_3->isChecked())
        occup = "oui";
    else if (ui->checkBox_Mnon_3->isChecked())
        occup = "non";
    else {
        QMessageBox::critical(this, "Erreur", "Choisissez 'oui' ou 'non' !");
        return;
    }


    // Adresse
    if(adresse.isEmpty()){
        QMessageBox::warning(this, "Erreur", "L'adresse ne doit pas être vide.");
        return;
    }
    // === Champs requis ===
    if (adresse.isEmpty() || surfaceStr.isEmpty() || type.isEmpty() || pieces.isEmpty()
        || etat.isEmpty() || annee.isEmpty() || occup.isEmpty()) {
        QMessageBox::critical(this, "Erreur", "Tous les champs sont requis !");
        return;
    }

    // === CONTRÔLE SURFACE : nombre positif ===
    bool ok = false;
    double val = surfaceStr.toDouble(&ok);

    if (!ok || val <= 0) {
        QMessageBox::critical(this, "Erreur", "La surface doit être un nombre positif (ex: 120).");
        return;
    }


    Maison M(adresse, surface, type, pieces, annee, etat, occup);
    if (M.ajouter()) {
        QMessageBox::information(this, "Succès", "Maison ajoutée !");
        refreshMaisonTable();
    } else {
        QMessageBox::critical(this, "Erreur", "Échec de l'ajout.");
    }

    // Vider le formulaire après ajout
    ui->lineEdit_Madresse_3->clear();
    ui->lineEdit_Msurface_3->clear();
    ui->comboBox_Mtype_3->setCurrentIndex(0);
    ui->spinBox_Mpieces_3->setValue(0);
    ui->comboBox_Mannee_3->setCurrentIndex(0);
    ui->comboBox_Metat_3->setCurrentIndex(0);
    ui->checkBox_Moui_3->setChecked(false);
    ui->checkBox_Mnon_3->setChecked(false);
}

void CtOS::on_btn_annuler_M_3_clicked()
{
    ui->lineEdit_Madresse_3->clear();
    ui->lineEdit_Msurface_3->clear();
    ui->comboBox_Mtype_3->setCurrentIndex(0);
    ui->spinBox_Mpieces_3->setValue(0);
    ui->comboBox_Mannee_3->setCurrentIndex(0);
    ui->comboBox_Metat_3->setCurrentIndex(0);
    ui->checkBox_Moui_3->setChecked(false);
    ui->checkBox_Mnon_3->setChecked(false);

    // Recharger le tableau pour remettre les données à jour
    refreshMaisonTable();
}

void CtOS::on_btn_supprimer_M_3_clicked()
{
    int row = ui->tableWidget_4->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Erreur", "Sélectionnez une maison.");
        return;
    }

    QTableWidgetItem *item = ui->tableWidget_4->item(row, 0);
    if (!item) {
        QMessageBox::critical(this, "Erreur", "Impossible de lire l'ID.");
        return;
    }

    bool ok;
    int id = item->text().toInt(&ok);
    if (!ok || id <= 0) {
        QMessageBox::critical(this, "Erreur", "ID invalide.");
        return;
    }

    if (QMessageBox::question(this, "Confirmer", "Supprimer cette maison ?")
        == QMessageBox::No) return;

    if (Maison::supprimer(id)) {
        QMessageBox::information(this, "Succès", "Maison supprimée !");
        refreshMaisonTable();
    } else {
        QMessageBox::critical(this, "Erreur", "Échec de la suppression.");
    }
}

void CtOS::on_btn_Mtrier_3_clicked()
{
    QString type = ui->comboBox_Mtrier_3->currentText();
    Mmaison.trier(ui->tableWidget_4, type);
}
/////recherche avec btn///
void CtOS::on_btn_Mrechercher_3_clicked()
{
    QString adresse = ui->lineEdit_Mrechercher_3->text().trimmed();
    if (adresse.isEmpty()) {
        refreshMaisonTable();
    } else {
        Mmaison.rechercherParAdresseSQL(ui->tableWidget_4, adresse);
    }
}
///reafiche le tab avec tt les donnes des le vidage////
void CtOS::on_lineEdit_Mrechercher_3_textChanged(const QString &text)
{
    if (text.trimmed().isEmpty()) {
        refreshMaisonTable(); // Réaffiche tout dès que c'est vide
    }
    // Si ce n'est PAS vide → on ne fait rien ici
    // La recherche se fera seulement au clic sur le bouton
}

void CtOS::on_tableWidget_4_cellDoubleClicked(int row, int column)
{
    Q_UNUSED(column);

    if (row < 0) return;

    QTableWidgetItem *idItem = ui->tableWidget_4->item(row, 0);
    if (!idItem) return;

    bool ok;
    int id = idItem->text().toInt(&ok);
    if (!ok || id <= 0) return;

    // Remplir le formulaire
    ui->lineEdit_Madresse_3->setText(ui->tableWidget_4->item(row, 1)->text());
    QString surfaceBrut = ui->tableWidget_4->item(row, 2)->text();
    QString surfaceNombre = surfaceBrut.split(" ").first();
    ui->lineEdit_Msurface_3->setText(surfaceNombre);
    ui->comboBox_Mtype_3->setCurrentText(ui->tableWidget_4->item(row, 3)->text());
    ui->spinBox_Mpieces_3->setValue(ui->tableWidget_4->item(row, 4)->text().toInt());
    ui->comboBox_Mannee_3->setCurrentText(ui->tableWidget_4->item(row, 5)->text());
    ui->comboBox_Metat_3->setCurrentText(ui->tableWidget_4->item(row, 6)->text());

    QString occ = ui->tableWidget_4->item(row, 7)->text();
    ui->checkBox_Moui_3->setChecked(occ == "oui");
    ui->checkBox_Mnon_3->setChecked(occ == "non");

    // Stocker l'ID pour la modification
    m_currentSelectedID = id;

    // Activer le bouton "Modifier"
    ui->btn_modifier_M_3->setEnabled(true);
}

void CtOS::on_btn_modifier_M_3_clicked()
{
    if (m_currentSelectedID <= 0) {
        QMessageBox::warning(this, "Erreur", "Sélectionnez une maison.");
        return;
    }

    QString adresse = ui->lineEdit_Madresse_3->text().trimmed();
    // Adresse
    if(adresse.isEmpty()){
        QMessageBox::warning(this, "Erreur", "L'adresse ne doit pas être vide.");
        return;
    }
    QString surfaceNumber = ui->lineEdit_Msurface_3->text().trimmed();

    // === CONTRÔLE SURFACE : nombre positif (identique à l'ajout) ===
    bool ok = false;
    double val = surfaceNumber.toDouble(&ok);
    if (!ok || val <= 0) {
        QMessageBox::critical(this, "Erreur", "La surface doit être un nombre positif (ex: 120).");
        return;
    }

    QString surfaceUnit = ui->lineEdit_M2->text().trimmed();
    QString surface = surfaceNumber + " " + surfaceUnit;
    QString type = ui->comboBox_Mtype_3->currentText();
    QString nbr_pieces = QString::number(ui->spinBox_Mpieces_3->value());
    QString annee_constr = ui->comboBox_Mannee_3->currentText();
    QString etat = ui->comboBox_Metat_3->currentText();
    QString occup = ui->checkBox_Moui_3->isChecked() ? "oui" : "non";

    if (Maison::modifier(m_currentSelectedID, adresse, surface, type,
                         nbr_pieces, annee_constr, etat, occup)) {
        QMessageBox::information(this, "Succès", "Maison modifiée !");
        refreshMaisonTable();
    } else {
        QMessageBox::critical(this, "Erreur", "Échec de modification.");
    }
    ui->btn_modifier_M_3->setEnabled(false);

    //  Vider le formulaire après modification
    ui->lineEdit_Madresse_3->clear();
    ui->lineEdit_Msurface_3->clear();
    ui->comboBox_Mtype_3->setCurrentIndex(0);
    ui->spinBox_Mpieces_3->setValue(0);
    ui->comboBox_Mannee_3->setCurrentIndex(0);
    ui->comboBox_Metat_3->setCurrentIndex(0);
    ui->checkBox_Moui_3->setChecked(false);
    ui->checkBox_Mnon_3->setChecked(false);
    ui->btn_modifier_M_3->setEnabled(false);
    m_currentSelectedID = -1;
}

void CtOS::on_btn_Mexporter_3_clicked()
{
    QString fileName = QFileDialog::getSaveFileName(this, tr("Save PDF"), "", "*.pdf");
    if(fileName.isEmpty())
        return;

    QPrinter printer(QPrinter::PrinterResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(fileName);

    QString pdfContent;
    pdfContent += "<h1>Liste des Maisons</h1>";
    pdfContent += "<table border='1' cellspacing='0' cellpadding='2'>";
    pdfContent += "<tr>";

    // Headers
    for(int i = 0; i < ui->tableWidget_4->columnCount(); ++i)
    {
        pdfContent += "<th>" + ui->tableWidget_4->horizontalHeaderItem(i)->text() + "</th>";
    }
    pdfContent += "</tr>";

    // Data rows
    for(int row = 0; row < ui->tableWidget_4->rowCount(); ++row)
    {
        pdfContent += "<tr>";
        for(int col = 0; col < ui->tableWidget_4->columnCount(); ++col)
        {
            QString data = ui->tableWidget_4->item(row, col)->text();
            pdfContent += "<td>" + data + "</td>";
        }
        pdfContent += "</tr>";
    }
    pdfContent += "</table>";

    QTextDocument doc;
    doc.setHtml(pdfContent);
    doc.print(&printer);

    QMessageBox::information(this, tr("Export PDF"), tr("Exportation terminée avec succès !"));
}

void CtOS::on_btn_Mestimation_3_clicked()
{
    QString type = ui->comboBox_MtypeE_4->currentText();
    int pieces = ui->spinBox_MpiecesE_4->value();

    // === 1. Config dynamique (pas de tableau par pièce) ===
    struct Config {
        int base;      // prix à 0 pièce (en milliers de DT)
        int coef;      // augmentation par pièce
        int max;       // plafond optionnel (0 = pas de plafond)
    };

    QMap<QString, Config> configs = {
        {"Villa",     {300, 180, 2000}},
        {"Apprtmnt",  {100, 130, 1300}},
        {"Studio",    {80,   20,  300}},
        {"Duplex",    {250, 140, 1500}}
    };

    if (!configs.contains(type)) {
        ui->lineEdit_Mestimation_4->setText("Données non disponibles");
        return;
    }

    const Config& c = configs[type];
    int prixEstime = c.base + c.coef * pieces;

    // Appliquer un plafond si défini (optionnel, pour plus de réalisme)
    if (c.max > 0 && prixEstime > c.max) {
        prixEstime = c.max;
    }

    int min = prixEstime;
    int max = prixEstime + 100; // marge de +100k

    ui->lineEdit_Mestimation_4->setText(
        QString("Entre %1 000 DT et %2 000 DT").arg(min).arg(max)
        );
}

void CtOS::chargerMaisonParId()
{
    QString idText = ui->lineEdit_Mid_5->text().trimmed();

    // ✅ Si le champ ID est VIDE → vider les champs
    if (idText.isEmpty()) {
        ui->comboBox_MtypeE_4->setCurrentIndex(-1);
        ui->spinBox_MpiecesE_4->setValue(0);
        ui->lineEdit_Mestimation_4->clear();
        return;
    }

    // Convertir en entier
    bool ok;
    int id = idText.toInt(&ok);

    if (!ok || id <= 0) {
        QMessageBox::critical(this, "Erreur", "ID invalide.");
        return;
    }

    // 🔹 Appel à maison.cpp (pas de SQL ici !)
    QString type;
    int pieces;
    if (!Maison::chargerMaisonParId(id, type, pieces)) {
        QMessageBox::critical(this, "Erreur", "Maison non trouvée.");
        return;
    }

    // Mettre à jour l'interface
    ui->comboBox_MtypeE_4->setCurrentText(type);
    ui->spinBox_MpiecesE_4->setValue(pieces);
}
void CtOS::on_btn_Entrer_clicked()
{
    // Vérifier s'il y a une ligne sélectionnée dans le tableView
    QModelIndexList selection = ui->tableView->selectionModel()->selectedRows();

    if (selection.isEmpty()) {
        // Aucune maison sélectionnée → vider les champs
        ui->comboBox_MtypeE_4->setCurrentIndex(-1);
        ui->spinBox_MpiecesE_4->setValue(0);
        ui->lineEdit_Mestimation_4->clear();
    } else {
        // Charger les données de la maison sélectionnée
        int row = selection.first().row();
        auto model = ui->tableView->model();

        // ⚠️ ADAPTE LES INDEX DE COLONNE SELON TON TABLEAU :
        // Supposons : [0:ID, 1:Adresse, 2:Surface, 3:Type, 4:Pièces, 5:Année, 6:État, 7:Occupation]
        QString type = model->data(model->index(row, 3)).toString();
        int pieces = model->data(model->index(row, 4)).toInt();

        ui->comboBox_MtypeE_4->setCurrentText(type);
        ui->spinBox_MpiecesE_4->setValue(pieces);
        on_btn_Mestimation_3_clicked(); // relancer l'estimation
    }
}
///////////// assistant////
//  Chargement des connaissances depuis data/connaissances.txt
void CtOS::chargerConnaissancesMaison()
{
    m_connaissancesMaison.clear();
    m_memoireMaison.clear();

    // Chargement des connaissances
    QFile fileC("data/connaissances.txt");
    if (fileC.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&fileC);
        QString currentKey;
        QStringList currentReponses;

        while (!in.atEnd()) {
            QString line = in.readLine().trimmed();
            if (line.startsWith("[mot-clé:") && line.endsWith("]")) {
                if (!currentKey.isEmpty() && !currentReponses.isEmpty()) {
                    m_connaissancesMaison[currentKey] = currentReponses;
                }
                currentKey = line.mid(10, line.length() - 11);
                currentReponses.clear();
            } else if (!line.isEmpty()) {
                currentReponses.append(line);
            }
        }
        if (!currentKey.isEmpty() && !currentReponses.isEmpty()) {
            m_connaissancesMaison[currentKey] = currentReponses;
        }
        fileC.close();
    }

    //  Lecture de la mémoire utilisateur
    QFile fileM("data/memoire.txt");
    if (!fileM.exists()) {
        QDir dir("data");
        if (!dir.exists()) dir.mkpath("."); // créer dossier si nécessaire
        fileM.open(QIODevice::WriteOnly | QIODevice::Text);
        fileM.close();
    }

    if (fileM.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&fileM);
        QString currentKey;
        QString currentReponse;

        while (!in.atEnd()) {
            QString line = in.readLine().trimmed();
            if (line.startsWith("[mot-clé:") && line.endsWith("]")) {
                if (!currentKey.isEmpty() && !currentReponse.isEmpty()) {
                    m_memoireMaison[currentKey] = currentReponse;
                }
                currentKey = line.mid(10, line.length() - 11);
                currentReponse.clear();
            } else if (!line.isEmpty()) {
                if (!currentReponse.isEmpty()) currentReponse += " ";
                currentReponse += line;
            }
        }
        if (!currentKey.isEmpty() && !currentReponse.isEmpty()) {
            m_memoireMaison[currentKey] = currentReponse;
        }
        fileM.close();
    }
}



//  Apprentissage interne
void CtOS::apprendreNouvelleReponseMaison(const QString& question, const QString& reponse)
{
    // 1️⃣ Extraire le mot-clé depuis la question
    QString motCle = question;
    motCle.replace(QRegularExpression(R"((apprends|souviens que|souviens toi|mémorise que)\s+que\s+)",
                                      QRegularExpression::CaseInsensitiveOption), "");
    motCle = motCle.trimmed();
    if (motCle.endsWith('?')) motCle.chop(1);
    if (motCle.isEmpty()) motCle = "inconnu";

    // 2️⃣ Sauvegarder dans la mémoire interne
    m_memoireMaison[motCle] = reponse;

    // 3️⃣ Sauvegarder immédiatement dans le fichier memoire.txt
    QDir dir("data");
    if (!dir.exists()) dir.mkpath("."); // créer le dossier si nécessaire

    QFile file("data/memoire.txt");
    if (file.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)) {
        QTextStream out(&file);
        out << "[mot-clé:" << motCle << "]\n" << reponse << "\n\n";
        file.close();
    } else {
        qDebug() << "Impossible d’ouvrir memoire.txt :" << file.errorString();
    }

    qDebug() << " Nouvelle réponse enregistrée :" << motCle << "->" << reponse;
}


QString CtOS::repondreDepuisBaseMaison(const QString& question)
{
    QString lower = question.toLower();

        // Gestion apprentissage (tu gardes ça – pas de base de données)
        if (lower.startsWith("apprends que") || lower.startsWith("souviens que") || lower.startsWith("souviens toi que")||lower.startsWith("mémorise que")) {
            QString clean = question;
            clean.replace(QRegularExpression(R"((Apprends|Souviens que|Souviens toi|mémorise que )\s+que\s*)", QRegularExpression::CaseInsensitiveOption), "");
            clean = clean.trimmed();
            if (clean.contains('=')) {
                QStringList parts = clean.split('=', Qt::SkipEmptyParts);
                if (parts.size() >= 2) {
                    QString q = parts[0].trimmed();
                    QString r = parts[1].trimmed();
                    apprendreNouvelleReponseMaison(q, r);
                    return "✅ J’ai bien enregistré : \"" + q + "\" = \"" + r + "\"";
                }
            }
            apprendreNouvelleReponseMaison(clean, "Information apprise par l'utilisateur.");
            return "✅ J’ai enregistré cette information !";
        }

        // 🔹 Par ID
        QRegularExpression idRegex(R"(\b(?:maison|id)\s*(\d+))", QRegularExpression::CaseInsensitiveOption);
        QRegularExpressionMatch idMatch = idRegex.match(question);
        if (idMatch.hasMatch()) {
            int id = idMatch.captured(1).toInt();
            auto record = Maison::rechercherMaisonParId(id);
            if (!record.isEmpty()) {
                QString annee = record.value("ANNEE_CONSTR").toString().trimmed();
                if (annee.isEmpty()) annee = "non précisée";
                return QString("Maison #%1 :\n"
                               "- Adresse : %2\n"
                               "- Type : %3\n"
                               "- État : %4\n"
                               "- Pièces : %5\n"
                               "- Occupation : %6\n"
                               "- Surface : %7 m²\n"
                               "- Année : %8")
                    .arg(id)
                    .arg(record.value("ADRESSE").toString())
                    .arg(record.value("TYPE_M").toString())
                    .arg(record.value("ETAT_M").toString())
                    .arg(record.value("NB_PIECES").toString())
                    .arg(record.value("OCCUPATION").toString())
                    .arg(record.value("SURFACE").toString())
                    .arg(annee);
            }
            return QString("Aucune maison trouvée avec l'ID %1.").arg(id);
        }

        // 🔹 Par type
        QStringList types = Maison::chargerTypesMaisons();
        for (const QString& t : types) {
            if (lower.contains(t.toLower())) {
                auto maisons = Maison::rechercherMaisonsParType(t);
                if (!maisons.isEmpty()) {
                    QString rep = "Maisons de type \"" + t + "\" :\n";
                    for (const auto& m : maisons) {
                        rep += QString("• ID %1 : %2\n").arg(m.first).arg(m.second);
                    }
                    return rep.trimmed();
                }
                return "Aucune maison de ce type.";
            }
        }

        // 🔹 Par ville
        if (lower.contains("à ") || lower.contains("a ")) {
            int pos = lower.indexOf("à ");
            if (pos == -1) pos = lower.indexOf("a ");
            QString ville = question.mid(pos + 2).trimmed();
            if (!ville.isEmpty()) {
                auto maisons = Maison::rechercherMaisonsParVille(ville);
                if (!maisons.isEmpty()) {
                    QString rep = "Maisons à \"" + ville + "\" :\n";
                    for (const auto& m : maisons) {
                        rep += QString("• ID %1 : %2\n").arg(m.first).arg(m.second);
                    }
                    return rep.trimmed();
                }
                return QString("Aucune maison trouvée à \"%1\".").arg(ville);
            }
        }

        // 🔹 Par état
        if (lower.contains("état") || lower.contains("etat")) {
            int pos = question.indexOf("état", 0, Qt::CaseInsensitive);
            if (pos == -1) pos = question.indexOf("etat", 0, Qt::CaseInsensitive);
            if (pos != -1) {
                QString etat = question.mid(pos + 5).trimmed(); // "état" = 5 lettres
                while (!etat.isEmpty() && !etat.at(0).isLetter()) etat = etat.mid(1);
                while (!etat.isEmpty() && !etat.at(etat.size()-1).isLetterOrNumber()) etat.chop(1);
                etat = etat.trimmed();
                if (!etat.isEmpty()) {
                    auto maisons = Maison::rechercherMaisonsParEtat(etat);
                    if (!maisons.isEmpty()) {
                        QString rep = "Maisons en état contenant \"" + etat + "\" :\n";
                        for (const auto& m : maisons) {
                            rep += QString("• ID %1 : %2\n").arg(m.first).arg(m.second);
                        }
                        return rep.trimmed();
                    }
                    return "Aucune maison trouvée avec un état contenant \"" + etat + "\".";
                }
            }
        }

        // 🔹 Par occupation
        if (lower.contains("occup") && !lower.contains("non") && !lower.contains("libre") && !lower.contains("vide")) {
            auto maisons = Maison::rechercherMaisonsOccupees(true);
            if (!maisons.isEmpty()) {
                QString rep = "Maisons occupées :\n";
                for (const auto& m : maisons) {
                    rep += QString("• ID %1 : %2\n").arg(m.first).arg(m.second);
                }
                return rep.trimmed();
            }
            return "Aucune maison occupée.";
        }

        if (lower.contains("non") || lower.contains("libre") || lower.contains("vide")) {
            auto maisons = Maison::rechercherMaisonsOccupees(false);
            if (!maisons.isEmpty()) {
                QString rep = "Maisons non occupées :\n";
                for (const auto& m : maisons) {
                    rep += QString("• ID %1 : %2\n").arg(m.first).arg(m.second);
                }
                return rep.trimmed();
            }
            return "Aucune maison non occupée.";
        }

        // 🔹 Par année de construction
        QRegularExpression anneeRegex(R"(\b(?:construite?|année|année de construction)\s*(?:en\s*)?(\d{4})\b)", QRegularExpression::CaseInsensitiveOption);
        QRegularExpressionMatch anneeMatch = anneeRegex.match(question);
        if (anneeMatch.hasMatch()) {
            int annee = anneeMatch.captured(1).toInt();
            auto maisons = Maison::rechercherMaisonsParAnnee(annee);
            if (!maisons.isEmpty()) {
                QString rep = "Maisons construites en " + QString::number(annee) + " :\n";
                for (const auto& m : maisons) {
                    rep += QString("• ID %1 : %2\n").arg(m.first).arg(m.second);
                }
                return rep.trimmed();
            }
            return "Aucune maison construite en " + QString::number(annee) + ".";
        }

        // 🔹 Par surface
        QRegularExpression surfRegex(R"(\bsurface\s*([<>=]=?|inférieure à|supérieure à|égale à)\s*(\d+)\b)", QRegularExpression::CaseInsensitiveOption);
        QRegularExpressionMatch surfMatch = surfRegex.match(question);
        if (surfMatch.hasMatch()) {
            QString opText = surfMatch.captured(1);
            int val = surfMatch.captured(2).toInt();
            QString sqlOp = "=";
            if (opText == "<" || opText == "inférieure à") sqlOp = "<";
            else if (opText == ">" || opText == "supérieure à") sqlOp = ">";

            auto maisons = Maison::rechercherMaisonsParSurface(sqlOp, val);
            if (!maisons.isEmpty()) {
                QString rep = QString("Maisons avec surface %1 %2 m² :\n").arg(opText).arg(val);
                for (const auto& m : maisons) {
                    rep += QString("• ID %1 : %2 (surface : %3 m²)\n")
                               .arg(m.id)
                               .arg(m.adresse)
                               .arg(m.surface);
                }
                return rep.trimmed();
            }
            return QString("Aucune maison avec surface %1 %2 m².").arg(opText).arg(val);
        }

        // 🔹 Génériques
        if (lower.contains("combien") && lower.contains("maison")) {
            int total = Maison::compterTotalMaisons();
            return QString("Il y a %1 maison(s) dans la base.").arg(total);
        }

        if (lower.contains("non occup") || lower.contains("vide") || lower.contains("libre")) {
            int nb = Maison::compterMaisonsNonOccupees();
            return QString("Il y a %1 maison(s) non occupée(s).").arg(nb);
        }

        QRegularExpression piecesRegex(R"(\b(\d+)\s*pièce)");
        QRegularExpressionMatch piecesMatch = piecesRegex.match(lower);
        if (piecesMatch.hasMatch()) {
            int n = piecesMatch.captured(1).toInt();
            auto maisons = Maison::rechercherMaisonsParPieces(n);
            if (!maisons.isEmpty()) {
                QString rep = QString("Maisons avec %1 pièce(s) :\n").arg(n);
                for (const auto& m : maisons) {
                    rep += QString("• ID %1 : %2\n").arg(m.first).arg(m.second);
                }
                return rep.trimmed();
            }
            return QString("Aucune maison avec %1 pièce(s).").arg(n);
        }

        // 🔹 Liste
        if ((lower.contains("liste") || lower.contains("lister")) && lower.contains("maison")) {
            // On va charger tous les types groupés
            QStringList types = Maison::chargerTypesMaisons();
            if (types.isEmpty()) return "Aucune maison enregistrée.";

            QString rep = "Liste de toutes les maisons :\n";
            bool found = false;
            for (const QString& t : types) {
                auto maisons = Maison::rechercherMaisonsParType(t);
                for (const auto& m : maisons) {
                    rep += QString("• [%1] %2 | %3\n")
                               .arg(m.first)
                               .arg(m.second)
                               .arg(t);
                    found = true;
                }
            }
            return found ? rep.trimmed() : "Aucune maison enregistrée.";
        }

        return QString(); // pas de réponse trouvée
}


QString CtOS::repondreQuestionMaison(const QString& question)
{
    QString reponseDB = repondreDepuisBaseMaison(question);
    if (!reponseDB.isEmpty()) {
        return reponseDB;
    }

    QString reponseFichiers = repondreDepuisFichiersMaison(question);
    if (!reponseFichiers.isEmpty()) {
        return reponseFichiers;
    }

    return "Je ne sais pas. Essayez : \"Combien de maisons ?\", \"Adresse de la maison ID 3 ?\", ou \"Aide\".";
}

QString CtOS::repondreDepuisFichiersMaison(const QString& question)
{
    QString lower = question.toLower();

    // D'abord la mémoire utilisateur
    for (auto it = m_memoireMaison.begin(); it != m_memoireMaison.end(); ++it) {
        if (lower.contains(it.key().toLower())) {
            return it.value();
        }
    }

    // Ensuite les connaissances fixes
    for (auto it = m_connaissancesMaison.begin(); it != m_connaissancesMaison.end(); ++it) {
        if (lower.contains(it.key().toLower())) {
            const QStringList& reponses = it.value();
            if (!reponses.isEmpty()) {
                int index = QRandomGenerator::global()->bounded(reponses.size());
                return reponses[index];
            }
        }
    }
    return QString();
}
////////////////////////////////////////////////////////////FIN MAISON/////////////////////////////////////////////////////////

//partie ecole
void CtOS::refreshEcoleTable()
{
    if (!m_proxy_ecole) {
        m_proxy_ecole = new QSortFilterProxyModel(this);
        m_proxy_ecole->setSourceModel(m_ecole.afficher());
        m_proxy_ecole->setFilterCaseSensitivity(Qt::CaseInsensitive);
        m_proxy_ecole->setFilterKeyColumn(-1); // filtre sur toutes les colonnes
    }

    ui->tableView->setModel(m_proxy_ecole);
    ui->tableView->resizeColumnsToContents();
}


EcoleRow CtOS::readEcoleForm() const {
    EcoleRow e;
    e.id       = ui->id->text().toInt();
    e.nom      = ui->nom_2->text();
    e.type     = ui->type_2->currentText();
    e.adresse  = ui->adresse->text();
    e.effectif = ui->effectif->text().toInt();
    e.statut   = ui->ouverte->isChecked() ? "Ouverte" : "Fermee";
    return e;
}

void CtOS::fillEcoleFormFromRow(int sourceRow) {
    if (sourceRow < 0) return;
    QSqlTableModel *m = m_ecole.afficher();
    ui->id->setText(m->index(sourceRow, 0).data().toString());
    ui->nom->setText(m->index(sourceRow, 1).data().toString());
    const QString t = m->index(sourceRow, 2).data().toString();
    int idx = ui->type_2->findText(t);
    if (idx >= 0) ui->type_2->setCurrentIndex(idx);
    ui->adresse->setText(m->index(sourceRow, 3).data().toString());
    ui->effectif->setText(m->index(sourceRow, 4).data().toString());
    const QString s = m->index(sourceRow, 5).data().toString();
    if (s.compare("Ouverte", Qt::CaseInsensitive) == 0)
        ui->ouverte->setChecked(true);
    else
        ui->fermee->setChecked(true);
}

void CtOS::clearEcoleForm() {
    ui->id->clear();
    ui->nom->clear();
    ui->adresse->clear();
    ui->effectif->clear();
    ui->type_2->setCurrentIndex(0);
    ui->ouverte->setChecked(true);
}

void CtOS::on_BtnAjouter_clicked() {
    const EcoleRow e = readEcoleForm();
    if (e.id <= 0 || e.nom.trimmed().isEmpty()) {
        QMessageBox::warning(this, "Saisie incomplète", "ID (>0) et Nom sont obligatoires.");
        return;
    }
    if (m_ecole.ajouter(e)) {
        QMessageBox::information(this, "Ajout", "École ajoutée.");
        ui->tableView->setModel(m_ecole.afficher());
        ui->tableView->resizeColumnsToContents();
        clearEcoleForm();
    } else {
        QMessageBox::critical(this, "Ajout", "Échec de l’ajout.");
    }
}

void CtOS::on_BtnAnnuler_clicked() {
    if (auto *m = m_ecole.afficher()) m->revertAll();
    clearEcoleForm();
}

void CtOS::on_BtnModifier_clicked() {
    if (m_ecole.modifier()) {
        QMessageBox::information(this, "Modification", "Modifications enregistrées.");
        ui->tableView->resizeColumnsToContents();
    } else {
        QMessageBox::critical(this, "Modification", "Échec de l’enregistrement.");
    }
}

void CtOS::on_BtnSupprimer_clicked() {
    const QModelIndex proxyIndex = ui->tableView->currentIndex();
    if (!proxyIndex.isValid()) {
        QMessageBox::warning(this, "Suppression", "Sélectionnez une ligne.");
        return;
    }
    const int sourceRow = m_proxy_ecole->mapToSource(proxyIndex).row();
    if (m_ecole.supprimer(sourceRow)) {
        QMessageBox::information(this, "Suppression", "Ligne supprimée.");
        ui->tableView->clearSelection();
        clearEcoleForm();
    } else {
        QMessageBox::critical(this, "Suppression", "Échec de la suppression.");
    }
}

void CtOS::on_tableView_clicked(const QModelIndex &index) {
    if (!index.isValid()) return;
    const int sourceRow = m_proxy_ecole->mapToSource(index).row();
    fillEcoleFormFromRow(sourceRow);
}
///////fin ecole///

CtOS::CtOS(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::CtOS)
{
    ui->setupUi(this);
    ////////////////////////////////////////////////////////////debut maison/////////////////////////////////////////////////////////////////////////////////////
    connect(ui->lineEdit_Mid_5, &QLineEdit::returnPressed, this, &CtOS::chargerMaisonParId);
    connect(ui->lineEdit_Mrechercher_3, &QLineEdit::textChanged,
            this, &CtOS::on_lineEdit_Mrechercher_3_textChanged);
    ///////////////////////////////////////////////////maison fin ///////////////////////////////////////////////////////////////////////////////////////////////////
    ////////////////////////////////////////////////maison debut ///////////////////////////////////////////////////////////////////////////////
    ui->tableWidget_4->setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::EditKeyPressed);
    ui->tableWidget_4->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableWidget_4->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->btn_modifier_M_3->setEnabled(false);
    refreshMaisonTable();
    // Charger assistant maison
    chargerConnaissancesMaison();
    connect(ui->btn_Menvoyer_3, &QPushButton::clicked, this, [this]() {
        QString question = ui->lineEdit_Mchat->text().trimmed();
        if (question.isEmpty()) return;
        QString reponse = repondreQuestionMaison(question);
        ui->textEdit_Mchat_3->append("<b>Vous :</b> " + question);
        ui->textEdit_Mchat_3->append("<b>Assistant :</b> " + reponse.replace("\n", "<br>"));
        ui->lineEdit_Mchat->clear();
    });
    ////////////////////////////////////////////////////fin maison///////////////////////////////////////////////////////////////////////
    refreshEcoleTable();

    connect(ui->tabvehicule, &QTableWidget::cellClicked,
            this, &CtOS::chargerFormulaireDepuisTable);

    connect(ui->tabvehicule, &QTableWidget::itemSelectionChanged, this, [this]() {
        int row = ui->tabvehicule->currentRow();
        if (row >= 0) {
            chargerFormulaireDepuisTable(row, 0);
        }
    });
}

CtOS::~CtOS()
{
    delete ui;
}


void CtOS::on_BtnEmployes_clicked()
{
    ui->stackedWidget->setCurrentWidget(ui->Gestions);
    ui->GESTIONS->setCurrentWidget(ui->Employe);
}

void CtOS::on_BtnResidents_clicked()
{
    ui->stackedWidget->setCurrentWidget(ui->Gestions);
    ui->GESTIONS->setCurrentWidget(ui->Residents);
}


void CtOS::on_BtnMaisons_clicked()
{
    ui->stackedWidget->setCurrentWidget(ui->Gestions);
    ui->GESTIONS->setCurrentWidget(ui->Maisons);
}


void CtOS::on_BtnVehicules_clicked()
{
    ui->stackedWidget->setCurrentWidget(ui->Gestions);
    ui->GESTIONS->setCurrentWidget(ui->Vehicules);
}


void CtOS::on_BtnEcoles_clicked()
{
    ui->stackedWidget->setCurrentWidget(ui->Gestions);
    ui->GESTIONS->setCurrentWidget(ui->Ecoles);
}


void CtOS::on_BtnEmployes_2_clicked()
{
    ui->stackedWidget->setCurrentWidget(ui->Gestions);
    ui->GESTIONS->setCurrentWidget(ui->Employe);
}


void CtOS::on_BtnMaisons_2_clicked()
{
    ui->stackedWidget->setCurrentWidget(ui->Gestions);
    ui->GESTIONS->setCurrentWidget(ui->Maisons);
}


void CtOS::on_BtnResidents_2_clicked()
{
    ui->stackedWidget->setCurrentWidget(ui->Gestions);
    ui->GESTIONS->setCurrentWidget(ui->Residents);
}


void CtOS::on_BtnVehicules_2_clicked()
{
    ui->stackedWidget->setCurrentWidget(ui->Gestions);
    ui->GESTIONS->setCurrentWidget(ui->Vehicules);
}


void CtOS::on_BtnEcoles_2_clicked()
{
    ui->stackedWidget->setCurrentWidget(ui->Gestions);
    ui->GESTIONS->setCurrentWidget(ui->Ecoles);
}

//VEHICULE

void CtOS::on_ajoutev_clicked()
{


    QString immat = ui->lineEdit_id->text().trimmed(); // PAS lineEdit_immatriculation
    if (immat.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez saisir la matricule !");
        return;
    }

    QString km = ui->lineEdit_kilometrage->text().trimmed();
    if (km.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez saisir la matricule !");
        return;
    }


    QString type;
    if (ui->bv->isChecked()) type = "Voiture";
    else if (ui->bb->isChecked()) type = "Bus";
    else if (ui->bc->isChecked()) type = "Camion";
    else {
        QMessageBox::warning(this, "Avertissement", "Sélectionnez un type de véhicule.");
        return;
    }

    QString etat = ui->comboBoxv->currentText();
    if (etat.isEmpty() || etat == "choisir") {
        QMessageBox::warning(this, "Erreur", "Veuillez sélectionner un état valide !");
        return;
    }

    // Forcer ID_RESIDENT = 1 (premier résident)
    int id_res = 1;

    // Vérifier que l’ID_RESIDENT 1 existe
    {
        QSqlQuery check;
        check.prepare("SELECT COUNT(*) FROM GS_RESIDENT WHERE ID_RESIDENT = :id");
        check.bindValue(":id", id_res);
        if (!check.exec() || !check.next() || check.value(0).toInt() == 0) {
            QMessageBox::warning(this, "Erreur", "L'ID_RESIDENT 1 n’existe pas dans GS_RESIDENT.");
            return;
        }
    }

    // Vérifier unicité de l’immatriculation pour éviter ORA-00001
    {
        QSqlQuery uniq;
        uniq.prepare("SELECT COUNT(*) FROM GS_VEHICULE WHERE IMMATRICULATION = :immat");
        uniq.bindValue(":immat", immat);
        if (!uniq.exec() || !uniq.next()) {
            QMessageBox::critical(this, "Erreur", "Échec de la vérification d’unicité: " + uniq.lastError().text());
            return;
        }
        if (uniq.value(0).toInt() > 0) {
            QMessageBox::warning(this, "Avertissement", "Immatriculation déjà utilisée. Choisissez une autre.");
            return;
        }
    }

    gvehicule v(0, immat, km, type, etat, id_res); // ID_VEHICULE via SEQ_VEHICULE.NEXTVAL
    if (v.ajouter()) {
        Vtmp.afficher(ui->tabvehicule);
        QMessageBox::information(this, "Succès", "Véhicule ajouté avec succès.");
    } else {
        QMessageBox::critical(this, "Erreur", "Échec de l'ajout du véhicule.");
    }
}




void CtOS::on_annulev_clicked()
{
    ui->lineEdit_id->clear();
    ui->lineEdit_kilometrage->clear();
    ui->bv->setChecked(false);
    ui->bb->setChecked(false);
    ui->bc->setChecked(false);
    ui->comboBoxv->setCurrentIndex(0);
    selectedId = -1;
}


void CtOS::on_stat_clicked()
{

    int rowCount = ui->tabvehicule->rowCount();
    int nbVoiture = 0, nbBus = 0, nbCamion = 0;

    for (int row = 0; row < rowCount; ++row) {
        QString type = ui->tabvehicule->item(row, 3)->text();
        if (type == "Voiture") nbVoiture++;
        else if (type == "Bus") nbBus++;
        else if (type == "Camion") nbCamion++;
    }

    int total = nbVoiture + nbBus + nbCamion;

    // --- Création des données ---
    QPieSeries *series = new QPieSeries();
    series->append("Voiture", nbVoiture);
    series->append("Bus", nbBus);
    series->append("Camion", nbCamion);

    // rendre chaque part visible avec pourcentage et couleur
    int i = 0;
    for (auto slice : series->slices()) {
        slice->setLabelVisible(true);
        double percent = (total > 0) ? (slice->value() / total) * 100.0 : 0;
        slice->setLabel(QString("%1 : %2 (%3%)")
                            .arg(slice->label())
                            .arg(slice->value())
                            .arg(QString::number(percent, 'f', 1)));

        // Couleurs personnalisées
        if (i == 0) slice->setBrush(QColor("#FFD700")); // doré
        else if (i == 1) slice->setBrush(QColor("#800080")); // vert sauge
        else if (i == 2) slice->setBrush(QColor("#1E90FF")); // bleu ciel
        i++;
    }

    // --- Création du graphique ---
    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Statistiques des véhicules");
    chart->legend()->setAlignment(Qt::AlignRight);

    // --- Fenêtre de visualisation ---
    QChartView *chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);

    chartView->resize(600, 400);
    chartView->show();
}



void CtOS::on_exporter2_clicked()
{

    int rowCount = ui->tabvehicule->rowCount();
    int colCount = ui->tabvehicule->columnCount();

    // Construire du HTML avec style CSS
    QString html;
    html += "<html><head><style>";
    html += "table { border-collapse: collapse; width: 100%; }";
    html += "th { background-color: #1E90FF; color: white; padding: 8px; }";
    html += "td { border: 1px solid #ddd; padding: 8px; }";
    html += "tr:nth-child(even) { background-color: #f2f2f2; }";
    html += "h2 { text-align: center; color: #333; }";
    html += "</style></head><body>";

    html += "<h2>Liste des véhicules</h2>";
    html += "<table>";

    // En-têtes
    html += "<tr>";
    for (int col = 0; col < colCount; ++col) {
        html += "<th>" + ui->tabvehicule->horizontalHeaderItem(col)->text() + "</th>";
    }
    html += "</tr>";

    // Données
    for (int row = 0; row < rowCount; ++row) {
        html += "<tr>";
        for (int col = 0; col < colCount; ++col) {
            QTableWidgetItem *item = ui->tabvehicule->item(row, col);
            html += "<td>" + (item ? item->text() : "") + "</td>";
        }
        html += "</tr>";
    }
    html += "</table></body></html>";

    // Choisir le fichier PDF
    QString fileName = QFileDialog::getSaveFileName(this, "Exporter en PDF", "", "PDF Files (*.pdf)");
    if (fileName.isEmpty()) return;

    // Créer le PDF
    QPrinter printer(QPrinter::HighResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(fileName);

    QTextDocument doc;
    doc.setHtml(html);
    doc.print(&printer);

    QMessageBox::information(this, "Exportation", "La liste des véhicules a été exportée en PDF avec style coloré.");
}



void CtOS::on_trier_2_clicked()
{
    QString critere = ui->comboBox_trie->currentText();
    Vtmp.trier(critere, ui->tabvehicule);
}





void CtOS::on_rechercher_2_clicked()
{

    QString champ = ui->comboBox_recherche->currentText();
    QString valeur = ui->lineEdit_recherche->text();
    Vtmp.rechercher(champ, valeur, ui->tabvehicule);
}


void CtOS::on_modifier_clicked()
{
    if (selectedId == -1) {
        QMessageBox::warning(this, "Avertissement", "Sélectionnez un véhicule à modifier.");
        return;
    }

    QString immat = ui->lineEdit_id->text().trimmed();
    QString km = ui->lineEdit_kilometrage->text().trimmed();

    QString type;
    if (ui->bv->isChecked()) type = "Voiture";
    else if (ui->bb->isChecked()) type = "Bus";
    else if (ui->bc->isChecked()) type = "Camion";
    else {
        QMessageBox::warning(this, "Avertissement", "Sélectionnez un type de véhicule.");
        return;
    }

    QString etat = ui->comboBoxv->currentText();
    if (etat.isEmpty() || etat == "choisir") {
        QMessageBox::warning(this, "Erreur", "Veuillez sélectionner un état valide !");
        return;
    }

    // Forcer ID_RESIDENT = 1
    int id_res = 1;

    // Vérifier que l’ID_RESIDENT 1 existe
    {
        QSqlQuery checkQuery;
        checkQuery.prepare("SELECT COUNT(*) FROM GS_RESIDENT WHERE ID_RESIDENT = :id");
        checkQuery.bindValue(":id", id_res);
        if (!checkQuery.exec() || !checkQuery.next() || checkQuery.value(0).toInt() == 0) {
            QMessageBox::warning(this, "Avertissement", "L'ID_RESIDENT 1 n’existe pas.");
            return;
        }
    }

    Vtmp.setImmatriculation(immat);
    Vtmp.setKm(km);
    Vtmp.setType(type);
    Vtmp.setEtat(etat);
    Vtmp.setIdResident(id_res);

    if (Vtmp.modifier(selectedId)) {
        Vtmp.afficher(ui->tabvehicule);
        QMessageBox::information(this, "Succès", "Véhicule modifié avec succès.");
    } else {
        QSqlError error = QSqlDatabase::database().lastError();
        QMessageBox::critical(this, "Erreur", "Échec de la modification.\nDétails : " + error.text());
        qDebug() << "Erreur SQL modifier :" << error.text();
    }
}

void CtOS::chargerFormulaireDepuisTable(int row, int /*column*/)
{
    selectedId = ui->tabvehicule->item(row, 0)->text().toInt(); // ID_VEHICULE
    QString immat = ui->tabvehicule->item(row, 1)->text();      // Matricule (IMMATRICULATION)
    QString km    = ui->tabvehicule->item(row, 2)->text();
    QString type  = ui->tabvehicule->item(row, 3)->text();
    QString etat  = ui->tabvehicule->item(row, 4)->text();

    ui->lineEdit_id->setText(immat);            // afficher matricule
    ui->lineEdit_kilometrage->setText(km);

    ui->bv->setChecked(type == "Voiture");
    ui->bb->setChecked(type == "Bus");
    ui->bc->setChecked(type == "Camion");

    int index = ui->comboBoxv->findText(etat, Qt::MatchFixedString);
    ui->comboBoxv->setCurrentIndex(index != -1 ? index : 0);
}

void CtOS::on_supprimer_clicked()
{

        int row = ui->tabvehicule->currentRow();
        if (row == -1) {
            QMessageBox::warning(this, "Avertissement", "Sélectionnez un véhicule à supprimer.");
            return;
        }
        QString immat = ui->tabvehicule->item(row, 1)->text().trimmed(); // colonne 1 = Matricule
        qDebug() << "Matricule à supprimer :" << immat;
        if (Vtmp.supprimer(immat)) {
            ui->tabvehicule->removeRow(row); // Supprimer aussi dans l’UI
            QMessageBox::information(this, "Succès", "Véhicule supprimé avec succès.");
        } else {
            QMessageBox::critical(this, "Erreur", "Échec de la suppression.");
        }
    }


void CtOS::on_suivi_clicked()
{
    QSqlQuery query;
    query.prepare(
        "SELECT v.IMMATRICULATION, v.ETAT, r.NOM "
        "FROM GS_VEHICULE v "
        "LEFT JOIN GS_RESIDENT r ON v.ID_RESIDENT = r.ID_RESIDENT"
        );

    query.exec();

    QString message = "Résultats du suivi assurance et contrôle technique :\n\n";

    while (query.next()) {
        QString immat = query.value(0).toString();
        QString etat = query.value(1).toString().toLower();
        QString nom = query.value(2).toString();

        QString proprietaire = nom;

        if (etat == "en service") {
            message += "- " + immat + " (Propriétaire : " + proprietaire +
                       ") → Assurance et contrôle valides ✅\n";
        }
        else if (etat == "à réparer" || etat == "en maintenance") {
            message += "- " + immat + " (Propriétaire : " + proprietaire +
                       ") → ⚠️ Contrôle technique à vérifier\n";
            // Ajouter ce véhicule dans la liste de diagnostic
            diagnosticList.append(immat);            }
        else if (etat == "réservé") {
            message += "- " + immat + " (Propriétaire : " + proprietaire +
                       ") → Assurance en attente ⏳\n";
        }
        else {
            message += "- " + immat + " (Propriétaire : " + proprietaire +
                       ") → État inconnu\n";
        }
    }

    QMessageBox::information(this, "Suivi assurance", message);
}


void CtOS::on_verifier_clicked()
{
    if (!diagnosticList.isEmpty()) {
        QString resultat = "🔧 Diagnostic automatique pour les véhicules signalés :\n\n";
        for (const QString &immat : diagnosticList) {
            resultat += "❌ Véhicule " + immat + " → Contrôle technique à vérifier\n";
        }
        diagnosticList.clear(); // vider après affichage
        QMessageBox::warning(this, "Diagnostic", resultat);
    } else {
        QString freins = ui->cbFreins->currentText();
        QString pneus = ui->cbPneus->currentText();
        QString feux = ui->cbFeux->currentText();
        QString pollution = ui->cbPollution->currentText();

        QString resultat = "🔧 Résultat du diagnostic :\n\n";

        int nbDefauts = 0;

        // --- Analyse freins ---
        if (freins == "bon")
            resultat += "✔ Freins : OK\n";
        else if (freins == "a reparer")
            resultat += "⚠ Freins : À réparer\n", nbDefauts++;
        else
            resultat += "❌ Freins : Défaillance critique\n", nbDefauts += 2;

        // --- Analyse pneus ---
        if (pneus == "bon")
            resultat += "✔ Pneus : OK\n";
        else if (pneus == "a reparer")
            resultat += "⚠ Pneus : À réparer\n", nbDefauts++;
        else
            resultat += "❌ Pneus : Critiques\n", nbDefauts += 2;

        // --- Analyse feux ---
        if (feux == "bon")
            resultat += "✔ Feux : OK\n";
        else if (feux == "a reparer")
            resultat += "⚠ Feux : À réparer\n", nbDefauts++;
        else
            resultat += "❌ Feux : Ne fonctionnent pas\n", nbDefauts += 2;

        // --- Pollution ---
        if (pollution == "ok")
            resultat += "✔ Pollution : Conforme\n";
        else
            resultat += "⚠ Pollution : Mauvaise\n", nbDefauts++;


        // --------------------
        //      CONCLUSION
        // --------------------
        resultat += "\n📌 Conclusion : ";

        if (nbDefauts == 0)
            resultat += "✔ Le véhicule est **APTE** à circuler.";
        else if (nbDefauts <= 2)
            resultat += "⚠ Le véhicule nécessite une **réparation** (contre-visite).";
        else
            resultat += "❌ Le véhicule est **DANGEREUX** (interdit de circuler).";

        QMessageBox::information(this, "Diagnostic", resultat);
    }


}


void CtOS::on_actualiser_clicked()
{
    Vtmp.afficher(ui->tabvehicule);

}










