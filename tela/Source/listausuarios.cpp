#include "sessao_gui.h"
#include "listausuarios.h"
#include "ui_listausuarios.h"

#include "cadastrogestaousuario.h"
#include "azimute_interaction_helpers.h"

#include <QListWidgetItem>
#include <QMessageBox>
#include <QAbstractItemView>
#include <QVBoxLayout>
#include <QDate>

ListaUsuarios::ListaUsuarios(SessaoGui& contexto, QWidget *parent)
    : QMainWindow(parent)
    , api(contexto)
    , ui(new Ui::ListaUsuarios)
{
    ui->setupUi(this);
    AzimuteUi::applyResponsiveShell(ui->centralwidget, ui->tituloTela, ui->menuLateral,
                                    ui->painelConteudo, ui->perfilTela, ui->botaoSairSistema);
    AzimuteUi::normalizeSidebar(ui->menuLateral, tr("Usuários"));
    auto *usuarioLayout = new QVBoxLayout(ui->painelConteudo);
    usuarioLayout->setContentsMargins(10, 10, 10, 10);
    usuarioLayout->setSpacing(10);
    auto *usuarioHeader = new QHBoxLayout;
    usuarioHeader->addWidget(ui->tituloBloco);
    usuarioHeader->addStretch();
    usuarioHeader->addWidget(ui->botaoCadastrarUsuario);
    ui->botaoDistribuir->setVisible(false);
    usuarioLayout->addLayout(usuarioHeader);
    usuarioLayout->addWidget(ui->listaUsuariosCadastrados, 1);

    AzimuteUi::enableButton(ui->botaoCadastrarUsuario);
    AzimuteUi::connectExit(ui->botaoSairSistema);
    refreshUsers();

}

void ListaUsuarios::on_botaoCadastrarUsuario_clicked()
{
    CadastroGestaoUsuario dialog(api, this);
    if (dialog.exec() == QDialog::Accepted) refreshUsers();
}

void ListaUsuarios::refreshUsers()
{
    ui->listaUsuariosCadastrados->clear();
    auto& repo = api.fabrica.repositorio();
    for (int i = 0; i < repo.userCount(); ++i) {
        const auto& user = repo.userAt(i);
        ui->listaUsuariosCadastrados->addItem(tr("#%1 — %2 | %3 | seção %4").arg(user.id())
            .arg(QString::fromStdString(user.details().name()), QString::fromStdString(user.role())).arg(user.sectionId()));
    }
    ui->listaUsuariosCadastrados->setSelectionMode(QAbstractItemView::SingleSelection);
}

void ListaUsuarios::on_botaoDistribuir_clicked()
{
    AzimuteUi::showOutOfScope(this, tr("distribuir escoteiros"));
}

ListaUsuarios::~ListaUsuarios()
{
    delete ui;
}
