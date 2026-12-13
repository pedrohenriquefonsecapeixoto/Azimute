#ifndef LISTAUSUARIOS_H
#define LISTAUSUARIOS_H

class SessaoGui;

#include <QMainWindow>

namespace Ui {
class ListaUsuarios;
}

class ListaUsuarios : public QMainWindow
{
    Q_OBJECT

public:
    explicit ListaUsuarios(SessaoGui& contexto, QWidget *parent = nullptr);
    ~ListaUsuarios() override;

    void refreshUsers();

private slots:
    void on_botaoCadastrarUsuario_clicked();
    void on_botaoDistribuir_clicked();

private:
    ListaUsuarios(const ListaUsuarios&) = delete;
    ListaUsuarios& operator=(const ListaUsuarios&) = delete;

    SessaoGui& api;
    Ui::ListaUsuarios *ui;
};

#endif
