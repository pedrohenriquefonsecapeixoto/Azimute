#include "Servico.h"
#include "Usuario.h"

Servico::Servico(){}

Servico::~Servico(){}

int Servico::add(const ISessao& sessao) {
    for (size_t indice = 0; indice < sessoes_.size(); ++indice)
        if (sessoes_[indice] == &sessao) 
            return (int)indice;
    sessoes_.push_back(&sessao);
    return (int)sessoes_.size() - 1;
}

bool Servico::remove(int idSessao) {
    if (!session(idSessao)) 
        return false;
    sessoes_[idSessao] = nullptr;
    return true;
}

const ISessao* Servico::session(int idSessao) const {
    if (idSessao < 0 || idSessao >= (int)sessoes_.size()) 
        return nullptr;
    return sessoes_[idSessao];
}
