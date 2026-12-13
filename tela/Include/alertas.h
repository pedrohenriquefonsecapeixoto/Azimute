#ifndef ALERTAS_H
#define ALERTAS_H

class SessaoGui;

#include <QMainWindow>

class QListWidgetItem;

namespace Ui {
class Alertas;
}

class Alertas : public QMainWindow
{
    Q_OBJECT

public:
    explicit Alertas(SessaoGui& contexto, QWidget *parent = nullptr);
    ~Alertas() override;

private slots:
    void on_botaoJustificativasPendentes_clicked();
    void on_listaAlertasJustificativas_itemDoubleClicked(QListWidgetItem *item);

private:
    Alertas(const Alertas&) = delete;
    Alertas& operator=(const Alertas&) = delete;

    SessaoGui& api;
    Ui::Alertas *ui;
};

#endif
