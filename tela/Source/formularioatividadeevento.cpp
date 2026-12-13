#include "sessao_gui.h"
#include <exception>
#include "formularioatividadeevento.h"
#include "ui_formularioatividadeevento.h"

#include "azimute_interaction_helpers.h"

#include <QMessageBox>
#include <QDate>
#include <QTime>
#include <QStringList>

FormularioAtividadeEvento::FormularioAtividadeEvento(SessaoGui& contexto, QWidget *parent)
    : QDialog(parent)
    , api(contexto)
    , ui(new Ui::FormularioAtividadeEvento)
{
    ui->setupUi(this);

    ui->rotuloRegrasAtivas->hide();
    ui->listaRegrasAtivas->hide();
    ui->avisoRemocaoAtividade->hide();
    descricao = new QLineEdit(ui->painelConteudo);
    descricao->setPlaceholderText(tr("Descrição opcional"));
    descricao->setGeometry(10, 221, 455, 28);
    ui->botaoSalvarAtividade->move(10, 265);
    ui->botaoRemoverFormularioAtividade->move(110, 265);

    AzimuteUi::enableEditor(ui->campoTituloAtividade);
    AzimuteUi::enableEditor(ui->campoDataAtividade);
    AzimuteUi::enableEditor(ui->campoHorarioAtividade);
    AzimuteUi::enableEditor(ui->campoLocalAtividade);
    AzimuteUi::enableEditor(ui->campoTipoAtividade);
    const QStringList sections = {tr("Lobinho"), tr("Escoteiro"), tr("Sênior"), tr("Pioneiro")};
    ui->campoRamoAtividade->clear();
    ui->campoRamoAtividade->setEditable(true);
    for (const QString &section : sections)
        ui->campoRamoAtividade->addItem(section, section);
    ui->campoRamoAtividade->setCurrentIndex(-1);
    ui->campoRamoAtividade->lineEdit()->setPlaceholderText(tr("Selecione ou digite o ramo"));
    AzimuteUi::styleComboBox(ui->campoRamoAtividade);
    ui->campoSituacaoAtividade->setText(tr("Confirmada"));
    ui->campoSituacaoAtividade->setReadOnly(true);

    AzimuteUi::enableButton(ui->botaoSalvarAtividade);
    AzimuteUi::enableButton(ui->botaoRemoverFormularioAtividade);

    ui->campoRamoAtividade->setEnabled(true);
}

void FormularioAtividadeEvento::on_botaoSalvarAtividade_clicked()
{
    if (!AzimuteUi::requireFields(this, {
            {ui->campoTituloAtividade, tr("Título/descrição")},
            {ui->campoDataAtividade, tr("Data")},
            {ui->campoHorarioAtividade, tr("Horário")},
            {ui->campoLocalAtividade, tr("Local")}}))
        return;

    if (ui->campoRamoAtividade->currentText().trimmed().isEmpty()) {
        QMessageBox::warning(this, tr("Dados incompletos"),
                             tr("Selecione o ramo ou a seção participante."));
        ui->campoRamoAtividade->setFocus();
        return;
    }

    const QString type = ui->campoTipoAtividade->text().trimmed();
    if (type.isEmpty()) {
        QMessageBox::warning(this, tr("Dados incompletos"), tr("Preencha o campo Tipo."));
        return;
    }

    if (!QDate::fromString(ui->campoDataAtividade->text().trimmed(), tr("dd/MM/yyyy")).isValid()) {
        QMessageBox::warning(this, tr("Dados inválidos"),
                             tr("Informe a data no formato DD/MM/AAAA."));
        ui->campoDataAtividade->setFocus();
        return;
    }
    if (!QTime::fromString(ui->campoHorarioAtividade->text().trimmed(), tr("HH:mm")).isValid()) {
        QMessageBox::warning(this, tr("Dados inválidos"),
                             tr("Informe o horário no formato HH:MM."));
        ui->campoHorarioAtividade->setFocus();
        return;
    }

    const QDate data = QDate::fromString(ui->campoDataAtividade->text().trimmed(), "dd/MM/yyyy");
    auto& dados = api.fabrica.createDadosAtividade(ui->campoTituloAtividade->text().trimmed().toStdString(),
        api.data(data), ui->campoHorarioAtividade->text().trimmed().toStdString(),
        ui->campoLocalAtividade->text().trimmed().toStdString(), type.toStdString(),
        ui->campoRamoAtividade->currentText().trimmed().toStdString(), descricao->text().trimmed().toStdString());
    auto& atividade = api.fabrica.createAtividade();
    bool cadastrada;
    try {
        cadastrada = api.atividades.registrar(dados, atividade, api.sessaoAtividades);
    } catch (const std::exception& erro) {
        QMessageBox::warning(this, tr("Erro ao salvar a atividade"), QString::fromUtf8(erro.what()));
        return;
    }
    if (!cadastrada) {
        if (!api.permiteTipo(dados)) {
            QMessageBox::warning(this, tr("Atividade recusada"),
                tr("O tipo “%1” não é permitido pela regra do Dirigente. "
                   "Confira o tipo e use maiúscula apenas na primeira letra.").arg(type));
            ui->campoTipoAtividade->setFocus();
            ui->campoTipoAtividade->selectAll();
        } else {
            QMessageBox::warning(this, tr("Atividade recusada"), tr("Verifique os dados e a sessão do chefe."));
        }
        return;
    }
    QMessageBox::information(this, tr("Atividade cadastrada"), tr("Atividade confirmada. ID %1.").arg(atividade.id()));
    accept();
}

void FormularioAtividadeEvento::on_botaoRemoverFormularioAtividade_clicked()
{
    AzimuteUi::showOutOfScope(this, tr("remover atividade/evento"));
}

FormularioAtividadeEvento::~FormularioAtividadeEvento()
{
    delete ui;
}
