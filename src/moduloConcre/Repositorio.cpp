#include "Repositorio.h"

Repositorio& Repositorio::instance() {
    static Repositorio unico;
    return unico;
}

Repositorio::~Repositorio() {}

void Repositorio::clear() {
    usuarios.clear();
    atividades.clear();
    participacoes.clear();
    justificativas.clear();
    alertas.clear();
    proximoId_ = 100;
}

int Repositorio::newId() { 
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
                                           justificativa.sectionId(), justificativa.status()));
}

int Repositorio::justificationCount() const {
    return (int)justificativas.size();
}

Justificativa& Repositorio::justificationAt(int indice) {
    return justificativas.at(indice);
}

void Repositorio::addAlert(const IAlerta& alerta) {
    alertas.push_back(Alerta(alerta.recipientId(), alerta.justificationId()));
}

int Repositorio::alertCount() const {
    return (int)alertas.size();
}

const Alerta& Repositorio::alertAt(int indice) const {
    return alertas.at(indice);
}

Repositorio::Repositorio() : proximoId_(100) {}
