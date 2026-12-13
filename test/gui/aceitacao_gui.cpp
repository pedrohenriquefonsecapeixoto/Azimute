#include "aplicacao.h"
#include "listaeventosatividades.h"
#include "sessao_gui.h"

#include <QtTest/QtTest>
#include <QAction>
#include <QComboBox>
#include <QFileInfo>
#include <QInputDialog>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QLocale>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QProcess>
#include <QProcessEnvironment>
#include <QPushButton>
#include <QRegularExpression>
#include <QStackedWidget>
#include <QTableWidget>
#include <QTemporaryDir>
#include <QTimer>
#include <QToolButton>

#include <memory>

namespace {

template<class T>
T* widget(QWidget& tela, const char* nome)
{
    return tela.findChild<T*>(QString::fromLatin1(nome));
}

void clicar(QWidget* botao)
{
    QVERIFY(botao);
    QVERIFY(botao->isVisible());
    QVERIFY(botao->isEnabled());
    QTest::mouseClick(botao, Qt::LeftButton);
}

void digitarTexto(QLineEdit* campo, const QString& texto)
{
    QVERIFY(campo);
    campo->setFocus();
    QTest::keyClick(campo, Qt::Key_A, Qt::ControlModifier);
    QTest::keyClick(campo, Qt::Key_Backspace);
    QTest::keyClicks(campo, texto);
}

void digitar(QWidget& tela, const char* nome, const QString& texto)
{
    auto* campo = widget<QLineEdit>(tela, nome);
    QVERIFY2(campo, nome);
    digitarTexto(campo, texto);
}

void filtrarData(QWidget& tela, const char* nome, const QString& texto)
{
    auto* campo = widget<QLineEdit>(tela, nome);
    QVERIFY2(campo, nome);
    digitarTexto(campo, texto);
    QTest::keyClick(campo, Qt::Key_Return);
}

void escolher(QComboBox* campo, int indice)
{
    QVERIFY(campo);
    QVERIFY(indice >= 0 && indice < campo->count());
    QVERIFY(campo->isEnabled());
    QTest::keyClick(campo, Qt::Key_Home);
    for (int i = 0; i < indice; ++i)
        QTest::keyClick(campo, Qt::Key_Down);
    QCOMPARE(campo->currentIndex(), indice);
}

void abrirItem(QListWidget* lista, int linha)
{
    QVERIFY(lista);
    QVERIFY(linha >= 0 && linha < lista->count());
    auto* item = lista->item(linha);
    lista->scrollToItem(item);
    const QPoint ponto = lista->visualItemRect(item).center();
    QTest::mouseClick(lista->viewport(), Qt::LeftButton, Qt::NoModifier, ponto);
    QTest::mouseDClick(lista->viewport(), Qt::LeftButton, Qt::NoModifier, ponto);
}

// O clique entra no exec() da janela modal. O timer interage com a janela
// durante esse loop e fecha o diálogo mesmo se uma asserção falhar.
template<class Acao, class Interacao>
void comDialogo(const char* classe, Acao acao, Interacao interacao)
{
    bool encontrou = false;
    QTimer monitor;
    QTimer prazo;
    prazo.setSingleShot(true);
    QObject::connect(&prazo, &QTimer::timeout, [] {
        if (auto* dialogo = qobject_cast<QDialog*>(QApplication::activeModalWidget()))
            dialogo->reject();
    });
    QObject::connect(&monitor, &QTimer::timeout, [&] {
        auto* dialogo = qobject_cast<QDialog*>(QApplication::activeModalWidget());
        if (!dialogo || QByteArray(dialogo->metaObject()->className()) != classe)
            return;
        encontrou = true;
        monitor.stop();
        prazo.stop();
        interacao(*dialogo);
        if (dialogo->isVisible()) dialogo->reject();
    });
    monitor.start(10);
    prazo.start(2000);
    acao();
    QVERIFY2(encontrou, classe);
}

template<class Acao>
QString mensagemDe(Acao acao, const QString& titulo)
{
    QString texto;
    comDialogo("QMessageBox", acao, [&](QDialog& dialogo) {
        auto& mensagem = static_cast<QMessageBox&>(dialogo);
        QCOMPARE(mensagem.windowTitle(), titulo);
        texto = mensagem.text();
        clicar(mensagem.button(QMessageBox::Ok));
    });
    return texto;
}

void selecionarSessao(QWidget& janela, int id)
{
    auto* acao = janela.findChild<QAction*>("acaoTrocarSessao");
    QVERIFY(acao);
    QToolButton* botao = nullptr;
    for (auto* candidato : janela.findChildren<QToolButton*>()) {
        if (candidato->defaultAction() == acao) botao = candidato;
    }
    comDialogo("QInputDialog", [&] { clicar(botao); }, [&](QDialog& dialogo) {
        auto* opcoes = dialogo.findChild<QComboBox*>();
        QVERIFY(opcoes);
        const int indice = opcoes->findText(QStringLiteral("%1 — ").arg(id), Qt::MatchStartsWith);
        escolher(opcoes, indice);
        for (auto* candidato : dialogo.findChildren<QPushButton*>()) {
            if (candidato->isDefault()) {
                clicar(candidato);
                return;
            }
        }
        QFAIL("Botão de confirmação da troca de sessão ausente");
    });
    QApplication::processEvents();
}

void preencherUsuario(QDialog& dialogo, const QString& nome)
{
    digitar(dialogo, "campoNomeUsuario", nome);
    digitar(dialogo, "campoNascimentoUsuario", "20/05/2012");
    digitar(dialogo, "campoVinculoUsuario", "UEL");
    escolher(widget<QComboBox>(dialogo, "campoPapelUsuario"), 0);
}

}

