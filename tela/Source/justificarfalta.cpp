#include "justificarfalta.h"
#include "ui_justificarfalta.h"

#include "azimute_interaction_helpers.h"
#include "sessao_gui.h"

#include <exception>

JustificarFalta::JustificarFalta(SessaoGui& contexto, QWidget* parent)
    : QMainWindow(parent), api(contexto), ui(new Ui::JustificarFalta)
{
    ui->setupUi(this);
    AzimuteUi::applyResponsiveShell(ui->centralwidget, ui->tituloTela, ui->menuLateral,
                                    ui->painelConteudo, ui->perfilTela, ui->botaoSairSistema);
    AzimuteUi::enableButton(ui->botaoEnviarJustificativa);
    AzimuteUi::connectExit(ui->botaoSairSistema);
    atualizarFaltas();
}

JustificarFalta::~JustificarFalta()
{
    delete ui;
}

void JustificarFalta::atualizarFaltas()
{
    ui->campoAtividade->clear();
    auto& repo = api.fabrica.repositorio();
    for (const int id : api.faltasJustificaveis()) {
        const auto& dados = repo.findActivity(id)->details();
        const auto& d = dados.date();
        ui->campoAtividade->addItem(tr("%1 — %2 (#%3)")
            .arg(QString::fromStdString(dados.title()), QDate(d.year(), d.month(), d.day()).toString("dd/MM/yyyy"))
            .arg(id), id);
    }
    const bool temFaltas = ui->campoAtividade->count() > 0;
    ui->campoAtividade->setEnabled(temFaltas);
    ui->campoMotivo->setEnabled(temFaltas);
    ui->botaoEnviarJustificativa->setEnabled(temFaltas);
    ui->avisoSemFaltas->setVisible(!temFaltas);
}

void JustificarFalta::on_botaoEnviarJustificativa_clicked()
{
    const QString motivo = ui->campoMotivo->toPlainText().trimmed();
    if (motivo.isEmpty()) {
        QMessageBox::warning(this, tr("Justificar falta"), tr("Escreva o motivo da falta."));
        ui->campoMotivo->setFocus();
        return;
    }

    try {
        if (!api.registrarJustificativa(ui->campoAtividade->currentData().toInt(), motivo)) {
            atualizarFaltas();
            QMessageBox::warning(this, tr("Justificar falta"), tr("Esta falta não está disponível para justificativa."));
            return;
        }
    } catch (const std::exception&) {
        QMessageBox::warning(this, tr("Justificar falta"), tr("Não foi possível enviar a justificativa. Tente novamente."));
        return;
    }

    ui->campoMotivo->clear();
    atualizarFaltas();
    QMessageBox::information(this, tr("Justificar falta"), tr("Justificativa enviada ao chefe da seção."));
}
