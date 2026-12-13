#include "sessao_gui.h"
#include "listaeventosatividades.h"
#include "ui_listaeventosatividades.h"

#include "alertas.h"
#include "formularioatividadeevento.h"
#include "historicoparticipacao.h"
#include "justificativaspendentes.h"
#include "justificarfalta.h"
#include "listausuarios.h"
#include "selecaoatividade.h"
#include "azimute_interaction_helpers.h"

#include <QListWidgetItem>
#include <QToolBar>
#include <QStackedWidget>
#include <QInputDialog>
#include <QAction>
#include <QComboBox>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>

ListaEventosAtividades::ListaEventosAtividades(SessaoGui& contexto, QWidget *parent)
    : QMainWindow(parent)
    , api(contexto)
    , ui(new Ui::ListaEventosAtividades)
{
    ui->setupUi(this);
    AzimuteUi::applyResponsiveShell(ui->centralwidget, ui->tituloTela, ui->menuLateral,
                                    ui->painelConteudo, ui->perfilTela, ui->botaoSairSistema);
    AzimuteUi::makeClickable(ui->perfilTela, [this] {
        QMessageBox::information(this, tr("Perfil"), tr("Fora de escopo da sprint: Atualização de Perfil"));
    });
    AzimuteUi::normalizeSidebar(ui->menuLateral, tr("Eventos e atividades"));
    auto *atividadeLayout = new QVBoxLayout(ui->painelConteudo);
    atividadeLayout->setContentsMargins(10, 10, 10, 10);
    atividadeLayout->setSpacing(10);
    auto *atividadeHeader = new QHBoxLayout;
    atividadeHeader->addWidget(ui->tituloBloco);
    atividadeHeader->addStretch();
    atividadeHeader->addWidget(ui->botaoCadastrarAtividade);
    atividadeLayout->addLayout(atividadeHeader);

    auto *filtroLayout = new QHBoxLayout;
    filtroLayout->setSpacing(6);
    filtroLayout->addWidget(new QLabel(tr("Período"), ui->painelConteudo));
    filtroInicioAtividade = new QLineEdit(ui->painelConteudo);
    filtroInicioAtividade->setObjectName("filtroInicioAtividade");
    filtroInicioAtividade->setPlaceholderText(tr("De (DD/MM/AAAA)"));
    filtroInicioAtividade->setMaximumWidth(125);
    filtroLayout->addWidget(filtroInicioAtividade);
    filtroFimAtividade = new QLineEdit(ui->painelConteudo);
    filtroFimAtividade->setObjectName("filtroFimAtividade");
    filtroFimAtividade->setPlaceholderText(tr("Até (DD/MM/AAAA)"));
    filtroFimAtividade->setMaximumWidth(125);
    filtroLayout->addWidget(filtroFimAtividade);
    filtroSituacaoAtividade = new QComboBox(ui->painelConteudo);
    filtroSituacaoAtividade->setObjectName("filtroSituacaoAtividade");
    filtroSituacaoAtividade->addItem(tr("Todas as situações"), QString());
    filtroSituacaoAtividade->addItem(tr("Confirmada"), tr("Confirmada"));
    filtroSituacaoAtividade->addItem(tr("Realizada"), tr("Realizada"));
    filtroSituacaoAtividade->addItem(tr("Cancelada"), tr("Cancelada"));
    filtroSituacaoAtividade->setToolTip(tr("Filtra pelo estado da atividade."));
    AzimuteUi::styleComboBox(filtroSituacaoAtividade);
    filtroLayout->addWidget(filtroSituacaoAtividade, 1);
    atividadeLayout->addLayout(filtroLayout);

    auto *atividadeBody = new QHBoxLayout;
    atividadeBody->setSpacing(10);
    atividadeBody->addWidget(ui->listaAtividades, 1);
    auto *atividadeActions = new QVBoxLayout;
    atividadeActions->setSpacing(10);
    atividadeActions->addWidget(ui->botaoAtualizarAtividade);
    atividadeActions->addWidget(ui->botaoRemoverAtividade);
    atividadeActions->addStretch();
    atividadeBody->addLayout(atividadeActions);
    atividadeLayout->addLayout(atividadeBody, 1);

    homePage = takeCentralWidget();
    paginas = new QStackedWidget(this);
    paginas->addWidget(homePage);
    setCentralWidget(paginas);
    currentRoute = tr("Eventos e atividades");

    AzimuteUi::enableButton(ui->botaoCadastrarAtividade);
    AzimuteUi::enableButton(ui->botaoAtualizarAtividade);
    AzimuteUi::enableButton(ui->botaoRemoverAtividade);
    AzimuteUi::connectExit(ui->botaoSairSistema);

    connect(filtroInicioAtividade, SIGNAL(editingFinished()), this, SLOT(refreshActivities()));
    connect(filtroFimAtividade, SIGNAL(editingFinished()), this, SLOT(refreshActivities()));
    connect(filtroSituacaoAtividade, SIGNAL(currentIndexChanged(int)), this, SLOT(refreshActivities()));

    auto* barra = addToolBar(tr("Sessão"));
    barra->setMovable(false);
    auto* trocar = barra->addAction(tr("Trocar sessão (demonstração)"));
    trocar->setObjectName("acaoTrocarSessao");
    connect(trocar, SIGNAL(triggered()), this, SLOT(trocarSessao()));
    auto* tipos = new QComboBox(barra);
    tipos->setObjectName("escolhaTiposAtividade");
    tipos->setAccessibleName(tr("Regra de tipos de atividade"));
    tipos->addItems({tr("Com acampamento"), tr("Sem acampamento")});
    tipos->setCurrentIndex(api.tiposAtivos() == TiposAtividade::SemAcampamento ? 1 : 0);
    controleTipos = barra->addWidget(tipos);
    connect(tipos, &QComboBox::currentIndexChanged, this, [this](int indice) {
        api.definirTipos(indice == 1 ? TiposAtividade::SemAcampamento : TiposAtividade::ComAcampamento);
    });
    auto* calculo = new QComboBox(barra);
    calculo->setObjectName("escolhaCalculoFrequencia");
    calculo->addItems({tr("Frequência padrão"), tr("Frequência rigorosa")});
    calculo->setAccessibleName(tr("Cálculo de frequência"));
    calculo->setCurrentIndex(api.frequenciaAtiva() == Frequencia::Rigorosa ? 1 : 0);
    controleFrequencia = barra->addWidget(calculo);
    connect(calculo, SIGNAL(currentIndexChanged(int)), this, SLOT(trocarCalculo(int)));
    configurarMenu(homePage);
    refreshActivities();
}

