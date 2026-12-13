#include "sessao_gui.h"
#include <exception>
#include "cadastrogestaousuario.h"
#include "ui_cadastrogestaousuario.h"

#include "azimute_interaction_helpers.h"

#include <QComboBox>
#include <QMessageBox>

CadastroGestaoUsuario::CadastroGestaoUsuario(SessaoGui& contexto, QWidget *parent)
    : QDialog(parent)
    , api(contexto)
    , ui(new Ui::CadastroGestaoUsuario)
{
    ui->setupUi(this);

    setFixedSize(515, 300);
    ui->tituloTela->hide();
    ui->perfilTela->hide();
    ui->menuLateral->hide();
    ui->botaoSairSistema->hide();
    ui->botaoDesativarUsuario->hide();
    ui->painelConteudo->setGeometry(20, 20, 475, 254);

    AzimuteUi::enableEditor(ui->campoNomeUsuario);
    AzimuteUi::enableEditor(ui->campoNascimentoUsuario);
    AzimuteUi::enableEditor(ui->campoVinculoUsuario);
    ui->campoVinculoUsuario->setPlaceholderText(tr("Vínculo"));
    ui->campoNascimentoUsuario->setPlaceholderText("DD/MM/AAAA");
    ui->campoRecuperacaoUsuario->hide();
    ui->rotuloRecuperacaoUsuario->hide();
    ui->campoResponsavelUsuario->hide();
    ui->rotuloResponsavelUsuario->hide();
    AzimuteUi::enableButton(ui->botaoSalvarUsuario);
    AzimuteUi::enableButton(ui->botaoDesativarUsuario);
}

void CadastroGestaoUsuario::on_botaoSalvarUsuario_clicked()
{
    const QString nome = ui->campoNomeUsuario->text().trimmed();
    const QDate nascimento = QDate::fromString(ui->campoNascimentoUsuario->text().trimmed(), "dd/MM/yyyy");
    const QString vinculo = ui->campoVinculoUsuario->text().trimmed();
    const QString papel = ui->campoPapelUsuario->currentText();
    const int secao = ui->campoSecaoUsuario->value();
    if (nome.isEmpty() || !nascimento.isValid() || vinculo.isEmpty() || (secao == 0 && papel != "Dirigente da UEL")) {
        QMessageBox::warning(this, tr("Cadastro"), tr("Confira o nome, nascimento, vínculo e seção."));
        return;
    }
    auto& dados = api.fabrica.createDadosUsuario(nome.toStdString(), api.data(nascimento),
        vinculo.toStdString(), papel.toStdString(), secao);
    auto& usuario = api.fabrica.createUsuario();
    try {
        if (!api.usuarios.registrar(dados, usuario, api.sessaoUsuarios)) {
            QMessageBox::warning(this, tr("Cadastro recusado"), tr("Confira os dados, a permissão e se o cadastro já existe."));
            return;
        }
    } catch (const std::exception& erro) {
        QMessageBox::warning(this, tr("Erro ao salvar o usuário"), QString::fromUtf8(erro.what()));
        return;
    }
    QMessageBox::information(this, tr("Usuário cadastrado"), tr("Cadastro concluído. ID %1.").arg(usuario.id()));
    accept();
}

void CadastroGestaoUsuario::on_botaoDesativarUsuario_clicked()
{
    AzimuteUi::showOutOfScope(this, tr("desativar usuário"));
}

CadastroGestaoUsuario::~CadastroGestaoUsuario()
{
    delete ui;
}
