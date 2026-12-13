#include "aplicacao.h"
#include "listaeventosatividades.h"
#include "sessao_gui.h"
#include "IFabricaBanco.h"
#include <QApplication>
#include <QMessageBox>
#include <exception>

int executarAzimute(QApplication& app)
{
    auto& fabricaBanco = IFabricaBanco::createFabrica();
    int codigo = 1;
    try {
        IBanco& banco = fabricaBanco.createBanco();
        auto& fabrica = IFabrica::createFabrica();
        fabrica.repositorio().setBanco(banco);

        SessaoGui api(fabrica);
        ListaEventosAtividades tela(api);
        tela.showMaximized();
        codigo = app.exec();
    } catch (const std::exception& erro) {
        QMessageBox::critical(nullptr, QObject::tr("Erro ao abrir o Azimute"), QString::fromUtf8(erro.what()));
    }
    fabricaBanco.liberarBancos();
    return codigo;
}
