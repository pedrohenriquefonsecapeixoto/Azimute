#include "sessao_gui.h"
#include "historicoparticipacao.h"
#include "ui_historicoparticipacao.h"

#include "azimute_interaction_helpers.h"

#include <QTableWidgetItem>
#include <QAbstractItemView>
#include <QComboBox>
#include <QLabel>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QVBoxLayout>

HistoricoParticipacao::HistoricoParticipacao(SessaoGui& contexto, QWidget *parent)
    : QMainWindow(parent)
    , api(contexto)
    , ui(new Ui::HistoricoParticipacao)
{
    ui->setupUi(this);
    AzimuteUi::applyResponsiveShell(ui->centralwidget, ui->tituloTela, ui->menuLateral,
                                    ui->painelConteudo, ui->perfilTela, ui->botaoSairSistema);
    auto *historicoLayout = new QVBoxLayout(ui->painelConteudo);
    historicoLayout->setContentsMargins(10, 10, 10, 10);
    historicoLayout->setSpacing(8);
    auto *historicoHeader = new QHBoxLayout;
    historicoHeader->addWidget(ui->tituloBloco);
    historicoHeader->addStretch();
    historicoHeader->addWidget(ui->rotuloFrequenciaHistorico);
    historicoLayout->addLayout(historicoHeader);

    auto *periodoLayout = new QHBoxLayout;
    periodoLayout->setSpacing(6);
    periodoLayout->addWidget(new QLabel(tr("Período"), ui->painelConteudo));
    filtroInicioHistorico = new QLineEdit(ui->painelConteudo);
    filtroInicioHistorico->setObjectName("filtroInicioHistorico");
    filtroInicioHistorico->setPlaceholderText(tr("De (DD/MM/AAAA)"));
    periodoLayout->addWidget(filtroInicioHistorico);
    filtroFimHistorico = new QLineEdit(ui->painelConteudo);
    filtroFimHistorico->setObjectName("filtroFimHistorico");
    filtroFimHistorico->setPlaceholderText(tr("Até (DD/MM/AAAA)"));
    periodoLayout->addWidget(filtroFimHistorico);
    historicoLayout->addLayout(periodoLayout);

    auto *escopoLayout = new QHBoxLayout;
    escopoLayout->setSpacing(6);
    escopoLayout->addWidget(new QLabel(tr("Integrante"), ui->painelConteudo));
    filtroIntegranteHistorico = new QComboBox(ui->painelConteudo);
    filtroIntegranteHistorico->setObjectName("filtroIntegranteHistorico");

    AzimuteUi::styleComboBox(filtroIntegranteHistorico);
    filtroIntegranteHistorico->setToolTip(
        tr("O serviço aplica o limite do integrante permitido pela sessão."));
    escopoLayout->addWidget(filtroIntegranteHistorico, 1);
    escopoLayout->addWidget(new QLabel(tr("Seção"), ui->painelConteudo));
    filtroSecaoHistorico = new QComboBox(ui->painelConteudo);
    filtroSecaoHistorico->setObjectName("filtroSecaoHistorico");
    AzimuteUi::styleComboBox(filtroSecaoHistorico);
    const auto& eu = api.atual();
    const auto& repo = api.fabrica.repositorio();
    if (eu.role() != "Jovem") filtroIntegranteHistorico->addItem(tr("Todos da seção"), 0);
    for (int i = 0; i < repo.userCount(); ++i) {
        const auto& u = repo.userAt(i);
        if (eu.role() == "Chefe Escotista" && u.sectionId() != eu.sectionId()) continue;
        if (eu.role() == "Jovem" && u.id() != eu.id()) continue;
        if (u.sectionId() > 0 && filtroSecaoHistorico->findData(u.sectionId()) < 0)
            filtroSecaoHistorico->addItem(tr("Seção %1").arg(u.sectionId()), u.sectionId());
        if (u.role() == "Jovem")
            filtroIntegranteHistorico->addItem(tr("%1 (#%2)").arg(QString::fromStdString(u.details().name())).arg(u.id()), u.id());
    }
    filtroIntegranteHistorico->setEnabled(eu.role() != "Jovem");
    escopoLayout->addWidget(filtroSecaoHistorico, 1);
    historicoLayout->addLayout(escopoLayout);
    historicoLayout->addWidget(ui->tabelaHistoricoParticipacao, 1);
    historicoLayout->addWidget(ui->legendaJustificativaHistorico);

    auto* tabela = ui->tabelaHistoricoParticipacao;
    tabela->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tabela->setColumnCount(5);
    tabela->setHorizontalHeaderLabels({tr("Data"), tr("Atividade"), tr("Integrante"), tr("Situação"), tr("Justificativa")});
    tabela->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    connect(filtroInicioHistorico, SIGNAL(editingFinished()), this, SLOT(refreshHistory()));
    connect(filtroFimHistorico, SIGNAL(editingFinished()), this, SLOT(refreshHistory()));
    connect(filtroIntegranteHistorico, SIGNAL(currentIndexChanged(int)), this, SLOT(refreshHistory()));
    connect(filtroSecaoHistorico, SIGNAL(currentIndexChanged(int)), this, SLOT(refreshHistory()));

    refreshHistory();
    AzimuteUi::connectExit(ui->botaoSairSistema);
}

