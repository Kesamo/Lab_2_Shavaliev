#include "PlayWidget.hpp"

#include <QApplication>
#include <QByteArray>

int main(int argc, char* argv[]) {
    qputenv("QT_QPA_PLATFORMTHEME", QByteArray("generic"));
    QApplication app(argc, argv);
    QApplication::setStyle("Fusion");

    PlayWidget window;
    window.setWindowTitle("Крестики-нолики — лабораторная работа 2");
    window.resize(760, 650);
    window.show();
    return app.exec();
}
