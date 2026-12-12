#define AZIMUTE_EXPORTAR_BANCO
#include "IFabricaBanco.h"

#include <QCoreApplication>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QUuid>
#include <QVariant>
#include <initializer_list>
#include <map>
#include <stdexcept>
#include <utility>

namespace {
[[noreturn]] void falhaSql(const QSqlError& erro) {
    throw std::runtime_error(erro.text().toStdString());
}

void executar(const QSqlDatabase& banco, const QString& sql) {
    QSqlQuery consulta(banco);
    if (!consulta.exec(sql)) falhaSql(consulta.lastError());
}

void gravar(const QSqlDatabase& banco, const QString& sql,
            std::initializer_list<QVariant> valores) {
    QSqlQuery consulta(banco);
    if (!consulta.prepare(sql)) falhaSql(consulta.lastError());
    for (const auto& valor : valores) consulta.addBindValue(valor);
    if (!consulta.exec()) falhaSql(consulta.lastError());
}

template<class LerLinha>
void ler(const QSqlDatabase& banco, const QString& sql, LerLinha lerLinha) {
    QSqlQuery consulta(banco);
    if (!consulta.exec(sql)) falhaSql(consulta.lastError());
    while (consulta.next()) lerLinha(consulta);
    if (consulta.lastError().isValid()) falhaSql(consulta.lastError());
}

template<class Operacao>
void emTransacao(QSqlDatabase banco, Operacao operacao) {
    if (!banco.transaction()) falhaSql(banco.lastError());
    try {
        operacao();
        if (!banco.commit()) falhaSql(banco.lastError());
    } catch (...) {
        banco.rollback();
        throw;
    }
}

QString textoSql(const std::string& valor) {
    return valor.empty() ? QStringLiteral("") : QString::fromStdString(valor);
}

std::string texto(const QSqlQuery& consulta, int coluna) {
    return consulta.value(coluna).toString().toStdString();
}

class BancoSqlite : public IBanco {
public:
    BancoSqlite() : conexao_(QUuid::createUuid().toString()) {
        try {
            auto banco = QSqlDatabase::addDatabase("QSQLITE", conexao_);
            banco.setDatabaseName(qEnvironmentVariable("AZIMUTE_ARQUIVO_BANCO",
                QCoreApplication::applicationDirPath() + "/azimute.db"));
            if (!banco.open()) falhaSql(banco.lastError());
            executar(banco, "PRAGMA foreign_keys = ON");

            emTransacao(banco, [&] {
                executar(banco, "CREATE TABLE IF NOT EXISTS usuarios ("
                    "id INTEGER PRIMARY KEY, nome TEXT NOT NULL, "
                    "ano_nascimento INTEGER NOT NULL, mes_nascimento INTEGER NOT NULL, "
                    "dia_nascimento INTEGER NOT NULL, vinculo TEXT NOT NULL, "
                    "papel TEXT NOT NULL, secao INTEGER NOT NULL)");
                executar(banco, "CREATE TABLE IF NOT EXISTS atividades ("
                    "id INTEGER PRIMARY KEY, titulo TEXT NOT NULL, ano INTEGER NOT NULL, "
                    "mes INTEGER NOT NULL, dia INTEGER NOT NULL, horario TEXT NOT NULL, "
                    "local TEXT NOT NULL, tipo TEXT NOT NULL, ramo TEXT NOT NULL, "
                    "descricao TEXT NOT NULL, secao INTEGER NOT NULL, situacao TEXT NOT NULL)");
                executar(banco, "CREATE TABLE IF NOT EXISTS atividade_integrantes ("
                    "atividade_id INTEGER NOT NULL REFERENCES atividades(id), "
                    "integrante_id INTEGER NOT NULL REFERENCES usuarios(id), "
                    "ordem INTEGER NOT NULL, PRIMARY KEY(atividade_id, ordem))");
                executar(banco, "CREATE TABLE IF NOT EXISTS participacoes ("
                    "atividade_id INTEGER NOT NULL REFERENCES atividades(id), "
                    "integrante_id INTEGER NOT NULL REFERENCES usuarios(id), "
                    "situacao TEXT NOT NULL, registrada_em INTEGER NOT NULL, "
                    "PRIMARY KEY(atividade_id, integrante_id))");
                executar(banco, "CREATE TABLE IF NOT EXISTS justificativas ("
                    "id INTEGER PRIMARY KEY, integrante_id INTEGER NOT NULL REFERENCES usuarios(id), "
                    "atividade_id INTEGER NOT NULL REFERENCES atividades(id), secao INTEGER NOT NULL, "
                    "estado TEXT NOT NULL, motivo TEXT NOT NULL)");
                executar(banco, "CREATE TABLE IF NOT EXISTS alertas ("
                    "destinatario_id INTEGER NOT NULL REFERENCES usuarios(id), "
                    "justificativa_id INTEGER NOT NULL REFERENCES justificativas(id), "
                    "PRIMARY KEY(destinatario_id, justificativa_id))");
            });
        } catch (...) {
            QSqlDatabase::removeDatabase(conexao_);
            throw;
        }
    }