void ListaEventosAtividades::trocarCalculo(int indice)
{
    if (!api.definirFrequencia(indice == 1 ? Frequencia::Rigorosa : Frequencia::Padrao)) return;
    if (auto* historico = qobject_cast<HistoricoParticipacao*>(paginas->currentWidget()))
        historico->refreshHistory();
}

void ListaEventosAtividades::trocarSessao()
{
    auto& repo = api.fabrica.repositorio();
    QStringList opcoes;
    for (int i = 0; i < repo.userCount(); ++i) {
        const auto& user = repo.userAt(i);
        opcoes << tr("%1 — %2 (%3)").arg(user.id()).arg(QString::fromStdString(user.details().name()),
                                                       QString::fromStdString(user.role()));
    }
    bool ok = false;
    const QString escolha = QInputDialog::getItem(this, tr("Sessão de demonstração"),
        tr("Entrar como"), opcoes, 0, false, &ok);
    if (!ok) return;
    api.entrar(repo.userAt(opcoes.indexOf(escolha)));
    configurarMenu(homePage);
    if (api.atual().role() == "Chefe Escotista") showHome();
    else if (api.atual().role() == "Dirigente da UEL") {
        showPage(new ListaUsuarios(api), tr("Usuários"));
    } else navigateTo(tr("Histórico de participação"));
}

void ListaEventosAtividades::configurarMenu(QWidget* pagina)
{
    const auto papel = api.atual().role();
    controleTipos->setVisible(papel == "Dirigente da UEL");
    controleFrequencia->setVisible(papel == "Dirigente da UEL");
    if (auto* perfil = pagina->findChild<QLabel*>("perfilTela"))
        perfil->setText(QString::fromStdString(api.atual().details().name()));
    auto* menu = pagina->findChild<QListWidget*>("menuLateral");
    for (int i = 0; menu && i < menu->count(); ++i) {
        auto* item = menu->item(i);
        const QString rota = item->text();
        bool permitido = papel == "Chefe Escotista";
        if (rota == tr("Usuários")) permitido = papel == "Dirigente da UEL";
        if (rota == tr("Justificar falta")) permitido = papel == "Jovem";
        if (rota == tr("Histórico de participação")) permitido = true;
        item->setHidden(!permitido);
    }
}

void ListaEventosAtividades::on_menuLateral_itemClicked(QListWidgetItem* item)
{
    if (item && !item->isHidden()) navigateTo(item->text());
}

void ListaEventosAtividades::on_listaAtividades_itemDoubleClicked(QListWidgetItem* item)
{
    if (!item) return;
    const auto* a = api.fabrica.repositorio().findActivity(item->data(Qt::UserRole).toInt());
    if (!a || a->sectionId() != api.atual().sectionId()) return;
    const auto& d = a->details();
    QMessageBox::information(this, tr("Detalhes da atividade"), item->text()
        + tr("\nLocal: %1\nTipo: %2\nRamo: %3\nDescrição: %4")
          .arg(QString::fromStdString(d.place()), QString::fromStdString(d.type()),
               QString::fromStdString(d.branch()), QString::fromStdString(d.description())));
}

void ListaEventosAtividades::on_botaoCadastrarAtividade_clicked()
{
    FormularioAtividadeEvento dialog(api, this);
    if (dialog.exec() == QDialog::Accepted) refreshActivities();
}

void ListaEventosAtividades::on_botaoAtualizarAtividade_clicked()
{
    AzimuteUi::showOutOfScope(this, tr("atualizar atividade/evento"));
}

void ListaEventosAtividades::on_botaoRemoverAtividade_clicked()
{
    AzimuteUi::showOutOfScope(this, tr("remover atividade/evento"));
}

