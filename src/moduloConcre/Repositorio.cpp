#include "Repositorio.h"
#include "IBanco.h"
#include <algorithm>
#include <limits>
#include <stdexcept>

namespace {
class DadosCarregados : public IDestinoRegistros {
public:
    DadosCarregados() = default;
    DadosCarregados(const DadosCarregados&) = delete;
    DadosCarregados& operator=(const DadosCarregados&) = delete;
    virtual ~DadosCarregados() = default;

    void salvarUsuario(int id, const string& nome, int ano, int mes, int dia,
                       const string& vinculo, const string& papel, int secao) override {
        const DadosUsuario dados(nome, Data(ano, mes, dia), vinculo, papel, secao);
        usuarios.emplace_back(id, dados);
        maiorId = std::max(maiorId, id);
    }

    void salvarAtividade(int id, const string& titulo, int ano, int mes, int dia,
                         const string& horario, const string& local, const string& tipo,
                         const string& ramo, const string& descricao, int secao,
                         const string& situacao, const vector<int>& integrantes) override {
        const DadosAtividade dados(titulo, Data(ano, mes, dia), horario, local, tipo, ramo, descricao);
        atividades.emplace_back(id, dados, secao, situacao);
        for (const auto integrante : integrantes) atividades.back().enroll(integrante);
        maiorId = std::max(maiorId, id);
    }

    void salvarParticipacao(int atividade, int integrante, const string& situacao,
                            time_t registradaEm) override {
        participacoes.emplace_back(integrante, situacao);
        participacoes.back().attach(atividade, registradaEm);
    }

    void salvarJustificativa(int id, int integrante, int atividade, int secao,
                             const string& estado, const string& motivo) override {
        justificativas.emplace_back(id, integrante, atividade, secao, estado, motivo);
        maiorId = std::max(maiorId, id);
    }

    void salvarAlerta(int destinatario, int justificativa) override {
        alertas.emplace_back(destinatario, justificativa);
    }

    vector<Usuario> usuarios;
    vector<Atividade> atividades;
    vector<Participacao> participacoes;
    vector<Justificativa> justificativas;
    vector<Alerta> alertas;
    int maiorId = 99;
};

class LoteParticipacoes : public ILoteParticipacoes {
public:
    LoteParticipacoes(const vector<Participacao>& registros, size_t inicio)
        : registros_(registros), inicio_(inicio) {}
    LoteParticipacoes(const LoteParticipacoes&) = delete;
    LoteParticipacoes& operator=(const LoteParticipacoes&) = delete;
    virtual ~LoteParticipacoes() = default;

    void transferirPara(IDestinoParticipacoes& destino) const override {
        for (size_t i = inicio_; i < registros_.size(); ++i) {
            const auto& item = registros_[i];
            destino.salvarParticipacao(item.activityId(), item.memberId(), item.status(), item.recordedAt());
        }
    }

private:
    const vector<Participacao>& registros_;
    size_t inicio_;
};
}

Repositorio& Repositorio::instance() {
    static Repositorio unico;
    return unico;
}

Repositorio::~Repositorio() {}

void Repositorio::setBanco(IBanco& banco) {
    DadosCarregados dados;
    banco.carregar(dados);
    if (dados.maiorId == std::numeric_limits<int>::max()) {
        throw std::overflow_error("Limite de identificadores atingido.");
    }
    usuarios.swap(dados.usuarios);
    atividades.swap(dados.atividades);
    participacoes.swap(dados.participacoes);
    justificativas.swap(dados.justificativas);
    alertas.swap(dados.alertas);
    proximoId_ = std::max(proximoId_, dados.maiorId + 1);
    banco_ = &banco;
}

void Repositorio::clear() {
    if (banco_) banco_->limpar();
    usuarios.clear();
    atividades.clear();
    participacoes.clear();
    justificativas.clear();
    alertas.clear();
    proximoId_ = 100;
}

int Repositorio::newId() { 
    if (proximoId_ == std::numeric_limits<int>::max()) {
        throw std::overflow_error("Limite de identificadores atingido.");
    }
    return proximoId_++; 
}

