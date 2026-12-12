#ifndef CADASTROGESTAOUSUARIO_H
#define CADASTROGESTAOUSUARIO_H

class SessaoGui;

#include <QDialog>

namespace Ui {
class CadastroGestaoUsuario;
}

class CadastroGestaoUsuario : public QDialog
{
    Q_OBJECT

public:
    explicit CadastroGestaoUsuario(SessaoGui& contexto, QWidget *parent = nullptr);
    ~CadastroGestaoUsuario() override;



private slots:
    void on_botaoSalvarUsuario_clicked();
    void on_botaoDesativarUsuario_clicked();

private:
    CadastroGestaoUsuario(const CadastroGestaoUsuario&) = delete;
    CadastroGestaoUsuario& operator=(const CadastroGestaoUsuario&) = delete;

    SessaoGui& api;
    Ui::CadastroGestaoUsuario *ui;
};

#endif
