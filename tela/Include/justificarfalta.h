#pragma once

#include <QMainWindow>

class SessaoGui;

namespace Ui {
class JustificarFalta;
}

class JustificarFalta : public QMainWindow
{
    Q_OBJECT

public:
    explicit JustificarFalta(SessaoGui& contexto, QWidget* parent = nullptr);
    ~JustificarFalta() override;

private slots:
    void on_botaoEnviarJustificativa_clicked();

private:
    JustificarFalta(const JustificarFalta&) = delete;
    JustificarFalta& operator=(const JustificarFalta&) = delete;

    void atualizarFaltas();

    SessaoGui& api;
    Ui::JustificarFalta* ui;
};
