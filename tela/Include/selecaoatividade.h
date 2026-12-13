#ifndef SELECAOATIVIDADE_H
#define SELECAOATIVIDADE_H

class SessaoGui;

#include <QMainWindow>

namespace Ui {
class SelecaoAtividade;
}

class SelecaoAtividade : public QMainWindow
{
    Q_OBJECT

public:
    explicit SelecaoAtividade(SessaoGui& contexto, QWidget *parent = nullptr);
    ~SelecaoAtividade() override;

    void refreshActivities();

private slots:
    void on_listaAtividadesChamada_itemDoubleClicked();

private:
    SelecaoAtividade(const SelecaoAtividade&) = delete;
    SelecaoAtividade& operator=(const SelecaoAtividade&) = delete;

    SessaoGui& api;
    Ui::SelecaoAtividade *ui;
};

#endif