    ~BancoSqlite() override {
        QSqlDatabase::removeDatabase(conexao_);
    }

    void salvarUsuario(int id, const std::string& nome, int ano, int mes, int dia,
                       const std::string& vinculo, const std::string& papel, int secao) override {
        gravar(QSqlDatabase::database(conexao_),
            "INSERT INTO usuarios (id, nome, ano_nascimento, mes_nascimento, dia_nascimento, "
            "vinculo, papel, secao) VALUES (?, ?, ?, ?, ?, ?, ?, ?)",
            {id, textoSql(nome), ano, mes, dia, textoSql(vinculo), textoSql(papel), secao});
    }

    void salvarAtividade(int id, const std::string& titulo, int ano, int mes, int dia,
                         const std::string& horario, const std::string& local, const std::string& tipo,
                         const std::string& ramo, const std::string& descricao, int secao,
                         const std::string& situacao, const std::vector<int>& integrantes) override {
        auto banco = QSqlDatabase::database(conexao_);
        emTransacao(banco, [&] {
            gravar(banco, "INSERT INTO atividades (id, titulo, ano, mes, dia, horario, local, tipo, "
                "ramo, descricao, secao, situacao) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)",
                {id, textoSql(titulo), ano, mes, dia, textoSql(horario), textoSql(local),
                 textoSql(tipo), textoSql(ramo), textoSql(descricao), secao, textoSql(situacao)});
            int ordem = 0;
            for (const int integrante : integrantes) {
                gravar(banco, "INSERT INTO atividade_integrantes (atividade_id, integrante_id, ordem) "
                              "VALUES (?, ?, ?)", {id, integrante, ordem++});
            }
        });
    }

    void salvarParticipacao(int atividade, int integrante, const std::string& situacao,
                            std::time_t registradaEm) override {
        gravar(QSqlDatabase::database(conexao_),
            "INSERT INTO participacoes (atividade_id, integrante_id, situacao, registrada_em) "
            "VALUES (?, ?, ?, ?)",
            {atividade, integrante, textoSql(situacao),
             QVariant::fromValue(static_cast<qlonglong>(registradaEm))});
    }

    void salvarLoteParticipacoes(const ILoteParticipacoes& lote) override {
        emTransacao(QSqlDatabase::database(conexao_), [&] { lote.transferirPara(*this); });
    }

    void salvarJustificativa(int id, int integrante, int atividade, int secao,
                             const std::string& estado, const std::string& motivo) override {
        gravar(QSqlDatabase::database(conexao_),
            "INSERT INTO justificativas (id, integrante_id, atividade_id, secao, estado, motivo) "
            "VALUES (?, ?, ?, ?, ?, ?)",
            {id, integrante, atividade, secao, textoSql(estado), textoSql(motivo)});
    }

    void salvarAlerta(int destinatario, int justificativa) override {
        gravar(QSqlDatabase::database(conexao_), "INSERT INTO alertas (destinatario_id, justificativa_id) "
                                                "VALUES (?, ?)", {destinatario, justificativa});
    }

    void atualizarEstadoJustificativa(int id, const std::string& estado) override {
        gravar(QSqlDatabase::database(conexao_), "UPDATE justificativas SET estado = ? WHERE id = ?",
            {textoSql(estado), id});
    }

