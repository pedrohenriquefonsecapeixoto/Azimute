#include "sessao_gui.h"
#include "alertas.h"
#include "ui_alertas.h"

#include "justificativaspendentes.h"
#include "azimute_interaction_helpers.h"

#include <QListWidgetItem>
#include <QVBoxLayout>

Alertas::Alertas(SessaoGui& contexto, QWidget *parent)
    : QMainWindow(parent)
    , api(contexto)
    , ui(new Ui::Alertas)
{
    ui->setupUi(this);

    auto *contentHost = new QWidget(ui->centralwidget);
    auto *contentLayout = new QVBoxLayout(contentHost);
    contentLayout->setContentsMargins(10, 10, 10, 10);
    contentLayout->setSpacing(10);
    ui->painelConteudo->hide();
    ui->painelAuxiliar->hide();
    contentLayout->addWidget(ui->painelJustificativas, 1);
    AzimuteUi::applyResponsiveShell(ui->centralwidget, ui->tituloTela, ui->menuLateral,
                                    contentHost, ui->perfilTela, ui->botaoSairSistema);
    auto *justLayout = new QVBoxLayout(ui->painelJustificativas);
    justLayout->setContentsMargins(10, 10, 10, 10);
    justLayout->setSpacing(8);
    justLayout->addWidget(ui->botaoJustificativasPendentes, 0, Qt::AlignLeft);
    justLayout->addWidget(ui->listaAlertasJustificativas, 1);

    AzimuteUi::enableButton(ui->botaoJustificativasPendentes);
    AzimuteUi::connectExit(ui->botaoSairSistema);

    auto* lista = ui->listaAlertasJustificativas;
    lista->clear();
    QList<AlertaGui> alertas;
    const bool ok = api.consultarAlertas(alertas);
    for (const auto& alerta : alertas) {
        auto* item = new QListWidgetItem(alerta.resumo, lista);
        item->setData(Qt::UserRole, alerta.motivo);
    }
    if (alertas.isEmpty())
        (new QListWidgetItem(ok ? tr("Nenhuma justificativa pendente.") : tr("Consulta de alertas recusada."), lista))->setFlags(Qt::NoItemFlags);
}

void Alertas::on_botaoJustificativasPendentes_clicked()
{
    JustificativasPendentes dialog(api, this, true);
    dialog.exec();
}

void Alertas::on_listaAlertasJustificativas_itemDoubleClicked(QListWidgetItem *item)
{
    AzimuteUi::abrirDetalhesAlerta(this, item);
}

Alertas::~Alertas()
{
    delete ui;
}
