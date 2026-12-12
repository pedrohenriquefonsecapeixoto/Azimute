#ifndef FORMULARIOATIVIDADEEVENTO_H
#define FORMULARIOATIVIDADEEVENTO_H

class SessaoGui;
class QLineEdit;

#include <QDialog>
#include <QComboBox>
#include <QLabel>

namespace Ui {
class FormularioAtividadeEvento;
}

class FormularioAtividadeEvento : public QDialog
{
    Q_OBJECT

public:
    explicit FormularioAtividadeEvento(SessaoGui& contexto, QWidget *parent = nullptr);
    ~FormularioAtividadeEvento() override;

private slots:
    void on_botaoSalvarAtividade_clicked();
    void on_botaoRemoverFormularioAtividade_clicked();

private:
    FormularioAtividadeEvento(const FormularioAtividadeEvento&) = delete;
    FormularioAtividadeEvento& operator=(const FormularioAtividadeEvento&) = delete;

    SessaoGui& api;
    Ui::FormularioAtividadeEvento *ui;
    QLineEdit* descricao = nullptr;
};

#endif