void ListaEventosAtividades::navigateTo(const QString &route)
{
    if (route.contains(tr("Eventos e atividades"), Qt::CaseInsensitive)) {
        showHome();
        return;
    }

    if (route.contains(tr("Registro de presença"), Qt::CaseInsensitive)) {
        showPage(new SelecaoAtividade(api), tr("Registro de presença"));
    } else if (route.contains(tr("Histórico de participação"), Qt::CaseInsensitive)) {
        showPage(new HistoricoParticipacao(api), tr("Histórico de participação"));
    } else if (route == tr("Justificar falta") && api.atual().role() == "Jovem") {
        if (currentRoute != route) showPage(new JustificarFalta(api), route);
    } else if (route.compare(tr("Justificativas recebidas"), Qt::CaseInsensitive) == 0) {
        showPage(new JustificativasPendentes(api, this), tr("Justificativas recebidas"));
    } else if (route.compare(tr("Justificativas pendentes"), Qt::CaseInsensitive) == 0) {
        JustificativasPendentes dialog(api, this, true);
        dialog.exec();
    } else if (route.contains(tr("Alertas"), Qt::CaseInsensitive)) {
        showPage(new Alertas(api), tr("Alertas"));
    } else if (route.contains(tr("Usuário"), Qt::CaseInsensitive)
               || route.contains(tr("Usuários"), Qt::CaseInsensitive)) {
        if (currentRoute != tr("Usuários"))
            showPage(new ListaUsuarios(api), tr("Usuários"));
    }
}

void ListaEventosAtividades::showHome()
{
    QWidget* anterior = paginas->currentWidget();
    paginas->setCurrentWidget(homePage);
    if (anterior != homePage) {
        paginas->removeWidget(anterior);
        anterior->deleteLater();
    }
    currentRoute = tr("Eventos e atividades");
    setWindowTitle(tr("Azimute"));
    ui->menuLateral->setCurrentRow(1);
    refreshActivities();
}

void ListaEventosAtividades::showPage(QWidget *page, const QString &route)
{
    QWidget* anterior = paginas->currentWidget();
    page->setWindowFlags(Qt::Widget);
    paginas->addWidget(page);
    paginas->setCurrentWidget(page);
    if (anterior != homePage) {
        paginas->removeWidget(anterior);
        anterior->deleteLater();
    }
    currentRoute = route;
    setWindowTitle(tr("Azimute"));
    AzimuteUi::normalizeSidebar(page->findChild<QListWidget *>("menuLateral"), route);
    configurarMenu(page);
    connectPageNavigation(page);
}

void ListaEventosAtividades::connectPageNavigation(QWidget *page)
{
    auto *menu = page->findChild<QListWidget *>(tr("menuLateral"));
    if (!menu)
        return;
    if (auto *profile = page->findChild<QLabel *>("perfilTela"))
        AzimuteUi::makeClickable(profile, [this] {
            QMessageBox::information(this, tr("Perfil"), tr("Fora de escopo da sprint: Atualização de Perfil"));
        });
    connect(menu, SIGNAL(itemClicked(QListWidgetItem*)), this, SLOT(on_menuLateral_itemClicked(QListWidgetItem*)));
}

void ListaEventosAtividades::refreshActivities()
{
    ui->listaAtividades->clear();

    const auto inicio = filtroInicioAtividade->text().isEmpty() ? QDate(1, 1, 1)
        : QDate::fromString(filtroInicioAtividade->text(), "dd/MM/yyyy");
    const auto fim = filtroFimAtividade->text().isEmpty() ? QDate(9999, 12, 31)
        : QDate::fromString(filtroFimAtividade->text(), "dd/MM/yyyy");
    QString aviso;
    if (!inicio.isValid() || !fim.isValid() || inicio > fim) {
        aviso = tr("Informe um período válido (DD/MM/AAAA).");
    } else {
        auto& lista = api.fabrica.createColecaoAtividade();
        if (!api.consultarAtividades(inicio, fim, filtroSituacaoAtividade->currentData().toString(),
                                     api.atual().sectionId(), lista)) {
            aviso = tr("Consulta recusada para esta sessão.");
        } else if (lista.size() == 0) {
            aviso = tr("Nenhuma atividade no período.");
        }
        for (int i = 0; i < lista.size(); ++i) {
            const auto& a = lista.at(i);
            const auto& dados = a.details();
            const auto& d = dados.date();
            auto* item = new QListWidgetItem(tr("#%1 — %2 | %3 %4 | %5")
                .arg(a.id()).arg(QString::fromStdString(dados.title()), QDate(d.year(), d.month(), d.day()).toString("dd/MM/yyyy"),
                                QString::fromStdString(dados.startTime()), QString::fromStdString(a.status())), ui->listaAtividades);
            item->setData(Qt::UserRole, a.id());
        }
    }
    if (!aviso.isEmpty()) (new QListWidgetItem(aviso, ui->listaAtividades))->setFlags(Qt::NoItemFlags);
}

ListaEventosAtividades::~ListaEventosAtividades()
{
    delete ui;
}