class AceitacaoGui : public QObject
{
    Q_OBJECT
public:
    AceitacaoGui() = default;
    ~AceitacaoGui() override = default;

private slots:
    void init();
    void cleanup();
    void usuarioPersisteAoReabrir();
    void cadastroUsuario_data();
    void cadastroUsuario();
    void cadastroAtividade_data();
    void cadastroAtividade();
    void regraDeTiposDoDirigente();
    void consultaAtividades_data();
    void consultaAtividades();
    void registroPresenca_data();
    void registroPresenca();
    void historicoDoJovem_data();
    void historicoDoJovem();
    void alertasDoChefe_data();
    void alertasDoChefe();
    void envioDeJustificativa();

private:
    AceitacaoGui(const AceitacaoGui&) = delete;
    AceitacaoGui& operator=(const AceitacaoGui&) = delete;

    IFabrica& fabrica = IFabrica::createFabrica();
    IRepositorio& repo = fabrica.repositorio();
    std::unique_ptr<SessaoGui> sessao;
    std::unique_ptr<ListaEventosAtividades> janela;
    QWidget& pagina();
    void irPara(const QString& rota);
    void trocarSessao(int id);
    void prepararJovem(int id, const char* nome, int secao = 2);
    void prepararAtividade(int id, const char* titulo, QDate data,
                           int secao = 2, const char* status = "Confirmada");
    void prepararChamada(int atividade, int jovem, const char* status);
};

void AceitacaoGui::init()
{
    repo.clear();
    sessao = std::make_unique<SessaoGui>(fabrica);
    janela = std::make_unique<ListaEventosAtividades>(*sessao);
    janela->resize(940, 620);
    janela->show();
    QApplication::processEvents();
}

void AceitacaoGui::cleanup()
{
    janela.reset();
    sessao.reset();
    repo.clear();
}

QWidget& AceitacaoGui::pagina()
{
    // Esta janela sempre hospeda suas páginas em um QStackedWidget.
    return *janela->findChild<QStackedWidget*>()->currentWidget();
}

void AceitacaoGui::irPara(const QString& rota)
{
    auto* menu = widget<QListWidget>(pagina(), "menuLateral");
    QVERIFY(menu);
    const auto itens = menu->findItems(rota, Qt::MatchExactly);
    QCOMPARE(itens.size(), 1);
    QVERIFY(!itens.front()->isHidden());
    menu->scrollToItem(itens.front());
    QTest::mouseClick(menu->viewport(), Qt::LeftButton, Qt::NoModifier,
                     menu->visualItemRect(itens.front()).center());
    QApplication::processEvents();
}

