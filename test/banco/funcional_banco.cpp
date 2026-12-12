#include "IFabricaBanco.h"

#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QTemporaryDir>
#include <iostream>
#include <stdexcept>
#include <tuple>
#include <utility>

namespace {
using std::string;
using std::tuple;
using std::vector;

void exigir(bool condicao, const char* mensagem) {
    if (!condicao) throw std::runtime_error(mensagem);
}

// Recebe os dados pela mesma interface de leitura oferecida a qualquer cliente.
struct Registros : IDestinoRegistros {
    Registros() = default;
    Registros(const Registros&) = default;
    Registros& operator=(const Registros&) = default;
    ~Registros() override = default;

    vector<tuple<int, string, int, int, int, string, string, int>> usuarios;
    vector<tuple<int, string, int, int, int, string, string, string, string, string,
                 int, string, vector<int>>> atividades;
    vector<tuple<int, int, string, std::time_t>> participacoes;
    vector<tuple<int, int, int, int, string, string>> justificativas;
    vector<std::pair<int, int>> alertas;

    void salvarUsuario(int id, const string& nome, int ano, int mes, int dia, const string& vinculo,
                       const string& papel, int secao) override {
        usuarios.emplace_back(id, nome, ano, mes, dia, vinculo, papel, secao);
    }
    void salvarAtividade(int id, const string& titulo, int ano, int mes, int dia, const string& horario,
                         const string& local, const string& tipo, const string& ramo, const string& descricao,
                         int secao, const string& situacao, const vector<int>& inscritos) override {
        atividades.emplace_back(id, titulo, ano, mes, dia, horario, local, tipo, ramo, descricao,
                                secao, situacao, inscritos);
    }
    void salvarParticipacao(int atividade, int integrante, const string& situacao,
                           std::time_t registradaEm) override {
        participacoes.emplace_back(atividade, integrante, situacao, registradaEm);
    }
    void salvarJustificativa(int id, int integrante, int atividade, int secao,
                             const string& estado, const string& motivo) override {
        justificativas.emplace_back(id, integrante, atividade, secao, estado, motivo);
    }
    void salvarAlerta(int destinatario, int justificativa) override {
        alertas.emplace_back(destinatario, justificativa);
    }
};

void conferirAposReabrir(IFabricaBanco& fabrica, const Registros& esperado) {
    fabrica.liberarBancos();
    Registros lido;
    fabrica.createBanco().carregar(lido);
    exigir(lido.usuarios == esperado.usuarios, "Usuários diferentes após reabrir");
    exigir(lido.atividades == esperado.atividades, "Atividades ou inscritos diferentes após reabrir");
    exigir(lido.participacoes == esperado.participacoes, "Participações diferentes após reabrir");
    exigir(lido.justificativas == esperado.justificativas, "Justificativas diferentes após reabrir");
    exigir(lido.alertas == esperado.alertas, "Alertas diferentes após reabrir");
}

void cadastrarGrupo(IDestinoRegistros& destino) {
    destino.salvarUsuario(12, "Luís d'Ávila", 2012, 5, 20, "UEL", "Jovem", 2);
    destino.salvarUsuario(17, "Bia Lima", 2013, 8, 9, "Grupo Norte", "Jovem", 2);
    destino.salvarAtividade(30, "Trilha", 2026, 10, 3, "08:15", "Sede", "Evento",
                            "Escoteiro", "Levar cantil", 2, "Confirmada", {17, 12});
}

class Chamada : public ILoteParticipacoes {
public:
    explicit Chamada(int segundoIntegrante) : segundo_(segundoIntegrante) {}
    Chamada(const Chamada&) = default;
    Chamada& operator=(const Chamada&) = default;
    ~Chamada() override = default;

    void transferirPara(IDestinoParticipacoes& destino) const override {
        destino.salvarParticipacao(30, 12, "Ausente", 1791015300);
        destino.salvarParticipacao(30, segundo_, "Atraso", 1791015900);
    }
private:
    int segundo_;
};

void persistencia(IFabricaBanco& fabrica) {
    IBanco& banco = fabrica.createBanco();
    cadastrarGrupo(banco);
    banco.salvarLoteParticipacoes(Chamada(17));
    banco.salvarJustificativa(45, 12, 30, 2, "Pendente", "Consulta médica");
    banco.salvarAlerta(17, 45);
    banco.atualizarEstadoJustificativa(45, "Analisada");

    Registros esperado;
    cadastrarGrupo(esperado);
    esperado.salvarParticipacao(30, 12, "Ausente", 1791015300);
    esperado.salvarParticipacao(30, 17, "Atraso", 1791015900);
    esperado.salvarJustificativa(45, 12, 30, 2, "Analisada", "Consulta médica");
    esperado.salvarAlerta(17, 45);
    conferirAposReabrir(fabrica, esperado);
}

void rollbackDaChamada(IFabricaBanco& fabrica) {
    IBanco& banco = fabrica.createBanco();
    cadastrarGrupo(banco);
    bool recusada = false;
    try {
        // A primeira presença é válida. A segunda referencia um usuário inexistente.
        banco.salvarLoteParticipacoes(Chamada(999));
    } catch (const std::runtime_error&) {
        recusada = true;
    }
    exigir(recusada, "Banco aceitou participante inexistente");
    Registros esperado;
    cadastrarGrupo(esperado);
    conferirAposReabrir(fabrica, esperado);
}

void limpeza(IFabricaBanco& fabrica) {
    IBanco& banco = fabrica.createBanco();
    cadastrarGrupo(banco);
    banco.salvarLoteParticipacoes(Chamada(17));
    banco.salvarJustificativa(45, 12, 30, 2, "Pendente", "Viagem");
    banco.salvarAlerta(17, 45);
    banco.limpar();
    conferirAposReabrir(fabrica, Registros{});
}

bool executar(const char* arquivo, const char* nome, void (*teste)(IFabricaBanco&)) {
    auto& fabrica = IFabricaBanco::createFabrica();
    bool passou = false;
    try {
        exigir(qputenv("AZIMUTE_ARQUIVO_BANCO", arquivo), "Falha ao selecionar o banco temporário");
        fabrica.createBanco();
        exigir(QFileInfo(arquivo).size() > 0, "Banco temporário ausente");
        fabrica.liberarBancos();
        teste(fabrica);
        std::cout << "[OK] " << nome << '\n';
        passou = true;
    } catch (const std::exception& erro) {
        std::cerr << "[FALHA] " << nome << " - " << erro.what() << '\n';
    }
    fabrica.liberarBancos();
    return passou;
}
}

int main(int argc, char* argv[]) {
    QCoreApplication app(argc, argv);
    const QString anterior = QDir::currentPath();
    QTemporaryDir pasta;
    if (!pasta.isValid() || !QDir::setCurrent(pasta.path())) {
        std::cerr << "Falha ao abrir a pasta temporária\n";
        return 1;
    }
    const bool gravacaoOk = executar("gravacao.db", "Gravacao e leitura apos reabrir", persistencia);
    const bool rollbackOk = executar("rollback.db", "Reversao integral de chamada invalida", rollbackDaChamada);
    const bool limpezaOk = executar("limpeza.db", "Limpeza das tabelas relacionadas", limpeza);
    if (!QDir::setCurrent(anterior)) return 1;
    return gravacaoOk && rollbackOk && limpezaOk ? 0 : 1;
}
