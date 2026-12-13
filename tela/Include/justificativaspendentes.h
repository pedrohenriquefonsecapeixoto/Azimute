#ifndef JUSTIFICATIVASPENDENTES_H
#define JUSTIFICATIVASPENDENTES_H

class SessaoGui;

#include <QDialog>

class QListWidgetItem;

namespace Ui {
class JustificativasPendentes;
}

class JustificativasPendentes : public QDialog
{
    Q_OBJECT

public:
    explicit JustificativasPendentes(SessaoGui& contexto, QWidget *parent = nullptr, bool compact = false);
    ~JustificativasPendentes() override;

private slots:
    void on_botaoTratarJustificativa_clicked();
    void on_listaJustificativasPendentes_itemDoubleClicked(QListWidgetItem *item);

private:
    JustificativasPendentes(const JustificativasPendentes&) = delete;
    JustificativasPendentes& operator=(const JustificativasPendentes&) = delete;

    SessaoGui& api;
    Ui::JustificativasPendentes *ui;
};

#endif
