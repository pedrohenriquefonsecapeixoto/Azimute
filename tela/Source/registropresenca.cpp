#include "sessao_gui.h"
#include <exception>
#include "registropresenca.h"
#include "ui_registropresenca.h"

#include "azimute_interaction_helpers.h"

#include <QComboBox>
#include <QHeaderView>
#include <QMessageBox>
#include <QLabel>
#include <QVBoxLayout>

RegistroPresenca::RegistroPresenca(SessaoGui& contexto, int idAtividade, QWidget *parent)
    : QDialog(parent)
    , api(contexto)
    , atividade(idAtividade)
    , ui(new Ui::RegistroPresenca)
{
    ui->setupUi(this);

    setWindowTitle(tr("Azimute"));
    resize(520, 430);
    setMinimumSize(480, 360);
    ui->tituloTela->hide();
    ui->perfilTela->hide();
    ui->menuLateral->hide();
    ui->botaoSairSistema->hide();

    auto *dialogLayout = new QVBoxLayout(this);
    dialogLayout->setContentsMargins(10, 10, 10, 10);
    dialogLayout->setSpacing(0);
    dialogLayout->addWidget(ui->painelConteudo, 1);

    auto *presencaLayout = new QVBoxLayout(ui->painelConteudo);
    presencaLayout->setContentsMargins(10, 10, 10, 10);
    presencaLayout->setSpacing(8);
    presencaLayout->addWidget(ui->tabelaRegistroPresenca, 1);
    presencaLayout->addWidget(ui->legendaRegistroPresenca);
    presencaLayout->addWidget(ui->avisoCorrecoesPresenca);
    auto *tempoRegistro = new QLabel(tr("Tempo de registro: ainda não registrado."), ui->painelConteudo);
    presencaLayout->addWidget(tempoRegistro);
    presencaLayout->addWidget(ui->botaoSalvarPresenca, 0, Qt::AlignLeft);

    ui->tabelaRegistroPresenca->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tabelaRegistroPresenca->setSelectionBehavior(QAbstractItemView::SelectRows);
    AzimuteUi::enableButton(ui->botaoSalvarPresenca);
    auto* tabela = ui->tabelaRegistroPresenca;
    tabela->setColumnCount(2);
    tabela->setHorizontalHeaderLabels({tr("Integrante"), tr("Marcação")});
    tabela->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    auto& membros = api.fabrica.createColecaoUsuario();
    const bool ok = api.presenca.listMembers(atividade, membros, api.sessaoPresenca);
    tabela->setRowCount(membros.size());
    for (int i = 0; i < membros.size(); ++i) {
        const auto& membro = membros.at(i);
        auto* nome = new QTableWidgetItem(QString::fromStdString(membro.details().name()));
        nome->setData(Qt::UserRole, membro.id());
        tabela->setItem(i, 0, nome);
        auto* estado = new QComboBox(tabela);
        estado->addItems({tr("Sem marcação"), "Presente", "Ausente", "Atraso"});
        tabela->setCellWidget(i, 1, estado);
    }
    ui->legendaRegistroPresenca->setText(ok ? tr("Marque os jovens que deseja registrar.") : tr("Consulta de integrantes recusada."));
    ui->avisoCorrecoesPresenca->setText(membros.size() ? tr("A API grava as marcações juntas após o fim da atividade.")
                                                      : tr("Nenhum jovem inscrito nesta atividade."));
    ui->botaoSalvarPresenca->setEnabled(ok && membros.size() > 0);
    int minutos = 0;
    if (api.presenca.recordingTime(atividade, minutos, api.sessaoPresenca))
        tempoRegistro->setText(tr("Primeiro registro feito %1 min após o fim da atividade.").arg(minutos));
}

void RegistroPresenca::on_botaoSalvarPresenca_clicked()
{
    auto& lote = api.fabrica.createColecaoParticipacao();
    auto* tabela = ui->tabelaRegistroPresenca;
    for (int i = 0; i < tabela->rowCount(); ++i) {
        auto* estado = qobject_cast<QComboBox*>(tabela->cellWidget(i, 1));
        if (estado->currentIndex() == 0) continue;
        const int id = tabela->item(i, 0)->data(Qt::UserRole).toInt();
        lote.add(api.fabrica.createParticipacao(id, estado->currentText().toStdString()));
    }
    if (lote.size() == 0) {
        QMessageBox::information(this, tr("Chamada"), tr("Escolha uma marcação para pelo menos um jovem."));
        return;
    }
    bool gravada;
    try {
        gravada = api.presenca.record(atividade, lote, api.sessaoPresenca);
    } catch (const std::exception& erro) {
        QMessageBox::warning(this, tr("Erro ao salvar a chamada"), QString::fromUtf8(erro.what()));
        return;
    }
    if (!gravada) {
        QMessageBox::warning(this, tr("Chamada recusada"),
            tr("Nenhuma marcação foi salva. Confira se a atividade terminou, se está cancelada ou se há um registro repetido."));
        return;
    }
    int minutos = 0;
    QString mensagem = tr("Marcações salvas: %1.").arg(lote.size());
    if (api.presenca.recordingTime(atividade, minutos, api.sessaoPresenca))
        mensagem += tr("\nPrimeiro registro feito %1 min após o fim da atividade.").arg(minutos);
    QMessageBox::information(this, tr("Chamada"), mensagem);
    accept();
}

RegistroPresenca::~RegistroPresenca()
{
    delete ui;
}
