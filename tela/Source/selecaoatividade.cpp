#include "sessao_gui.h"
#include "selecaoatividade.h"
#include "ui_selecaoatividade.h"

#include "registropresenca.h"
#include "azimute_interaction_helpers.h"

#include <QVBoxLayout>

SelecaoAtividade::SelecaoAtividade(SessaoGui& contexto, QWidget *parent)
    : QMainWindow(parent)
    , api(contexto)
    , ui(new Ui::SelecaoAtividade)
{
    ui->setupUi(this);
    AzimuteUi::applyResponsiveShell(ui->centralwidget, ui->tituloTela, ui->menuLateral,
                                    ui->painelConteudo, ui->perfilTela, ui->botaoSairSistema);
    AzimuteUi::normalizeSidebar(ui->menuLateral, tr("Registro de presença"));
    auto *selecaoLayout = new QVBoxLayout(ui->painelConteudo);
    selecaoLayout->setContentsMargins(10, 10, 10, 10);
    selecaoLayout->setSpacing(10);
    selecaoLayout->addWidget(ui->tituloBloco);
    selecaoLayout->addWidget(ui->listaAtividadesChamada, 1);

    ui->listaAtividadesChamada->setSelectionMode(QAbstractItemView::SingleSelection);
    AzimuteUi::connectExit(ui->botaoSairSistema);
    refreshActivities();
}

void SelecaoAtividade::on_listaAtividadesChamada_itemDoubleClicked()
{
    auto* item = ui->listaAtividadesChamada->currentItem();
    if (!item || !item->data(Qt::UserRole).isValid()) return;
    RegistroPresenca dialog(api, item->data(Qt::UserRole).toInt(), this);
    dialog.exec();
}

void SelecaoAtividade::refreshActivities()
{
    auto* lista = ui->listaAtividadesChamada;
    lista->clear();
    auto& atividades = api.fabrica.createColecaoAtividade();
    const bool ok = api.consultarAtividades(QDate(1, 1, 1), QDate(9999, 12, 31), {}, api.atual().sectionId(), atividades);
    for (int i = 0; i < atividades.size(); ++i) {
        const auto& a = atividades.at(i);
        const auto& d = a.details().date();
        auto* item = new QListWidgetItem(tr("#%1 — %2 | %3").arg(a.id())
            .arg(QString::fromStdString(a.details().title()), QDate(d.year(), d.month(), d.day()).toString("dd/MM/yyyy")), lista);
        item->setData(Qt::UserRole, a.id());
    }
    if (lista->count() == 0)
        (new QListWidgetItem(ok ? tr("Nenhuma atividade cadastrada nesta seção.") : tr("Consulta recusada."), lista))->setFlags(Qt::NoItemFlags);
}

SelecaoAtividade::~SelecaoAtividade()
{
    delete ui;
}
