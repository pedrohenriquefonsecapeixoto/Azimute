#ifndef HISTORICOPARTICIPACAO_H
#define HISTORICOPARTICIPACAO_H

class SessaoGui;

#include <QMainWindow>

class QComboBox;
class QLineEdit;

namespace Ui {
class HistoricoParticipacao;
}

class HistoricoParticipacao : public QMainWindow
{
    Q_OBJECT

public:
    explicit HistoricoParticipacao(SessaoGui& contexto, QWidget *parent = nullptr);
    ~HistoricoParticipacao() override;

public slots:
    void refreshHistory();

private:
    HistoricoParticipacao(const HistoricoParticipacao&) = delete;
    HistoricoParticipacao& operator=(const HistoricoParticipacao&) = delete;

    SessaoGui& api;
    Ui::HistoricoParticipacao *ui;
    QLineEdit *filtroInicioHistorico = nullptr;
    QLineEdit *filtroFimHistorico = nullptr;
    QComboBox *filtroIntegranteHistorico = nullptr;
    QComboBox *filtroSecaoHistorico = nullptr;
};

#endif