void AceitacaoGui::trocarSessao(int id)
{
    selecionarSessao(*janela, id);
}

void AceitacaoGui::prepararJovem(int id, const char* nome, int secao)
{
    repo.addUser(fabrica.createUsuario(id,
        fabrica.createDadosUsuario(nome, sessao->data(QDate(2012, 5, 20)), "UEL", "Jovem", secao)));
}

void AceitacaoGui::prepararAtividade(int id, const char* titulo, QDate data,
                                   int secao, const char* status)
{
    auto& dados = fabrica.createDadosAtividade(titulo, sessao->data(data), "08:00",
        "Sede", "Evento", "Escoteiro", "Levar cantil");
    auto& atividade = fabrica.createAtividade(id, dados, secao, status);
    for (int i = 0; i < repo.userCount(); ++i) {
        const auto& pessoa = repo.userAt(i);
        if (pessoa.role() == "Jovem" && pessoa.sectionId() == secao)
            atividade.enroll(pessoa.id());
    }
    repo.addActivity(atividade);
}

void AceitacaoGui::prepararChamada(int atividade, int jovem, const char* status)
{
    auto& participacao = fabrica.createParticipacao(jovem, status);
    participacao.attach(atividade, std::time(nullptr));
    auto& lote = fabrica.createColecaoParticipacao();
    lote.add(participacao);
    repo.addParticipation(lote);
}

void AceitacaoGui::usuarioPersisteAoReabrir()
{
    QTemporaryDir pasta;
    QVERIFY(pasta.isValid());
    const QString arquivo = pasta.filePath("azimute.db");
    auto ambiente = QProcessEnvironment::systemEnvironment();
    ambiente.insert("AZIMUTE_ARQUIVO_BANCO", arquivo);
    for (const QString& etapa : {QStringLiteral("cadastrar"), QStringLiteral("consultar")}) {
        QProcess processo;
        processo.setProcessEnvironment(ambiente);
        processo.setProcessChannelMode(QProcess::MergedChannels);
        processo.start(QCoreApplication::applicationFilePath(), {"--persistencia", etapa, arquivo});
        QVERIFY2(processo.waitForStarted(), qPrintable(processo.errorString()));
        QVERIFY2(processo.waitForFinished(20000), qPrintable(processo.errorString()));
        const QByteArray saida = processo.readAll();
        QVERIFY2(processo.exitStatus() == QProcess::NormalExit && processo.exitCode() == 0,
                 saida.constData());
        QVERIFY(QFileInfo(arquivo).size() > 0);
    }
}

void AceitacaoGui::cadastroUsuario_data()
{
    QTest::addColumn<bool>("duplicado");
    QTest::newRow("CT01-dados-validos") << false;
    QTest::newRow("CT02-cadastro-duplicado") << true;
}

void AceitacaoGui::cadastroUsuario()
{
    QFETCH(bool, duplicado);
    if (duplicado) prepararJovem(7, "Ana Souza");
    trocarSessao(1);
    auto* lista = widget<QListWidget>(pagina(), "listaUsuariosCadastrados");
    QVERIFY(lista);
    const int antes = lista->count();

    comDialogo("CadastroGestaoUsuario", [&] {
        clicar(widget<QPushButton>(pagina(), "botaoCadastrarUsuario"));
    }, [&](QDialog& dialogo) {
        preencherUsuario(dialogo, "Ana Souza");
        const auto texto = mensagemDe([&] { clicar(widget<QPushButton>(dialogo, "botaoSalvarUsuario")); },
            duplicado ? QStringLiteral("Cadastro recusado") : QStringLiteral("Usuário cadastrado"));
        if (duplicado) {
            QVERIFY(texto.contains("cadastro"));
            QVERIFY(dialogo.isVisible());
        } else {
            QVERIFY(texto.contains(QRegularExpression(R"(ID [1-9]\d*)")));
            QVERIFY(!dialogo.isVisible());
        }
    });

    QCOMPARE(lista->count(), antes + (duplicado ? 0 : 1));
    QCOMPARE(lista->findItems("Ana Souza", Qt::MatchContains).size(), 1);
    const auto linha = lista->findItems("Ana Souza", Qt::MatchContains).front()->text();
    QVERIFY(linha.contains("Jovem"));
    QVERIFY(linha.contains(QStringLiteral("seção 2"), Qt::CaseInsensitive));
}

