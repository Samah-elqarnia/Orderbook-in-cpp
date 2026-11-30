#include "MainWindow.h"

#include <QApplication>

int main(int argc, char* argv[])
{
    QApplication application(argc, argv);
    application.setApplicationName("C++ Order Book");

    MainWindow window;
    window.show();

    return application.exec();
}