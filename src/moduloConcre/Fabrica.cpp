#include "Fabrica.h"
#include <vector>
#include "Usuario.h"
#include "Entidades.h"
#include "Entrada.h"
#include "Data.h"
#include "Colecao.h"
#include "Repositorio.h"
#include "ServicoUsuarios.h"
#include "ServicoAtividades.h"
#include "ServicoPresenca.h"

using namespace std;

namespace {
// Da delete em todos os ponteiros do vector, do ultimo para o primeiro.
template <class T>
void apagarTodos(std::vector<T*>& v) {
    while (!v.empty()) {
        delete v.back();
        v.pop_back();
    }
}
}

Fabrica::Fabrica() {}

IFabrica& Fabrica::createFabrica() {
    static Fabrica fabrica;
    return fabrica;
}

IFabrica& IFabrica::createFabrica() {
    return Fabrica::createFabrica();
}

// Apaga primeiro quem depende de outros objetos (servicos, iteradores, sessoes, colecoes...) e por ultimo os dados.
Fabrica::~Fabrica() {
    apagarTodos(servicosUsuarios_);
    apagarTodos(servicosAtividades_);
    apagarTodos(servicosPresenca_);
    apagarTodos(iteradoresUsuario_);
    apagarTodos(iteradoresAtividade_);
    apagarTodos(iteradoresParticipacao_);
    apagarTodos(iteradoresAlerta_);
    apagarTodos(sessoes_);
    apagarTodos(colecoesUsuario_);
    apagarTodos(colecoesAtividade_);
    apagarTodos(colecoesParticipacao_);
    apagarTodos(colecoesAlerta_);
    apagarTodos(alertas_);
    apagarTodos(justificativas_);
    apagarTodos(participacoes_);
    apagarTodos(atividades_);
    apagarTodos(usuarios_);
    apagarTodos(filtrosAtividade_);
    apagarTodos(filtrosHistorico_);
    apagarTodos(filtrosAlerta_);
    apagarTodos(dadosAtividades_);
    apagarTodos(dadosUsuarios_);
    apagarTodos(datas_);
}

IData& Fabrica::createData(int ano, int mes, int dia) {
    IData* novo = new Data(ano, mes, dia);
    datas_.push_back(novo);
    return *novo;
}

IDadosUsuario& Fabrica::createDadosUsuario() {
    IDadosUsuario* novo = new DadosUsuario();
    dadosUsuarios_.push_back(novo);
    return *novo;
}

IDadosUsuario& Fabrica::createDadosUsuario(const std::string& nome, const IData& nascimento, const std::string& vinculo, const std::string& papel, int idSecao) {
    IDadosUsuario* novo = new DadosUsuario(nome, nascimento, vinculo, papel, idSecao);
    dadosUsuarios_.push_back(novo);
    return *novo;
}

IDadosAtividade& Fabrica::createDadosAtividade(const std::string& titulo, const IData& data, const std::string& horario, const std::string& local, const std::string& tipo, const std::string& ramo) {
    IDadosAtividade* novo = new DadosAtividade(titulo, data, horario, local, tipo, ramo);
    dadosAtividades_.push_back(novo);
    return *novo;
}

IDadosAtividade& Fabrica::createDadosAtividade(const std::string& titulo, const IData& data, const std::string& horario, const std::string& local, const std::string& tipo, const std::string& ramo, const std::string& descricao) {
    IDadosAtividade* novo = new DadosAtividade(titulo, data, horario, local, tipo, ramo, descricao);
    dadosAtividades_.push_back(novo);
    return *novo;
}

IUsuario& Fabrica::createUsuario() {
    IUsuario* novo = new Usuario();
    usuarios_.push_back(novo);
    return *novo;
}

IUsuario& Fabrica::createUsuario(int id, const IDadosUsuario& dados) {
    IUsuario* novo = new Usuario(id, dados);
    usuarios_.push_back(novo);
    return *novo;
}

ISessao& Fabrica::createSessao(const IUsuario& usuario) {
    ISessao* novo = new Sessao(usuario);
    sessoes_.push_back(novo);
    return *novo;
}

IAtividade& Fabrica::createAtividade() {
    IAtividade* novo = new Atividade();
    atividades_.push_back(novo);
    return *novo;
}

IAtividade& Fabrica::createAtividade(int id, const IDadosAtividade& dados, int idSecao, const std::string& situacao) {
    IAtividade* novo = new Atividade(id, dados, idSecao, situacao);
    atividades_.push_back(novo);
    return *novo;
}

IParticipacao& Fabrica::createParticipacao(int idIntegrante, const std::string& situacao) {
    IParticipacao* novo = new Participacao(idIntegrante, situacao);
    participacoes_.push_back(novo);
    return *novo;
}

IJustificativa& Fabrica::createJustificativa(int id, int idIntegrante, int idAtividade, int idSecao) {
    IJustificativa* novo = new Justificativa(id, idIntegrante, idAtividade, idSecao);
    justificativas_.push_back(novo);
    return *novo;
}

