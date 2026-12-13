#include "ServicoUsuarios.h"
#include "../../include/IRegra.h"
#include "Entidades.h"
#include "Usuario.h"

using namespace std;

ServicoUsuarios::ServicoUsuarios(IRepositorio& repo) : repositorio(repo) {}

ServicoUsuarios::~ServicoUsuarios(){}

bool ServicoUsuarios::registrar(const IDadosUsuario& dados, IUsuario& usuario, int idSessao) {
    const ISessao* sessao = session(idSessao);
    if (!sessao) 
        return false;
    if (sessao->user().role() != "Dirigente da UEL") 
        return false;
    if (dados.name().empty() || !dados.birth().valid() || dados.bond().empty()) 
        return false;
    if (dados.role() != "Jovem" && dados.role() != "Chefe Escotista" && dados.role() != "Dirigente da UEL") 
        return false;
    for (int indice = 0; indice < repositorio.userCount(); ++indice) {
        const IDadosUsuario& existente = repositorio.userAt(indice).details();
        if (existente.name() == dados.name() && existente.birth().equals(dados.birth())) 
            return false;
    }
    for (const auto* regra : regras_)
        if (!regra->allows(dados)) return false;
    Usuario novo(repositorio.newId(), dados);
    repositorio.addUser(novo);
    usuario = novo;
    return true;
}

void ServicoUsuarios::add(const IRegra<IDadosUsuario>& regra) { 
    regras_.push_back(&regra); 
}