void AceitacaoGui::cadastroAtividade_data()
{
    QTest::addColumn<bool>("semTitulo");
    QTest::newRow("CT01-atividade-confirmada") << false;
    QTest::newRow("CT02-titulo-vazio") << true;
}

void AceitacaoGui::cadastroAtividade()
{
    QFETCH(bool, semTitulo);
    comDialogo("FormularioAtividadeEvento", [&] {
        clicar(widget<QPushButton>(pagina(), "botaoCadastrarAtividade"));
    }, [&](QDialog& dialogo) {
        if (!semTitulo) digitar(dialogo, "campoTituloAtividade", "Trilha do grupo");
        digitar(dialogo, "campoDataAtividade", "03/10/2026");
        digitar(dialogo, "campoHorarioAtividade", "08:00");
        digitar(dialogo, "campoLocalAtividade", "Sede");
        auto* tipo = widget<QLineEdit>(dialogo, "campoTipoAtividade");
        auto* ramo = widget<QComboBox>(dialogo, "campoRamoAtividade");
        QVERIFY(tipo && ramo);
        digitarTexto(tipo, "Evento");
        digitarTexto(ramo->lineEdit(), "Escoteiro");

        const auto texto = mensagemDe([&] { clicar(widget<QPushButton>(dialogo, "botaoSalvarAtividade")); },
            semTitulo ? QStringLiteral("Dados incompletos") : QStringLiteral("Atividade cadastrada"));
        if (semTitulo) {
            QVERIFY(texto.contains(QStringLiteral("Título")));
            QVERIFY(dialogo.isVisible());
        } else {
            QVERIFY(texto.contains(QStringLiteral("Atividade confirmada")));
            QVERIFY(!dialogo.isVisible());
        }
    });

    auto* lista = widget<QListWidget>(pagina(), "listaAtividades");
    QVERIFY(lista);
    QCOMPARE(lista->count(), 1);
    if (semTitulo) {
        QCOMPARE(lista->item(0)->text(), QStringLiteral("Nenhuma atividade no período."));
    } else {
        QVERIFY(lista->item(0)->text().contains("Trilha do grupo"));
        QVERIFY(lista->item(0)->text().contains("Confirmada"));
        QVERIFY(lista->item(0)->text().startsWith("#"));
    }
}

