#ifndef SERVICOATIVIDADES_H
#define SERVICOATIVIDADES_H
#include "Servico.h"
#include "../../include/IRepositorio.h"
#include <vector>
#include "../../include/IServicoAtividades.h"

class DadosAtividade;
class Atividade;
class FiltroAtividade;

using namespace std;


/**
 * @brief Servico de atividades escoteiras.
 *
 * Permite que Chefes Escotistas registrem atividades para a sua secao e
 * consultem as atividades ja cadastradas. As atividades so sao aceitas se
 * passarem em todas as Regra adicionadas ao servico.
 */
class ServicoAtividades : public Servico, public IServicoAtividades {
public:
    using Servico::add; // permite adicionar sessoes e regras no mesmo servico

    /** @brief Cria o servico sem nenhuma regra registrada. */
    explicit ServicoAtividades(IRepositorio& repositorio);

    /** @brief Destrutor. */
    virtual ~ServicoAtividades();

    /**
     * @brief Registra uma nova atividade para a secao do Chefe logado.
     * A atividade nasce "Confirmada" e todos os jovens da secao do Chefe sao inscritos nela.
     * @param dados Dados da atividade (titulo, data, horario, local, tipo e ramo sao obrigatorios).
     * @param atividade Parametro de saida que recebe a atividade criada; so e alterado em caso de sucesso.
     * @param idSessao Identificador da sessao de quem esta registrando (deve ser Chefe Escotista).
     * @return true se a atividade foi registrada; false se a sessao e invalida, o usuario nao e
     *         Chefe Escotista, os dados sao invalidos ou alguma regra nao permitiu.
     */    
    bool registrar(const IDadosAtividade& dados, IAtividade& atividade, int idSessao) override;

    /**
     * @brief Consulta as atividades da secao do Chefe logado.
     * @param filtro Criterios de busca (periodo, situacao e secao).
     * @param resultado Colecao (de quem chama) que recebe as atividades encontradas.
     * @param idSessao Identificador da sessao de quem esta consultando (deve ser Chefe Escotista).
     * @return true se a consulta foi permitida (mesmo sem resultados); false se a sessao e invalida,
     *         o usuario nao e Chefe Escotista ou o filtro pede outra secao (resultado fica como estava).
     */
    bool query(const IFiltroAtividade& filtro, IColecao<IAtividade>& resultado, int idSessao) override;


    /**
     * @brief Adiciona uma regra de validacao para o registro de atividades.
     * @param regra Regra a ser aplicada em registrar().
     */    
    void add(const IRegra<IDadosAtividade>& regra) override;
    bool substituirRegra(const IRegra<IDadosAtividade>& anterior,
                         const IRegra<IDadosAtividade>& nova) override;
private:
    IRepositorio& repositorio;
    bool queryInto(const IFiltroAtividade& filtro, IColecao<IAtividade>& resultado, int idSessao);

    /** @brief Copia proibida. */
    ServicoAtividades(const ServicoAtividades&);

    /**
     * @brief Atribuicao proibida.
     * @param outro ServicoAtividades que seria atribuido.
     * @return Referencia para o proprio objeto.
     */    
    ServicoAtividades& operator=(const ServicoAtividades&);
    vector<const IRegra<IDadosAtividade>*> regras_;
};
#endif 