    void carregar(IDestinoRegistros& destino) const override {
        auto banco = QSqlDatabase::database(conexao_);
        emTransacao(banco, [&] {
            ler(banco, "SELECT id, nome, ano_nascimento, mes_nascimento, dia_nascimento, "
                       "vinculo, papel, secao FROM usuarios ORDER BY id", [&](const QSqlQuery& q) {
                destino.salvarUsuario(q.value(0).toInt(), texto(q, 1), q.value(2).toInt(),
                    q.value(3).toInt(), q.value(4).toInt(), texto(q, 5), texto(q, 6), q.value(7).toInt());
            });

            std::map<int, std::vector<int>> inscritos;
            ler(banco, "SELECT atividade_id, integrante_id FROM atividade_integrantes "
                       "ORDER BY atividade_id, ordem", [&](const QSqlQuery& q) {
                inscritos[q.value(0).toInt()].push_back(q.value(1).toInt());
            });
            ler(banco, "SELECT id, titulo, ano, mes, dia, horario, local, tipo, ramo, descricao, "
                       "secao, situacao FROM atividades ORDER BY id", [&](const QSqlQuery& q) {
                const int id = q.value(0).toInt();
                destino.salvarAtividade(id, texto(q, 1), q.value(2).toInt(), q.value(3).toInt(),
                    q.value(4).toInt(), texto(q, 5), texto(q, 6), texto(q, 7), texto(q, 8),
                    texto(q, 9), q.value(10).toInt(), texto(q, 11), inscritos[id]);
            });

            ler(banco, "SELECT atividade_id, integrante_id, situacao, registrada_em "
                       "FROM participacoes ORDER BY rowid", [&](const QSqlQuery& q) {
                destino.salvarParticipacao(q.value(0).toInt(), q.value(1).toInt(),
                    texto(q, 2), static_cast<std::time_t>(q.value(3).toLongLong()));
            });
            ler(banco, "SELECT id, integrante_id, atividade_id, secao, estado, motivo "
                       "FROM justificativas ORDER BY id", [&](const QSqlQuery& q) {
                destino.salvarJustificativa(q.value(0).toInt(), q.value(1).toInt(),
                    q.value(2).toInt(), q.value(3).toInt(), texto(q, 4), texto(q, 5));
            });
            ler(banco, "SELECT destinatario_id, justificativa_id FROM alertas ORDER BY rowid",
                [&](const QSqlQuery& q) {
                    destino.salvarAlerta(q.value(0).toInt(), q.value(1).toInt());
                });
        });
    }

    void limpar() override {
        auto banco = QSqlDatabase::database(conexao_);
        emTransacao(banco, [&] {
            executar(banco, "DELETE FROM alertas");
            executar(banco, "DELETE FROM justificativas");
            executar(banco, "DELETE FROM participacoes");
            executar(banco, "DELETE FROM atividade_integrantes");
            executar(banco, "DELETE FROM atividades");
            executar(banco, "DELETE FROM usuarios");
        });
    }

private:
    BancoSqlite(const BancoSqlite&) = delete;
    BancoSqlite& operator=(const BancoSqlite&) = delete;
    const QString conexao_;
};

class FabricaBanco : public IFabricaBanco {
public:
    static IFabricaBanco& createFabrica() {
        static FabricaBanco fabrica;
        return fabrica;
    }

    ~FabricaBanco() override {
        liberarBancos();
    }

    IBanco& createBanco() override {
        IBanco* banco = new BancoSqlite();
        try {
            bancos_.push_back(banco);
        } catch (...) {
            delete banco;
            throw;
        }
        return *banco;
    }

    void liberarBancos() override {
        while (!bancos_.empty()) {
            delete bancos_.back();
            bancos_.pop_back();
        }
    }

private:
    FabricaBanco() = default;
    FabricaBanco(const FabricaBanco&) = delete;
    FabricaBanco& operator=(const FabricaBanco&) = delete;
    std::vector<IBanco*> bancos_;
};
}

IFabricaBanco& IFabricaBanco::createFabrica() {
    return FabricaBanco::createFabrica();
}

