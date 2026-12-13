#ifndef LISTAEVENTOSATIVIDADES_H
#define LISTAEVENTOSATIVIDADES_H

class SessaoGui;

#include <QMainWindow>

class QWidget;
class QStackedWidget;
class QListWidgetItem;
class QComboBox;
class QLineEdit;
class QAction;

QT_BEGIN_NAMESPACE
namespace Ui {
class ListaEventosAtividades;
}
QT_END_NAMESPACE

class ListaEventosAtividades : public QMainWindow
{
    Q_OBJECT

public:
    explicit ListaEventosAtividades(SessaoGui& contexto, QWidget *parent = nullptr);
    ~ListaEventosAtividades() override;

private slots:
    void refreshActivities();
    void trocarSessao();
    void trocarCalculo(int indice);
    void on_menuLateral_itemClicked(QListWidgetItem* item);
    void on_listaAtividades_itemDoubleClicked(QListWidgetItem* item);
    void on_botaoCadastrarAtividade_clicked();
    void on_botaoAtualizarAtividade_clicked();
    void on_botaoRemoverAtividade_clicked();

private:
    ListaEventosAtividades(const ListaEventosAtividades&) = delete;
    ListaEventosAtividades& operator=(const ListaEventosAtividades&) = delete;

    void configurarMenu(QWidget* pagina);
    QAction* controleTipos = nullptr;
    QAction* controleFrequencia = nullptr;
    void navigateTo(const QString &route);
    void showHome();
    void showPage(QWidget *page, const QString &route);
    void connectPageNavigation(QWidget *page);

    SessaoGui& api;
    Ui::ListaEventosAtividades *ui;
    QWidget *homePage = nullptr;
    QStackedWidget *paginas = nullptr;
    QString currentRoute;
    QLineEdit *filtroInicioAtividade = nullptr;
    QLineEdit *filtroFimAtividade = nullptr;
    QComboBox *filtroSituacaoAtividade = nullptr;
};
#endif