void HistoricoParticipacao::refreshHistory()
{
    auto* tabela = ui->tabelaHistoricoParticipacao;
    tabela->setRowCount(0);
    ui->rotuloFrequenciaHistorico->setText(tr("Frequência: —"));
    const int membro = filtroIntegranteHistorico->currentData().toInt();
    const int secao = membro ? 0 : filtroSecaoHistorico->currentData().toInt();
    filtroSecaoHistorico->setEnabled(!membro && filtroSecaoHistorico->count() > 1);
    const QDate inicio = filtroInicioHistorico->text().isEmpty() ? QDate(1, 1, 1) : QDate::fromString(filtroInicioHistorico->text(), "dd/MM/yyyy");
    const QDate fim = filtroFimHistorico->text().isEmpty() ? QDate(9999, 12, 31) : QDate::fromString(filtroFimHistorico->text(), "dd/MM/yyyy");
    if (!inicio.isValid() || !fim.isValid() || inicio > fim) {
        ui->legendaJustificativaHistorico->setText(tr("Confira o período (DD/MM/AAAA)."));
        return;
    }
    auto& filtro = api.fabrica.createFiltroHistorico(api.data(inicio), api.data(fim), membro, secao);
    auto& registros = api.fabrica.createColecaoParticipacao();
    if (!api.presenca.query(filtro, registros, api.sessaoPresenca)) {
        ui->legendaJustificativaHistorico->setText(tr("Consulta recusada para esta sessão."));
        return;
    }
    auto& repo = api.fabrica.repositorio();
    tabela->setRowCount(registros.size());
    for (int i = 0; i < registros.size(); ++i) {
        const auto& r = registros.at(i);
        const auto* a = repo.findActivity(r.activityId());
        const auto* u = repo.findUser(r.memberId());
        QString dia;
        if (a) {
            const auto& d = a->details().date();
            dia = QDate(d.year(), d.month(), d.day()).toString("dd/MM/yyyy");
        }
        QString justificativa = tr("Sem justificativa");
        for (int j = 0; j < repo.justificationCount(); ++j) {
            const auto& just = repo.justificationAt(j);
            if (just.activityId() == r.activityId() && just.memberId() == r.memberId()) {
                justificativa = QString::fromStdString(just.status());
                break;
            }
        }
        const QStringList valores = {dia, a ? QString::fromStdString(a->details().title()) : QString::number(r.activityId()),
            u ? QString::fromStdString(u->details().name()) : QString::number(r.memberId()),
            QString::fromStdString(r.status()), justificativa};
        for (int c = 0; c < valores.size(); ++c)
            tabela->setItem(i, c, new QTableWidgetItem(valores.at(c)));
    }
    ui->legendaJustificativaHistorico->setText(registros.size() ? QString() : tr("Nenhum registro corresponde aos filtros."));
    double percentual = 0;
    if (registros.size() && api.presenca.attendancePercentage(filtro, percentual, api.sessaoPresenca))
        ui->rotuloFrequenciaHistorico->setText(tr("Frequência: %1%").arg(QLocale().toString(percentual, 'f', 1)));
}

HistoricoParticipacao::~HistoricoParticipacao()
{
    delete ui;
}
