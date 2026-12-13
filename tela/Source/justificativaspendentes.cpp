#include "sessao_gui.h"
#include "justificativaspendentes.h"
#include "ui_justificativaspendentes.h"

#include "azimute_interaction_helpers.h"

#include <QListWidgetItem>
#include <QVBoxLayout>

JustificativasPendentes::JustificativasPendentes(SessaoGui& contexto, QWidget *parent, bool compact)
    : QDialog(parent)
    , api(contexto)
    , ui(new Ui::JustificativasPendentes)
{
    ui->setupUi(this);

    if (compact) {
        setFixedSize(515, 300);
        setWindowTitle(tr("Azimute"));
        ui->tituloTela->hide();
        ui->perfilTela->hide();
        ui->menuLateral->hide();
        ui->botaoSairSistema->hide();
        ui->painelConteudo->setGeometry(20, 20, 475, 254);
    } else {
        AzimuteUi::applyResponsiveShell(this, ui->tituloTela, ui->menuLateral,
                                        ui->painelConteudo, ui->perfilTela,
                                        ui->botaoSairSistema);
        AzimuteUi::normalizeSidebar(ui->menuLateral, tr("Justificativas recebidas"));
        AzimuteUi::connectExit(ui->botaoSairSistema);
    }

    auto *justLayout = new QVBoxLayout(ui->painelConteudo);
    justLayout->setContentsMargins(10, 10, 10, 10);
    justLayout->setSpacing(8);
    justLayout->addWidget(ui->tituloBloco);
    justLayout->addWidget(ui->listaJustificativasPendentes, 1);
    justLayout->addWidget(ui->botaoTratarJustificativa, 0, Qt::AlignLeft);

    AzimuteUi::enableButton(ui->botaoTratarJustificativa);
    auto* lista = ui->listaJustificativasPendentes;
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

void JustificativasPendentes::on_botaoTratarJustificativa_clicked()
{
    AzimuteUi::showOutOfScope(this, tr("tratar justificativa"));
}

void JustificativasPendentes::on_listaJustificativasPendentes_itemDoubleClicked(QListWidgetItem *item)
{
    AzimuteUi::abrirDetalhesAlerta(this, item);
}

JustificativasPendentes::~JustificativasPendentes()
{
    delete ui;
}