void AceitacaoGui::regraDeTiposDoDirigente()
{
    auto* regra = widget<QComboBox>(*janela, "escolhaTiposAtividade");
    auto* calculo = widget<QComboBox>(*janela, "escolhaCalculoFrequencia");
    QVERIFY(regra && calculo);
    QVERIFY(!regra->isVisible() && !calculo->isVisible());
    trocarSessao(1);
    QVERIFY(regra->isVisible() && calculo->isVisible());
    escolher(regra, regra->findText("Sem acampamento"));
    trocarSessao(2);
    QVERIFY(!regra->isVisible() && !calculo->isVisible());

    auto abrirCadastro = [&] { clicar(widget<QPushButton>(pagina(), "botaoCadastrarAtividade")); };
    auto preencher = [&](QDialog& dialogo, const QString& titulo) {
        digitar(dialogo, "campoTituloAtividade", titulo);
        digitar(dialogo, "campoDataAtividade", "03/10/2026");
        digitar(dialogo, "campoHorarioAtividade", "08:00");
        digitar(dialogo, "campoLocalAtividade", "Sede");
        auto* ramo = widget<QComboBox>(dialogo, "campoRamoAtividade");
        QVERIFY(ramo && ramo->lineEdit());
        digitarTexto(ramo->lineEdit(), "Escoteiro");
        digitar(dialogo, "campoTipoAtividade", "Acampamento");
    };
    comDialogo("FormularioAtividadeEvento", abrirCadastro, [&](QDialog& dialogo) {
        preencher(dialogo, "Encontro do grupo");
        auto salvar = [&] { clicar(widget<QPushButton>(dialogo, "botaoSalvarAtividade")); };
        const auto aviso = mensagemDe(salvar, "Atividade recusada");
        QVERIFY(aviso.contains("Acampamento"));
        QVERIFY(aviso.contains("regra do Dirigente"));
        QVERIFY(dialogo.isVisible());
        QCOMPARE(repo.activityCount(), 0);

        digitar(dialogo, "campoTipoAtividade", "evento");
        QVERIFY(mensagemDe(salvar, "Atividade recusada").contains("evento"));
        QCOMPARE(repo.activityCount(), 0);
        digitar(dialogo, "campoTipoAtividade", "Evento");
        QVERIFY(mensagemDe(salvar, "Atividade cadastrada").contains("confirmada"));
    });
    QCOMPARE(repo.activityCount(), 1);
    QCOMPARE(QString::fromStdString(repo.activityAt(0).details().type()), QStringLiteral("Evento"));

    trocarSessao(1);
    QCOMPARE(regra->currentText(), QStringLiteral("Sem acampamento"));
    escolher(regra, regra->findText("Com acampamento"));
    trocarSessao(2);
    comDialogo("FormularioAtividadeEvento", abrirCadastro, [&](QDialog& dialogo) {
        preencher(dialogo, "Acampamento do grupo");
        auto salvar = [&] { clicar(widget<QPushButton>(dialogo, "botaoSalvarAtividade")); };
        QVERIFY(mensagemDe(salvar, "Atividade cadastrada").contains("confirmada"));
    });
    QCOMPARE(repo.activityCount(), 2);
    QCOMPARE(QString::fromStdString(repo.activityAt(1).details().type()), QStringLiteral("Acampamento"));
}

void AceitacaoGui::consultaAtividades_data()
{
    QTest::addColumn<bool>("periodoSemAtividadesDaSecao");
    QTest::newRow("CT01-filtra-e-abre-detalhes") << false;
    QTest::newRow("CT02-nao-mostra-outra-secao") << true;
}

void AceitacaoGui::consultaAtividades()
{
    QFETCH(bool, periodoSemAtividadesDaSecao);
    prepararAtividade(12, "Trilha confirmada", QDate(2026, 10, 3));
    prepararAtividade(13, "Trilha realizada", QDate(2026, 10, 4), 2, "Realizada");
    prepararAtividade(14, "Trilha cancelada", QDate(2026, 10, 5), 2, "Cancelada");
    prepararAtividade(15, "Evento de outra secao", QDate(2026, 11, 6), 3);
    const QString mes = periodoSemAtividadesDaSecao ? "11" : "10";
    filtrarData(pagina(), "filtroInicioAtividade", "01/" + mes + "/2026");
    filtrarData(pagina(), "filtroFimAtividade", (mes == "10" ? "31/" : "30/") + mes + "/2026");
    escolher(widget<QComboBox>(pagina(), "filtroSituacaoAtividade"), 1);

    auto* lista = widget<QListWidget>(pagina(), "listaAtividades");
    QVERIFY(lista);
    QCOMPARE(lista->count(), 1);
    if (periodoSemAtividadesDaSecao) {
        QCOMPARE(lista->item(0)->text(), QStringLiteral("Nenhuma atividade no período."));
        return;
    }
    QVERIFY(lista->item(0)->text().contains("Trilha confirmada"));
    const auto detalhes = mensagemDe([&] { abrirItem(lista, 0); }, QStringLiteral("Detalhes da atividade"));
    QVERIFY(detalhes.contains("03/10/2026 08:00"));
    QVERIFY(detalhes.contains("Local: Sede"));
    QVERIFY(detalhes.contains("Tipo: Evento"));
    QVERIFY(detalhes.contains("Ramo: Escoteiro"));
    QVERIFY(detalhes.contains("Levar cantil"));
}