const Usuario* Repositorio::findUser(int id) const {
    for (size_t indice = 0; indice < usuarios.size(); ++indice)
        if (usuarios[indice].id() == id) 
            return &usuarios[indice];
    return nullptr;
}

const Atividade* Repositorio::findActivity(int id) const {
    for (size_t indice = 0; indice < atividades.size(); ++indice)
        if (atividades[indice].id() == id) 
            return &atividades[indice];
    return nullptr;
}

const Justificativa* Repositorio::findJustification(int id) const {
    for (size_t indice = 0; indice < justificativas.size(); ++indice)
        if (justificativas[indice].id() == id) 
            return &justificativas[indice];
    return nullptr;
}

void Repositorio::addUser(const IUsuario& usuario) {
    Usuario copia;
    copia = usuario;
    usuarios.push_back(copia);
    if (!banco_) return;

    try {
        const auto& dados = copia.details();
        const auto& nascimento = dados.birth();
        banco_->salvarUsuario(
            copia.id(), dados.name(), nascimento.year(), nascimento.month(), nascimento.day(),
            dados.bond(), dados.role(), dados.sectionId()
        );
    } catch (...) {
        usuarios.pop_back();
        throw;
    }
}

int Repositorio::userCount() const {
    return (int)usuarios.size();
}

const Usuario& Repositorio::userAt(int indice) const {
    return usuarios.at(indice);
}

void Repositorio::addActivity(const IAtividade& atividade) {
    Atividade copia;
    copia = atividade;
    atividades.push_back(copia);
    if (!banco_) return;
    try {
        const auto& dados = copia.details();
        const auto& data = dados.date();
        banco_->salvarAtividade(
            copia.id(), dados.title(), data.year(), data.month(), data.day(),
            dados.startTime(), dados.place(), dados.type(), dados.branch(), dados.description(),
            copia.sectionId(), copia.status(), copia.members()
        );
    } catch (...) {
        atividades.pop_back();
        throw;
    }
}

int Repositorio::activityCount() const {
    return (int)atividades.size();
}

const Atividade& Repositorio::activityAt(int indice) const {
    return atividades.at(indice);
}

void Repositorio::addParticipation(const IColecao<IParticipacao>& lista) {
    auto completas = participacoes;
    for (int i = 0; i < lista.size(); ++i)
        completas.emplace_back(lista.at(i));

    if (banco_ && lista.size() > 0) {
        const LoteParticipacoes lote(completas, participacoes.size());
        banco_->salvarLoteParticipacoes(lote);
    }
    participacoes.swap(completas);
}

int Repositorio::participationCount() const {
    return (int)participacoes.size();
}

const Participacao& Repositorio::participationAt(int indice) const {
    return participacoes.at(indice);
}

void Repositorio::addJustification(const IJustificativa& justificativa) {
    justificativas.push_back(Justificativa(justificativa.id(), justificativa.memberId(), justificativa.activityId(),
                                           justificativa.sectionId(), justificativa.status(), justificativa.reason()));
    if (!banco_) return;
    try {
        const auto& copia = justificativas.back();
        banco_->salvarJustificativa(
            copia.id(), copia.memberId(), copia.activityId(), copia.sectionId(), copia.status(), copia.reason()
        );
    } catch (...) {
        justificativas.pop_back();
        throw;
    }
}

int Repositorio::justificationCount() const {
    return (int)justificativas.size();
}

Justificativa& Repositorio::justificationAt(int indice) {
    auto& justificativa = justificativas.at(indice);
    justificativa.banco_ = banco_;
    return justificativa;
}

void Repositorio::addAlert(const IAlerta& alerta) {
    alertas.push_back(Alerta(alerta.recipientId(), alerta.justificationId()));
    if (!banco_) return;
    try {
        const auto& copia = alertas.back();
        banco_->salvarAlerta(copia.recipientId(), copia.justificationId());
    } catch (...) {
        alertas.pop_back();
        throw;
    }
}

int Repositorio::alertCount() const {
    return (int)alertas.size();
}

const Alerta& Repositorio::alertAt(int indice) const {
    return alertas.at(indice);
}

Repositorio::Repositorio() : proximoId_(100) {}
