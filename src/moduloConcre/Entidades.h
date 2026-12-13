#ifndef ENTIDADES_H
#define ENTIDADES_H

#include <string>
#include <vector>
#include "Entrada.h"
#include "handleBodySemDebug.h"
#include "../../include/IAtividade.h"
#include "../../include/IParticipacao.h"
#include "../../include/IJustificativa.h"
#include "../../include/IAlerta.h"

using namespace std;

// Entidades guardadas no Repositorio.

/**
 * @brief Representa uma atividade ou evento de uma seção e os integrantes inscritos.
 */
class Atividade : public IAtividade {
public:
    /**
     * @brief Cria uma atividade com identificadores de atividade e seção iguais a zero.
     */
    Atividade();
    /**
     * @brief Cria uma atividade com os dados, a seção e a situação informados.
     * @param id Identificador da atividade.
     * @param dados Dados da atividade, como título, data, horário e local.
     * @param idSecao Identificador da seção.
     * @param situacao Situação atribuída à atividade, como Confirmada, Realizada ou Cancelada.
     */
    Atividade(int id, const IDadosAtividade& dados, int idSecao, const string& situacao);
    /**
     * @brief Cria uma cópia de outra atividade, incluindo seus integrantes.
     * @param outro Atividade cujos dados serão copiados.
     */
    Atividade(const Atividade& outro);
    /**
     * @brief Copia os dados e os integrantes de outra atividade para esta atividade.
     * @param outro Atividade cujos dados serão copiados.
     * @return Referência a esta Atividade após a atribuição.
     */
    Atividade& operator=(const Atividade& outro);

    /**
     * @brief Destrói a atividade e libera os recursos dos seus atributos.
     */
    virtual ~Atividade();

    /**
     * @brief Consulta o identificador da atividade.
     * @return Inteiro que identifica a atividade; 
     */
    int id() const override;

    /**
     * @brief Consulta os dados da atividade.
     * @return Referência constante ao objeto DadosAtividade armazenado nesta atividade.
     */
    const DadosAtividade& details() const override;

     /**
     * @brief Consulta a seção à qual a atividade pertence.
     * @return Inteiro com o identificador da seção.
     */
    int sectionId() const override;

    /**
     * @brief Consulta a situação da atividade.
     * @return String com a situação armazenada, como Confirmada, Realizada ou Cancelada.
     */
    string status() const override; // Confirmada, Realizada, Cancelada
    
    /**
     * @brief Consulta os identificadores dos integrantes inscritos na atividade.
     * @return Referência constante ao vetor de identificadores; o vetor estará vazio se não houver inscrições.
     */
    const vector<int>& members() const override; // ids dos integrantes cadastrados na atividade
    
    /**
     * @brief Adiciona um identificador à lista de integrantes da atividade.
     * @param idIntegrante Identificador do integrante a ser adicionado.
     * @throws bad_alloc Se faltar memória para ampliar a lista de integrantes.
     */
    void enroll(int idIntegrante) override;

    /**
     * @brief Copia o id, os dados, a seção, a situação e os integrantes de outra atividade para esta.
     * @param outro Atividade (interface) cujos dados serão copiados.
     * @throws bad_alloc Se faltar memória; nesse caso esta atividade não muda.
     */
    Atividade& operator=(const IAtividade& outro) override;

private:
    friend void unit_Atividade_operator_assign(void);   // teste unitario acessa o estado privado
    friend void unit_Atividade_members(void);   // teste unitario acessa o estado privado
    friend void unit_Atividade_enroll(void);   // teste unitario acessa o estado privado
    friend void unit_Atividade_operator_assign_interface(void);   // teste unitario acessa o estado privado
    int id_;
    DadosAtividade dados_;
    int idSecao_;
    string situacao_;
    vector<int> integrantes_;
};


/**
 * @brief Representa a presença, ausência ou atraso de um integrante em uma atividade.
 */
class Participacao : public IParticipacao {
public:

    /**
     * @brief Cria uma participação ainda sem atividade e sem horário de registro associados.
     * @param idIntegrante Identificador do integrante; zero por padrão.
     * @param situacao Situação informada, como Presente, Ausente ou Atraso; vazia por padrão.
     */
    explicit Participacao(int idIntegrante = 0, const string& situacao = "");
    
    /**
     * @brief Cria uma cópia de outra participação.
     * @param outro Participação cujos dados serão copiados.
     */
    Participacao(const Participacao& outro);

    /**
     * @brief Cria uma participação copiando os dados de qualquer IParticipacao.
     * @param outro Participação (interface) cujos dados serão copiados.
     */
    explicit Participacao(const IParticipacao& outro);


