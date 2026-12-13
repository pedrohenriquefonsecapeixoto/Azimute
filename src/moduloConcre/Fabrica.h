#ifndef FABRICA_H
#define FABRICA_H
#include <string>
#include <vector>
#include "../../include/IFabrica.h"

/**
 * @brief Fábrica concreta: cria os objetos concretos do sistema e os entrega como interfaces.
 *
 * Cada objeto é criado com new e o ponteiro fica guardado num vector da fábrica. O destrutor dá delete em tudo,
 * começando pelos objetos que dependem de outros. Por isso as referências devolvidas valem enquanto a fábrica
 * existir. Não pode ser copiada, pois é dona dos objetos.
 */
class Fabrica : public IFabrica {
public:
    /** @brief Obtém a instância concreta usada pela fábrica pública. */
    static IFabrica& createFabrica();

    /** @brief Cria uma fábrica sem objetos. */
    Fabrica();
    /** @brief Destrói a fábrica e todos os objetos que ela criou. */
    virtual ~Fabrica();

    IData& createData(int ano, int mes, int dia) override;
    IDadosUsuario& createDadosUsuario() override;
    IDadosUsuario& createDadosUsuario(const std::string& nome, const IData& nascimento, const std::string& vinculo, const std::string& papel, int idSecao) override;
    IDadosAtividade& createDadosAtividade(const std::string& titulo, const IData& data, const std::string& horario, const std::string& local, const std::string& tipo, const std::string& ramo) override;
    IDadosAtividade& createDadosAtividade(const std::string& titulo, const IData& data, const std::string& horario, const std::string& local, const std::string& tipo, const std::string& ramo, const std::string& descricao) override;
    IUsuario& createUsuario() override;
    IUsuario& createUsuario(int id, const IDadosUsuario& dados) override;
    ISessao& createSessao(const IUsuario& usuario) override;
    IAtividade& createAtividade() override;
    IAtividade& createAtividade(int id, const IDadosAtividade& dados, int idSecao, const std::string& situacao) override;
    IParticipacao& createParticipacao(int idIntegrante, const std::string& situacao) override;
    IJustificativa& createJustificativa(int id, int idIntegrante, int idAtividade, int idSecao) override;
    IJustificativa& createJustificativa(int id, int idIntegrante, int idAtividade, int idSecao,
                                       const std::string& estado, const std::string& motivo = "") override;
    IAlerta& createAlerta(int idDestinatario, int idJustificativa) override;
    IFiltroAtividade& createFiltroAtividade(const IData& inicio, const IData& fim) override;
    IFiltroAtividade& createFiltroAtividade(const IData& inicio, const IData& fim, const std::string& situacao) override;
    IFiltroAtividade& createFiltroAtividade(const IData& inicio, const IData& fim, const std::string& situacao, int idSecao) override;
    IFiltroHistorico& createFiltroHistorico(const IData& inicio, const IData& fim) override;
    IFiltroHistorico& createFiltroHistorico(const IData& inicio, const IData& fim, int idIntegrante) override;
    IFiltroHistorico& createFiltroHistorico(const IData& inicio, const IData& fim, int idIntegrante, int idSecao) override;
    IFiltroAlerta& createFiltroAlerta() override;
    IColecao<IUsuario>& createColecaoUsuario() override;
    IColecao<IAtividade>& createColecaoAtividade() override;
    IColecao<IParticipacao>& createColecaoParticipacao() override;
    IColecao<IAlerta>& createColecaoAlerta() override;
    IIterador<IUsuario>& createIteradorUsuario(const IColecao<IUsuario>& colecao) override;
    IIterador<IAtividade>& createIteradorAtividade(const IColecao<IAtividade>& colecao) override;
    IIterador<IParticipacao>& createIteradorParticipacao(const IColecao<IParticipacao>& colecao) override;
    IIterador<IAlerta>& createIteradorAlerta(const IColecao<IAlerta>& colecao) override;
    IServicoUsuarios& createServicoUsuarios() override;
    IServicoAtividades& createServicoAtividades() override;
    IServicoPresenca& createServicoPresenca() override;
    IRepositorio& repositorio() override;

private:
    /** @brief Cópia proibida: a fábrica é dona dos objetos que criou. */
    Fabrica(const Fabrica&);
    Fabrica& operator=(const Fabrica&);

    std::vector<IData*> datas_;
    std::vector<IDadosUsuario*> dadosUsuarios_;
    std::vector<IDadosAtividade*> dadosAtividades_;
    std::vector<IUsuario*> usuarios_;
    std::vector<ISessao*> sessoes_;
    std::vector<IAtividade*> atividades_;
    std::vector<IParticipacao*> participacoes_;
    std::vector<IJustificativa*> justificativas_;
    std::vector<IAlerta*> alertas_;
    std::vector<IFiltroAtividade*> filtrosAtividade_;
    std::vector<IFiltroHistorico*> filtrosHistorico_;
    std::vector<IFiltroAlerta*> filtrosAlerta_;
    std::vector<IColecao<IUsuario>*> colecoesUsuario_;
    std::vector<IColecao<IAtividade>*> colecoesAtividade_;
    std::vector<IColecao<IParticipacao>*> colecoesParticipacao_;
    std::vector<IColecao<IAlerta>*> colecoesAlerta_;
    std::vector<IIterador<IUsuario>*> iteradoresUsuario_;
    std::vector<IIterador<IAtividade>*> iteradoresAtividade_;
    std::vector<IIterador<IParticipacao>*> iteradoresParticipacao_;
    std::vector<IIterador<IAlerta>*> iteradoresAlerta_;
    std::vector<IServicoUsuarios*> servicosUsuarios_;
    std::vector<IServicoAtividades*> servicosAtividades_;
    std::vector<IServicoPresenca*> servicosPresenca_;
};

#endif
