#include "aplicacao.h"
#include <QApplication>

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    return executarAzimute(app);
}
