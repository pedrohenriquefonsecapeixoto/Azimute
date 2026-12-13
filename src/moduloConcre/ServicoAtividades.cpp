#include "ServicoAtividades.h"
#include <algorithm>
#include "../../include/IRegra.h"
#include "Colecao.h"
#include "Entidades.h"
#include "Usuario.h"

ServicoAtividades::ServicoAtividades(IRepositorio& repo) : repositorio(repo) {}
ServicoAtividades::~ServicoAtividades(){}

bool ServicoAtividades::registrar(const IDadosAtividade& dados, IAtividade& atividade, int idSessao) {
    const ISessao* sessao = session(idSessao);
    if (!sessao) 
        return false;
    const IUsuario& eu = sessao->user();
    if (eu.role() != "Chefe Escotista") 
        return false;
    if (dados.title().empty() || !dados.date().valid() || !dados.validStartTime() ||dados.place().empty() || dados.type().empty() || dados.branch().empty()) 
        return false;
    for (const auto* regra : regras_)
        if (!regra->allows(dados)) return false;
    Atividade nova(repositorio.newId(), dados, eu.sectionId(), "Confirmada");

    // Cadastra na atividade todos os integrantes da secao do Chefe (menos os Chefes).
    for (int indice = 0; indice < repositorio.userCount(); ++indice) {
        const IUsuario& usuario = repositorio.userAt(indice);
        if (usuario.role() == "Jovem" && usuario.sectionId() == eu.sectionId())
            nova.enroll(usuario.id());
    }
    repositorio.addActivity(nova);
    atividade = nova;
    return true;
}


void ServicoAtividades::add(const IRegra<IDadosAtividade>& regra) { 
    regras_.push_back(&regra); 
}


bool ServicoAtividades::substituirRegra(const IRegra<IDadosAtividade>& anterior,
                                        const IRegra<IDadosAtividade>& nova) {
    auto posicao = std::find(regras_.begin(), regras_.end(), &anterior);
    if (posicao == regras_.end()) return false;
    *posicao = &nova;
    return true;
}

bool ServicoAtividades::query(const IFiltroAtividade& filtro, IColecao<IAtividade>& resultado, int idSessao) {
    return queryInto(filtro, resultado, idSessao);
}

bool ServicoAtividades::queryInto(const IFiltroAtividade& filtro, IColecao<IAtividade>& resultado, int idSessao) {
    const ISessao* sessao = session(idSessao);
    if (!sessao) 
        return false;
    const IUsuario& eu = sessao->user();
    if (eu.role() != "Chefe Escotista") 
        return false;
    if (filtro.sectionId() != 0 && filtro.sectionId() != eu.sectionId()) 
        return false;
    for (int indice = 0; indice < repositorio.activityCount(); ++indice) {
        const IAtividade& atividade = repositorio.activityAt(indice);
        const IData& data = atividade.details().date();
        if (atividade.sectionId() != eu.sectionId()) 
            continue;
        if (!(filtro.start().lessOrEqual(data) && data.lessOrEqual(filtro.end()))) 
            continue;
        if (!filtro.status().empty() && atividade.status() != filtro.status()) 
            continue;
        resultado.add(atividade);
    }
    return true;
}