void AceitacaoGui::registroPresenca_data()
{
    QTest::addColumn<bool>("repetido");
    QTest::newRow("CT01-presente-atraso-e-tempo") << false;
    QTest::newRow("CT02-repeticao-preserva-registro") << true;
}

void AceitacaoGui::registroPresenca()
{
    QFETCH(bool, repetido);
    prepararJovem(7, "Ana Souza");
    prepararJovem(8, "Beto Lima");
    prepararAtividade(12, "Trilha encerrada", QDate::currentDate().addDays(-1));
    if (repetido) prepararChamada(12, 8, "Presente");
    irPara(QStringLiteral("Registro de presença"));
    auto* lista = widget<QListWidget>(pagina(), "listaAtividadesChamada");

    comDialogo("RegistroPresenca", [&] { abrirItem(lista, 0); }, [&](QDialog& dialogo) {
        auto* tabela = widget<QTableWidget>(dialogo, "tabelaRegistroPresenca");
        QVERIFY(tabela);
        QCOMPARE(tabela->rowCount(), 2);
        for (int i = 0; i < tabela->rowCount(); ++i) {
            auto* escolha = qobject_cast<QComboBox*>(tabela->cellWidget(i, 1));
            QVERIFY(escolha);
            const QString situacao = tabela->item(i, 0)->text().contains("Ana") ? "Presente" :
                (repetido ? "Ausente" : "Atraso");
            escolher(escolha, escolha->findText(situacao));
        }

        const auto texto = mensagemDe([&] { clicar(widget<QPushButton>(dialogo, "botaoSalvarPresenca")); },
            repetido ? QStringLiteral("Chamada recusada") : QStringLiteral("Chamada"));
        if (repetido) {
            QVERIFY(texto.contains("Nenhuma marcação foi salva"));
            QVERIFY(dialogo.isVisible());
        } else {
            QVERIFY(texto.contains("Marcações salvas: 2"));
            QVERIFY(texto.contains(QRegularExpression(R"(feito [1-9]\d* min)")));
            QVERIFY(!dialogo.isVisible());
        }
    });

    irPara(QStringLiteral("Histórico de participação"));
    auto* tabela = widget<QTableWidget>(pagina(), "tabelaHistoricoParticipacao");
    QVERIFY(tabela);
    QCOMPARE(tabela->rowCount(), repetido ? 1 : 2);
    QStringList registros;
    for (int i = 0; i < tabela->rowCount(); ++i)
        registros << tabela->item(i, 2)->text() + " " + tabela->item(i, 3)->text();
    if (repetido) {
        QCOMPARE(registros, QStringList{"Beto Lima Presente"});
    } else {
        QVERIFY(registros.contains("Ana Souza Presente"));
        QVERIFY(registros.contains("Beto Lima Atraso"));
    }
}

void AceitacaoGui::historicoDoJovem_data()
{
    QTest::addColumn<bool>("privacidade");
    QTest::newRow("CT01-quatro-registros-e-75-por-cento") << false;
    QTest::newRow("CT02-jovem-nao-pode-consultar-outro") << true;
}

