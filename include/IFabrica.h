#ifndef IFABRICA_H
#define IFABRICA_H
#include <string>
#include "IData.h"
#include "IDadosUsuario.h"
#include "IDadosAtividade.h"
#include "IUsuario.h"
#include "ISessao.h"
#include "IAtividade.h"
#include "IParticipacao.h"
#include "IJustificativa.h"
#include "IAlerta.h"
#include "IFiltroAtividade.h"
#include "IFiltroHistorico.h"
#include "IFiltroAlerta.h"
#include "IColecao.h"
#include "IIterador.h"
#include "IRepositorio.h"
#include "IServicoUsuarios.h"
#include "IServicoAtividades.h"
#include "IServicoPresenca.h"
#include "ICalculoFrequencia.h"

/**
 * @brief Fábrica abstrata (padrão Abstract Factory) que cria todos os objetos do sistema sem revelar as classes concretas.
 *
 * Quem usa a fábrica só conhece interfaces. Todo objeto criado pertence à fábrica: o chamador recebe uma
 * referência, nunca destrói o objeto, e a referência vale enquanto a fábrica existir.
 * Os objetos que guardam ponteiros ou referências para outros (Sessao, Iterador, serviços) só podem ser
 * usados enquanto aquilo a que se referem também existir.
 */
class IFabrica {
public:
    /** @brief Obtém a fábrica concreta por meio deste contrato, sem expor sua classe ao cliente. */
    static IFabrica& createFabrica();

    /** @brief Permite destruir uma fábrica derivada pelo tipo base. */
    virtual ~IFabrica() {}

    // ----- Dados -----
    /** @brief Cria uma data. @param ano Ano. @param mes Mês. @param dia Dia. @return Data criada (não é validada). @throw std::bad_alloc Se faltar memória. */
    virtual IData& createData(int ano, int mes, int dia) = 0;

    /** @brief Cria dados de usuário vazios. @return Dados criados. @throw std::bad_alloc Se faltar memória. */
    virtual IDadosUsuario& createDadosUsuario() = 0;
    /**
     * @brief Cria dados cadastrais de um usuário.
     * @param nome Nome. @param nascimento Data de nascimento (copiada). @param vinculo Vínculo com a UEL.
     * @param papel Papel do usuário. @param idSecao Seção do usuário.
     * @return Dados criados. @throw std::bad_alloc Se faltar memória.
     */
    virtual IDadosUsuario& createDadosUsuario(const std::string& nome, const IData& nascimento, const std::string& vinculo,
                                              const std::string& papel, int idSecao) = 0;

    /**
     * @brief Cria dados de uma atividade sem descrição.
     * @param titulo Título. @param data Data (copiada). @param horario Horário HH:MM. @param local Local.
     * @param tipo Tipo. @param ramo Ramo.
     * @return Dados criados. @throw std::bad_alloc Se faltar memória.
     */
    virtual IDadosAtividade& createDadosAtividade(const std::string& titulo, const IData& data, const std::string& horario,
                                                  const std::string& local, const std::string& tipo, const std::string& ramo) = 0;
    /**
     * @brief Cria dados de uma atividade com descrição.
     * @param titulo Título. @param data Data (copiada). @param horario Horário HH:MM. @param local Local.
     * @param tipo Tipo. @param ramo Ramo. @param descricao Descrição.
     * @return Dados criados. @throw std::bad_alloc Se faltar memória.
     */
    virtual IDadosAtividade& createDadosAtividade(const std::string& titulo, const IData& data, const std::string& horario,
                                                  const std::string& local, const std::string& tipo, const std::string& ramo,
                                                  const std::string& descricao) = 0;

    // ----- Entidades -----
    /** @brief Cria um usuário vazio (id 0). @return Usuário criado. @throw std::bad_alloc Se faltar memória. */
    virtual IUsuario& createUsuario() = 0;
    /** @brief Cria um usuário. @param id Identificador. @param dados Dados cadastrais (copiados). @return Usuário criado. @throw std::bad_alloc Se faltar memória. */
    virtual IUsuario& createUsuario(int id, const IDadosUsuario& dados) = 0;