    /**
     * @brief Copia os dados de outra participação para esta participação.
     * @param outro Participação cujos dados serão copiados.
     * @return Referência a esta Participacao após a atribuição.
     */
    Participacao& operator=(const Participacao& outro);
    
    
    /**
     * @brief Destrói o objeto de participação.
     */
    virtual ~Participacao();
    
    
    /**
     * @brief Consulta o integrante ao qual a participação pertence.
     * @return Inteiro com o identificador do integrante.
     */
    int memberId() const override;
    
    
    /**
     * @brief Consulta a situação de participação do integrante.
     * @return String com a situação armazenada, como Presente, Ausente ou Atraso.
     */
    string status() const override; // Presente, Ausente, Atraso
    
    
    /**
     * @brief Consulta a atividade associada à participação.
     * @return Inteiro com o identificador da atividade; zero enquanto não houver associação.
     */
    int activityId() const override;
    
    
    /**
     * @brief Consulta o instante em que a participação foi registrada.
     * @return Valor time_t com o instante associado; zero enquanto o registro não tiver sido associado.
     */
    time_t recordedAt() const override;
    
    
    /**
     * @brief Associa a participação a uma atividade e a um instante de registro.
     * @param idAtividade Identificador da atividade.
     * @param quando Instante do registro, representado por time_t.
     */
    void attach(int idAtividade, time_t quando) override;

private:
    friend void unit_Participacao_operator_assign(void);   // teste unitario acessa o estado privado
    friend void unit_Participacao_activityId(void);   // teste unitario acessa o estado privado
    friend void unit_Participacao_recordedAt(void);   // teste unitario acessa o estado privado
    friend void unit_Participacao_attach(void);   // teste unitario acessa o estado privado
    int idAtividade_, idIntegrante_;
    string situacao_;
    time_t registradoEm_;
};

class IBanco;

/**
 * @brief Representa a justificativa de um integrante para uma atividade e seu estado de análise.
 */
class Justificativa : public IJustificativa {
public:
    /**
     * @brief Cria uma justificativa com os identificadores e o estado informados.
     * @param id Identificador da justificativa; zero por padrão.
     * @param idIntegrante Identificador do integrante; zero por padrão.
     * @param idAtividade Identificador da atividade; zero por padrão.
     * @param idSecao Identificador da seção; zero por padrão.
     * @param estado Estado da justificativa; Pendente por padrão.
     */
    explicit Justificativa(int id = 0, int idIntegrante = 0, int idAtividade = 0, int idSecao = 0,
                           const string& estado = "Pendente", const string& motivo = "");
        
    /**
     * @brief Cria uma cópia de outra justificativa.
     * @param outro Justificativa cujos dados serão copiados.
     */
    Justificativa(const Justificativa& outro);
    
    /**
     * @brief Cria uma cópia de outra justificativa.
     * @param outro Justificativa cujos dados serão copiados.
     */
    Justificativa& operator=(const Justificativa& outro);
    
    /**
     * @brief Destrói o objeto de justificativa.
     */
    virtual ~Justificativa();

     /**
     * @brief Consulta o identificador da justificativa.
     * @return Inteiro que identifica a justificativa.
     */
    int id() const override;

    /**
     * @brief Consulta o integrante que enviou a justificativa.
     * @return Inteiro com o identificador do integrante.
     */
    int memberId() const override;

    /**
     * @brief Consulta a atividade justificada.
     * @return Inteiro com o identificador da atividade.
     */
    int activityId() const override;

    /**
     * @brief Consulta a seção associada à justificativa.
     * @return Inteiro com o identificador da seção.
     */
    int sectionId() const override;

    /**
     * @brief Consulta o estado de análise da justificativa.
     * @return String com o estado armazenado, como Pendente, Aceita ou Recusada.
     */
    string status() const override; // Pendente, Aceita, Recusada
    
    /**
     * @brief Substitui o estado de análise da justificativa pelo valor informado.
     * @param estado Novo estado a ser armazenado, como Pendente, Aceita ou Recusada.
     */
    void setStatus(const string& estado) override;
    string reason() const override;
private:
    friend class Repositorio;
    friend void unit_Justificativa_setStatus(void);   // teste unitario acessa o estado privado
    int id_, idIntegrante_, idAtividade_, idSecao_;
    string estado_;
    string motivo_;
    IBanco* banco_ = nullptr;
};

/**
 * @brief Body (implementação) de Alerta no padrão Handle/Body do professor.
 * Guarda o estado; fica compartilhado entre as cópias do Handle e não é alterado
 * depois de criado (só init(), chamado pelo Handle logo depois de criá-lo).
 */
class AlertaBody : public Body {
public:
    AlertaBody();
    virtual ~AlertaBody();

    /** @brief Preenche o body recém-criado (usado só pelos construtores do Handle). */
    void init(int idDestinatario, int idJustificativa);

    int recipientId() const;
    int justificationId() const;

private:
    AlertaBody(const AlertaBody&) = delete;
    AlertaBody& operator=(const AlertaBody&) = delete;

    int idDest_, idJust_;
};

/**
 * @brief Relaciona um destinatário a uma justificativa para permitir a consulta de alertas pendentes.
 */
class Alerta : public IAlerta, public Handle<AlertaBody> {
public:
/**
     * @brief Cria um alerta com o destinatário e a justificativa informados.
     * @param idDestinatario Identificador do usuário que receberá o alerta; zero por padrão.
     * @param idJustificativa Identificador da justificativa associada; zero por padrão.
     */
    explicit Alerta(int idDestinatario = 0, int idJustificativa = 0);
    
    /**
     * @brief Cria uma cópia de outro alerta.
     * @param outro Alerta cujos dados serão copiados.
     */
    Alerta(const Alerta& outro);
    
    /**
     * @brief Copia os dados de outro alerta para este alerta.
     * @param outro Alerta cujos dados serão copiados.
     * @return Referência a este Alerta após a atribuição.
     */
    Alerta& operator=(const Alerta& outro);

    
    /**
     * @brief Destrói o objeto de alerta.
     */
    virtual ~Alerta();

    /**
     * @brief Consulta o destinatário do alerta.
     * @return Inteiro com o identificador do destinatário.
     */
    int recipientId() const override;
    /**
     * @brief Consulta a justificativa associada ao alerta.
     * @return Inteiro com o identificador da justificativa.
     */
    int justificationId() const override;
};

#endif