void AceitacaoGui::historicoDoJovem()
{
    QFETCH(bool, privacidade);
    prepararJovem(7, "Ana Souza");
    prepararJovem(8, "Beto Lima");
    for (int i = 0; i < 4; ++i) {
        prepararAtividade(12 + i, "Trilha", QDate(2026, 10, i + 1));
        prepararChamada(12 + i, 7, i == 3 ? "Ausente" : (i == 2 ? "Atraso" : "Presente"));
    }
    prepararAtividade(16, "Fora do periodo", QDate(2026, 11, 1));
    prepararChamada(16, 7, "Ausente");
    prepararChamada(12, 8, "Presente");

    trocarSessao(7);
    filtrarData(pagina(), "filtroInicioHistorico", "01/10/2026");
    filtrarData(pagina(), "filtroFimHistorico", "31/10/2026");
    auto* tabela = widget<QTableWidget>(pagina(), "tabelaHistoricoParticipacao");
    QVERIFY(tabela);
    if (privacidade) {
        auto* filtro = widget<QComboBox>(pagina(), "filtroIntegranteHistorico");
        QVERIFY(filtro);
        QCOMPARE(filtro->count(), 1);
        QCOMPARE(filtro->currentData().toInt(), 7);
        QVERIFY(!filtro->isEnabled());
        auto* secao = widget<QComboBox>(pagina(), "filtroSecaoHistorico");
        QVERIFY(secao && !secao->isEnabled());
        QCOMPARE(filtro->findData(8), -1);
        QTest::mouseClick(filtro, Qt::LeftButton);
        QCOMPARE(filtro->currentData().toInt(), 7);
    }
    QCOMPARE(tabela->rowCount(), 4);
    for (int i = 0; i < tabela->rowCount(); ++i)
        QCOMPARE(tabela->item(i, 2)->text(), QStringLiteral("Ana Souza"));
    auto* frequencia = widget<QLabel>(pagina(), "rotuloFrequenciaHistorico");
    QVERIFY(frequencia);
    QCOMPARE(frequencia->text(), QStringLiteral("Frequência: %1%").arg(QLocale().toString(75.0, 'f', 1)));
    if (!privacidade) {
        auto* calculo = widget<QComboBox>(*janela, "escolhaCalculoFrequencia");
        auto* tipos = widget<QComboBox>(*janela, "escolhaTiposAtividade");
        QVERIFY(calculo && tipos && !calculo->isVisible() && !tipos->isVisible());
        trocarSessao(1);
        QVERIFY(calculo->isVisible());
        escolher(calculo, 1);
        trocarSessao(7);
        filtrarData(pagina(), "filtroInicioHistorico", "01/10/2026");
        filtrarData(pagina(), "filtroFimHistorico", "31/10/2026");
        frequencia = widget<QLabel>(pagina(), "rotuloFrequenciaHistorico");
        QVERIFY(frequencia);
        QCOMPARE(frequencia->text(), QStringLiteral("Frequência: %1%").arg(QLocale().toString(62.5, 'f', 1)));
    }
}

void AceitacaoGui::alertasDoChefe_data()
{
    QTest::addColumn<int>("segundaConsulta");
    QTest::newRow("CT01-justificativa-pendente") << 0;
    QTest::newRow("CT02-nao-duplica") << 1;
    QTest::newRow("CT02-tratada-sai-da-lista") << 2;
}

void AceitacaoGui::alertasDoChefe()
{
    QFETCH(int, segundaConsulta);
    prepararJovem(7, "Ana Souza");
    prepararAtividade(12, "Trilha", QDate(2026, 10, 3));
    repo.addJustification(fabrica.createJustificativa(90, 7, 12, 2));
    prepararJovem(8, "Beto Lima", 3);
    prepararAtividade(13, "Outra trilha", QDate(2026, 10, 4), 3);
    repo.addJustification(fabrica.createJustificativa(91, 8, 13, 3));

    irPara("Alertas");
    auto* lista = widget<QListWidget>(pagina(), "listaAlertasJustificativas");
    QVERIFY(lista);
    QCOMPARE(lista->count(), 1);
    QVERIFY(lista->item(0)->text().contains("#90"));
    QVERIFY(lista->item(0)->text().contains("Ana Souza"));
    if (segundaConsulta == 0) return;

    irPara(QStringLiteral("Eventos e atividades"));
    // A tela desta versão consulta pendências. A análise vem pronta no cenário.
    if (segundaConsulta == 2) repo.justificationAt(0).setStatus("Aceita");
    irPara("Alertas");
    lista = widget<QListWidget>(pagina(), "listaAlertasJustificativas");
    QVERIFY(lista);
    QCOMPARE(lista->count(), 1);
    if (segundaConsulta == 2) {
        QCOMPARE(lista->item(0)->text(), QStringLiteral("Nenhuma justificativa pendente."));
    } else {
        QVERIFY(lista->item(0)->text().contains("#90"));
    }
}