    /** @brief Cria uma sessão que aponta para o usuário (sem copiá-lo). @param usuario Usuário logado; deve continuar existindo. @return Sessão criada. @throw std::bad_alloc Se faltar memória. */
    virtual ISessao& createSessao(const IUsuario& usuario) = 0;

    /** @brief Cria uma atividade vazia. @return Atividade criada. @throw std::bad_alloc Se faltar memória. */
    virtual IAtividade& createAtividade() = 0;
    /**
     * @brief Cria uma atividade.
     * @param id Identificador. @param dados Dados (copiados). @param idSecao Seção. @param situacao Situação (ex.: "Confirmada").
     * @return Atividade criada. @throw std::bad_alloc Se faltar memória.
     */
    virtual IAtividade& createAtividade(int id, const IDadosAtividade& dados, int idSecao, const std::string& situacao) = 0;

    /** @brief Cria uma participação ainda não associada a atividade. @param idIntegrante Integrante. @param situacao Presente, Ausente ou Atraso. @return Participação criada. @throw std::bad_alloc Se faltar memória. */
    virtual IParticipacao& createParticipacao(int idIntegrante, const std::string& situacao) = 0;

    /** @brief Cria uma justificativa Pendente. @param id Identificador. @param idIntegrante Integrante. @param idAtividade Atividade. @param idSecao Seção. @return Justificativa criada. @throw std::bad_alloc Se faltar memória. */
    virtual IJustificativa& createJustificativa(int id, int idIntegrante, int idAtividade, int idSecao) = 0;
    /** @brief Cria uma justificativa com estado. @param id Identificador. @param idIntegrante Integrante. @param idAtividade Atividade. @param idSecao Seção. @param estado Pendente, Aceita ou Recusada. @return Justificativa criada. @throw std::bad_alloc Se faltar memória. */
    virtual IJustificativa& createJustificativa(int id, int idIntegrante, int idAtividade, int idSecao,
                                               const std::string& estado, const std::string& motivo = "") = 0;

    /** @brief Cria um alerta. @param idDestinatario Usuário que recebe. @param idJustificativa Justificativa associada. @return Alerta criado. @throw std::bad_alloc Se faltar memória. */
    virtual IAlerta& createAlerta(int idDestinatario, int idJustificativa) = 0;

    // ----- Filtros -----
    /** @brief Cria filtro de atividades por período. @param inicio Data inicial (copiada). @param fim Data final (copiada). @return Filtro criado. @throw std::bad_alloc Se faltar memória. */
    virtual IFiltroAtividade& createFiltroAtividade(const IData& inicio, const IData& fim) = 0;
    /** @brief Cria filtro de atividades por período e situação. @param inicio Data inicial. @param fim Data final. @param situacao Situação buscada. @return Filtro criado. @throw std::bad_alloc Se faltar memória. */
    virtual IFiltroAtividade& createFiltroAtividade(const IData& inicio, const IData& fim, const std::string& situacao) = 0;
    /** @brief Cria filtro de atividades completo. @param inicio Data inicial. @param fim Data final. @param situacao Situação buscada. @param idSecao Seção buscada. @return Filtro criado. @throw std::bad_alloc Se faltar memória. */
    virtual IFiltroAtividade& createFiltroAtividade(const IData& inicio, const IData& fim, const std::string& situacao, int idSecao) = 0;