IJustificativa& Fabrica::createJustificativa(int id, int idIntegrante, int idAtividade, int idSecao,
                                           const std::string& estado, const std::string& motivo) {
    IJustificativa* novo = new Justificativa(id, idIntegrante, idAtividade, idSecao, estado, motivo);
    justificativas_.push_back(novo);
    return *novo;
}

IAlerta& Fabrica::createAlerta(int idDestinatario, int idJustificativa) {
    IAlerta* novo = new Alerta(idDestinatario, idJustificativa);
    alertas_.push_back(novo);
    return *novo;
}

IFiltroAtividade& Fabrica::createFiltroAtividade(const IData& inicio, const IData& fim) {
    IFiltroAtividade* novo = new FiltroAtividade(inicio, fim);
    filtrosAtividade_.push_back(novo);
    return *novo;
}

IFiltroAtividade& Fabrica::createFiltroAtividade(const IData& inicio, const IData& fim, const std::string& situacao) {
    IFiltroAtividade* novo = new FiltroAtividade(inicio, fim, situacao);
    filtrosAtividade_.push_back(novo);
    return *novo;
}

IFiltroAtividade& Fabrica::createFiltroAtividade(const IData& inicio, const IData& fim, const std::string& situacao, int idSecao) {
    IFiltroAtividade* novo = new FiltroAtividade(inicio, fim, situacao, idSecao);
    filtrosAtividade_.push_back(novo);
    return *novo;
}

IFiltroHistorico& Fabrica::createFiltroHistorico(const IData& inicio, const IData& fim) {
    IFiltroHistorico* novo = new FiltroHistorico(inicio, fim);
    filtrosHistorico_.push_back(novo);
    return *novo;
}

IFiltroHistorico& Fabrica::createFiltroHistorico(const IData& inicio, const IData& fim, int idIntegrante) {
    IFiltroHistorico* novo = new FiltroHistorico(inicio, fim, idIntegrante);
    filtrosHistorico_.push_back(novo);
    return *novo;
}

IFiltroHistorico& Fabrica::createFiltroHistorico(const IData& inicio, const IData& fim, int idIntegrante, int idSecao) {
    IFiltroHistorico* novo = new FiltroHistorico(inicio, fim, idIntegrante, idSecao);
    filtrosHistorico_.push_back(novo);
    return *novo;
}

IFiltroAlerta& Fabrica::createFiltroAlerta() {
    IFiltroAlerta* novo = new FiltroAlerta();
    filtrosAlerta_.push_back(novo);
    return *novo;
}

IColecao<IUsuario>& Fabrica::createColecaoUsuario() {
    IColecao<IUsuario>* novo = new Colecao<IUsuario, Usuario>();
    colecoesUsuario_.push_back(novo);
    return *novo;
}

IColecao<IAtividade>& Fabrica::createColecaoAtividade() {
    IColecao<IAtividade>* novo = new Colecao<IAtividade, Atividade>();
    colecoesAtividade_.push_back(novo);
    return *novo;
}

IColecao<IParticipacao>& Fabrica::createColecaoParticipacao() {
    IColecao<IParticipacao>* novo = new Colecao<IParticipacao, Participacao>();
    colecoesParticipacao_.push_back(novo);
    return *novo;
}

IColecao<IAlerta>& Fabrica::createColecaoAlerta() {
    IColecao<IAlerta>* novo = new Colecao<IAlerta, Alerta>();
    colecoesAlerta_.push_back(novo);
    return *novo;
}

IIterador<IUsuario>& Fabrica::createIteradorUsuario(const IColecao<IUsuario>& colecao) {
    IIterador<IUsuario>* novo = new Iterador<IUsuario>(&colecao);
    iteradoresUsuario_.push_back(novo);
    return *novo;
}

IIterador<IAtividade>& Fabrica::createIteradorAtividade(const IColecao<IAtividade>& colecao) {
    IIterador<IAtividade>* novo = new Iterador<IAtividade>(&colecao);
    iteradoresAtividade_.push_back(novo);
    return *novo;
}

IIterador<IParticipacao>& Fabrica::createIteradorParticipacao(const IColecao<IParticipacao>& colecao) {
    IIterador<IParticipacao>* novo = new Iterador<IParticipacao>(&colecao);
    iteradoresParticipacao_.push_back(novo);
    return *novo;
}

IIterador<IAlerta>& Fabrica::createIteradorAlerta(const IColecao<IAlerta>& colecao) {
    IIterador<IAlerta>* novo = new Iterador<IAlerta>(&colecao);
    iteradoresAlerta_.push_back(novo);
    return *novo;
}

IServicoUsuarios& Fabrica::createServicoUsuarios() {
    IServicoUsuarios* novo = new ServicoUsuarios(repositorio());
    servicosUsuarios_.push_back(novo);
    return *novo;
}

IServicoAtividades& Fabrica::createServicoAtividades() {
    IServicoAtividades* novo = new ServicoAtividades(repositorio());
    servicosAtividades_.push_back(novo);
    return *novo;
}

IServicoPresenca& Fabrica::createServicoPresenca() {
    IServicoPresenca* novo = new ServicoPresenca(repositorio());
    servicosPresenca_.push_back(novo);
    return *novo;
}

IRepositorio& Fabrica::repositorio() {
    return Repositorio::instance();
}