void AceitacaoGui::envioDeJustificativa()
{
    prepararJovem(7, "Ana Souza");
    prepararAtividade(12, "Trilha", QDate(2026, 10, 3));
    prepararChamada(12, 7, "Ausente");

    trocarSessao(7);
    irPara("Justificar falta");
    auto* atividades = widget<QComboBox>(pagina(), "campoAtividade");
    QVERIFY(atividades);
    QCOMPARE(atividades->count(), 1);
    QVERIFY(atividades->currentText().contains("Trilha"));
    auto enviar = [&] { clicar(widget<QPushButton>(pagina(), "botaoEnviarJustificativa")); };
    QCOMPARE(mensagemDe(enviar, "Justificar falta"), QStringLiteral("Escreva o motivo da falta."));

    const QString motivo = "Tive uma consulta.";
    auto* campo = widget<QPlainTextEdit>(pagina(), "campoMotivo");
    QVERIFY(campo);
    campo->setFocus();
    QTest::keyClicks(campo, motivo);
    QCOMPARE(mensagemDe(enviar, "Justificar falta"),
             QStringLiteral("Justificativa enviada ao chefe da seção."));
    QCOMPARE(atividades->count(), 0);

    trocarSessao(2);
    irPara("Alertas");
    auto* lista = widget<QListWidget>(pagina(), "listaAlertasJustificativas");
    QVERIFY(lista);
    QCOMPARE(lista->count(), 1);
    const auto detalhes = mensagemDe([&] { abrirItem(lista, 0); }, "Justificativa");
    QVERIFY(detalhes.contains(motivo));
}

// Cada etapa roda com a inicialização de Tela.exe em um processo novo.
class EtapaPersistenciaGui : public QObject
{
    Q_OBJECT
public:
    explicit EtapaPersistenciaGui(bool cadastrar) : cadastrar_(cadastrar) {}
    ~EtapaPersistenciaGui() override = default;

private slots:
    void executar()
    {
        ListaEventosAtividades* janela = nullptr;
        for (QWidget* widget : QApplication::topLevelWidgets()) {
            if (auto* principal = qobject_cast<ListaEventosAtividades*>(widget))
                janela = principal;
        }
        QVERIFY(janela && janela->isVisible());
        selecionarSessao(*janela, 1);
        auto* lista = widget<QListWidget>(*janela, "listaUsuariosCadastrados");
        QVERIFY(lista && lista->isVisible());
        const QString nome = "Clara Persistencia";
        if (cadastrar_) {
            QVERIFY(lista->findItems(nome, Qt::MatchContains).isEmpty());
            comDialogo("CadastroGestaoUsuario", [&] {
                clicar(widget<QPushButton>(*janela, "botaoCadastrarUsuario"));
            }, [&](QDialog& dialogo) {
                preencherUsuario(dialogo, nome);
                const auto resposta = mensagemDe([&] {
                    clicar(widget<QPushButton>(dialogo, "botaoSalvarUsuario"));
                }, QStringLiteral("Usuário cadastrado"));
                QVERIFY(resposta.contains("ID"));
            });
        }
        const auto itens = lista->findItems(nome, Qt::MatchContains);
        QCOMPARE(itens.size(), 1);
        QVERIFY(itens.front()->text().contains(QStringLiteral("Clara Persistencia | Jovem | seção 2")));
    }

private:
    EtapaPersistenciaGui(const EtapaPersistenciaGui&) = delete;
    EtapaPersistenciaGui& operator=(const EtapaPersistenciaGui&) = delete;

    bool cadastrar_;
};

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    const auto args = app.arguments();
    if (args.size() == 4 && args[1] == "--persistencia") {
        if ((args[2] != "cadastrar" && args[2] != "consultar") || !QFileInfo(args[3]).isAbsolute())
            return 1;
        if (qEnvironmentVariable("AZIMUTE_ARQUIVO_BANCO") != args[3])
            return 1;
        EtapaPersistenciaGui etapa(args[2] == "cadastrar");
        QTimer::singleShot(0, &app, [&] {
            app.exit(QTest::qExec(&etapa, QStringList{"persistencia_gui"}));
        });
        return executarAzimute(app);
    }
    AceitacaoGui suite;
    return QTest::qExec(&suite, argc, argv);
}
#include "aceitacao_gui.moc"
