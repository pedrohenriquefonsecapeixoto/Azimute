#ifndef REGISTROPRESENCA_H
#define REGISTROPRESENCA_H

class SessaoGui;

#include <QDialog>

namespace Ui {
class RegistroPresenca;
}

class RegistroPresenca : public QDialog
{
    Q_OBJECT

public:
    explicit RegistroPresenca(SessaoGui& contexto, int idAtividade, QWidget *parent = nullptr);
    ~RegistroPresenca() override;

private slots:
    void on_botaoSalvarPresenca_clicked();

private:
    RegistroPresenca(const RegistroPresenca&) = delete;
    RegistroPresenca& operator=(const RegistroPresenca&) = delete;

    SessaoGui& api;
    int atividade;
    Ui::RegistroPresenca *ui;
};

#endif
