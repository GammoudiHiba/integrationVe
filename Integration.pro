QT += core gui charts sql widgets printsupport

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

SOURCES += \
    connection.cpp \
    employee.cpp \
    gestionecole.cpp \
    main.cpp \
    ctos.cpp \
    maison.cpp \
    gestionvehicule.cpp

HEADERS += \
    connection.h \
    ctos.h \
    employe.h \
    gestionecole.h \
    maison.h \
    gestionvehicule.h

FORMS += \
    ctos.ui

RESOURCES += \
    Media.qrc

# ──────────────────────────────────────────────────────────────
# COPIE DU DOSSIER data → fonctionne parfaitement sous Windows + MinGW
# ──────────────────────────────────────────────────────────────
win32 {
    data_files.files = $$PWD/data/
    data_files.path  = $$OUT_PWD/data
    data_files.CONFIG += directory no_check_exist

    COPIES += data_files
}

# Linux / macOS (facultatif mais propre)
unix:!macx:!android {
    data_files.files = $$PWD/data/
    data_files.path  = $$OUT_PWD/data
    COPIES += data_files
}

macx {
    data_files.files = $$PWD/data
    data_files.path = Contents/Resources/data
    QMAKE_BUNDLE_DATA += data_files
}

# Deployment
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

# Pour voir les fichiers dans l’arbre du projet
DISTFILES += \
    data/connaissances.txt \
    data/memoire.txt