    /** @brief Cria filtro de histórico por período. @param inicio Data inicial. @param fim Data final. @return Filtro criado. @throw std::bad_alloc Se faltar memória. */
    virtual IFiltroHistorico& createFiltroHistorico(const IData& inicio, const IData& fim) = 0;
    /** @brief Cria filtro de histórico por período e integrante. @param inicio Data inicial. @param fim Data final. @param idIntegrante Integrante buscado. @return Filtro criado. @throw std::bad_alloc Se faltar memória. */
    virtual IFiltroHistorico& createFiltroHistorico(const IData& inicio, const IData& fim, int idIntegrante) = 0;
    /** @brief Cria filtro de histórico completo. @param inicio Data inicial. @param fim Data final. @param idIntegrante Integrante buscado. @param idSecao Seção buscada. @return Filtro criado. @throw std::bad_alloc Se faltar memória. */
    virtual IFiltroHistorico& createFiltroHistorico(const IData& inicio, const IData& fim, int idIntegrante, int idSecao) = 0;

    /** @brief Cria um filtro de alertas. @return Filtro criado. @throw std::bad_alloc Se faltar memória. */
    virtual IFiltroAlerta& createFiltroAlerta() = 0;

    // ----- Coleções e iteradores -----
    /** @brief Cria uma coleção vazia de usuários (guarda cópias). @return Coleção criada. @throw std::bad_alloc Se faltar memória. */
    virtual IColecao<IUsuario>& createColecaoUsuario() = 0;
    /** @brief Cria uma coleção vazia de atividades (guarda cópias). @return Coleção criada. @throw std::bad_alloc Se faltar memória. */
    virtual IColecao<IAtividade>& createColecaoAtividade() = 0;
    /** @brief Cria uma coleção vazia de participações (guarda cópias). @return Coleção criada. @throw std::bad_alloc Se faltar memória. */
    virtual IColecao<IParticipacao>& createColecaoParticipacao() = 0;
    /** @brief Cria uma coleção vazia de alertas (guarda cópias). @return Coleção criada. @throw std::bad_alloc Se faltar memória. */
    virtual IColecao<IAlerta>& createColecaoAlerta() = 0;

    /** @brief Cria um iterador no início da coleção. @param colecao Coleção percorrida; deve continuar existindo. @return Iterador criado. @throw std::bad_alloc Se faltar memória. */
    virtual IIterador<IUsuario>& createIteradorUsuario(const IColecao<IUsuario>& colecao) = 0;
    /** @brief Cria um iterador no início da coleção. @param colecao Coleção percorrida; deve continuar existindo. @return Iterador criado. @throw std::bad_alloc Se faltar memória. */
    virtual IIterador<IAtividade>& createIteradorAtividade(const IColecao<IAtividade>& colecao) = 0;
    /** @brief Cria um iterador no início da coleção. @param colecao Coleção percorrida; deve continuar existindo. @return Iterador criado. @throw std::bad_alloc Se faltar memória. */
    virtual IIterador<IParticipacao>& createIteradorParticipacao(const IColecao<IParticipacao>& colecao) = 0;
    /** @brief Cria um iterador no início da coleção. @param colecao Coleção percorrida; deve continuar existindo. @return Iterador criado. @throw std::bad_alloc Se faltar memória. */
    virtual IIterador<IAlerta>& createIteradorAlerta(const IColecao<IAlerta>& colecao) = 0;

    // ----- Repositório e serviços -----
    /** @brief Fornece o repositório do sistema (instância única, que não pertence à fábrica). @return Repositório. */
    virtual IRepositorio& repositorio() = 0;
    /** @brief Cria o serviço de usuários, ligado ao repositório da fábrica (repositorio()). @return Serviço criado; deve ser usado só enquanto o repositório existir. @throw std::bad_alloc Se faltar memória. */
    virtual IServicoUsuarios& createServicoUsuarios() = 0;
    /** @brief Cria o serviço de atividades, ligado ao repositório da fábrica (repositorio()). @return Serviço criado; deve ser usado só enquanto o repositório existir. @throw std::bad_alloc Se faltar memória. */
    virtual IServicoAtividades& createServicoAtividades() = 0;
    /** @brief Cria o serviço com o cálculo de frequência padrão. A aplicação pode trocá-lo com setCalculo(). @throw std::bad_alloc Se faltar memória. */
    virtual IServicoPresenca& createServicoPresenca() = 0;

};

#endif
