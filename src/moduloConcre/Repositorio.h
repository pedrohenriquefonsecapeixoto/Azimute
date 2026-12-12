#ifndef REPOSITORIO_H
#define REPOSITORIO_H
#include <vector>
#include "Usuario.h"
#include "Entidades.h"
#include "../../include/IRepositorio.h"
using namespace std;

/**
 * @brief Armazena em memória os dados do sistema em uma única instância compartilhada.
 * Implementa IRepositorio. Os vetores abaixo continuam públicos só para as classes concretas
 * (serviços e testes); quem usa pela interface acessa pelos métodos de IRepositorio.
 */
class Repositorio : public IRepositorio {
public:

    /**
     * @brief Obtém a única instância do repositório, criando-a no primeiro acesso.
     * @return Referência à instância compartilhada de Repositorio.
     */
    static Repositorio& instance();

    /**
     * @brief Destrói o repositório e libera os recursos das suas coleções.
     */
    virtual ~Repositorio();

    void setBanco(IBanco& banco) override;

    /**
     * @brief Remove todos os usuários, atividades, participações, justificativas e alertas e reinicia o próximo identificador em 100.
     */
    void clear() override;

    /**
     * @brief Fornece o próximo identificador e avança a sequência de identificadores.
     * @return Inteiro com o identificador gerado, começando em 100 após a criação ou limpeza do repositório.
     */
    int newId() override; 

    /**
     * @brief Busca um usuário pelo identificador.
     * @param id Identificador do usuário procurado.
     * @return Ponteiro constante para o Usuario encontrado ou nullptr se ele não existir.
     */
    const Usuario* findUser(int id) const override;

    /**
     * @brief Busca uma atividade pelo identificador.
     * @param id Identificador da atividade procurada.
     * @return Ponteiro constante para a Atividade encontrada ou nullptr se ela não existir.
     */
    const Atividade* findActivity(int id) const override;

    /**
     * @brief Busca uma justificativa pelo identificador.
     * @param id Identificador da justificativa procurada.
     * @return Ponteiro constante para a Justificativa encontrada ou nullptr se ela não existir.
     */
    const Justificativa* findJustification(int id) const override;

    /** @brief Guarda uma cópia do usuário. @param usuario Usuário a guardar. @throws bad_alloc Se faltar memória. */
    void addUser(const IUsuario& usuario) override;
    /** @brief Informa quantos usuários há. @return Quantidade. */
    int userCount() const override;
    /** @brief Obtém um usuário por posição. @param indice Posição. @return Usuário. @throws out_of_range Se a posição for inválida. */
    const Usuario& userAt(int indice) const override;

    /** @brief Guarda uma cópia da atividade. @param atividade Atividade a guardar. @throws bad_alloc Se faltar memória. */
    void addActivity(const IAtividade& atividade) override;
    /** @brief Informa quantas atividades há. @return Quantidade. */
    int activityCount() const override;
    /** @brief Obtém uma atividade por posição. @param indice Posição. @return Atividade. @throws out_of_range Se a posição for inválida. */
    const Atividade& activityAt(int indice) const override;

    /** @brief Grava o lote inteiro de participações ou mantém o repositório intacto. @param lista Participações a copiar. @throws bad_alloc Se faltar memória. */
    void addParticipation(const IColecao<IParticipacao>& lista) override;
    /** @brief Informa quantas participações há. @return Quantidade. */
    int participationCount() const override;
    /** @brief Obtém uma participação por posição. @param indice Posição. @return Participação. @throws out_of_range Se a posição for inválida. */
    const Participacao& participationAt(int indice) const override;

    /** @brief Guarda uma cópia da justificativa. @param justificativa Justificativa a guardar. @throws bad_alloc Se faltar memória. */
    void addJustification(const IJustificativa& justificativa) override;
    /** @brief Informa quantas justificativas há. @return Quantidade. */
    int justificationCount() const override;
    /** @brief Obtém uma justificativa por posição (permite tratar o estado). @param indice Posição. @return Justificativa. @throws out_of_range Se a posição for inválida. */
    Justificativa& justificationAt(int indice) override;

    /** @brief Guarda uma cópia do alerta. @param alerta Alerta a guardar. @throws bad_alloc Se faltar memória. */
    void addAlert(const IAlerta& alerta) override;
    /** @brief Informa quantos alertas há. @return Quantidade. */
    int alertCount() const override;
    /** @brief Obtém um alerta por posição. @param indice Posição. @return Alerta. @throws out_of_range Se a posição for inválida. */
    const Alerta& alertAt(int indice) const override;

    /**
     * @brief Coleção de usuários armazenados em memória.
     */
    vector<Usuario> usuarios;

    /**
     * @brief Coleção de atividades armazenadas em memória.
     */
    vector<Atividade> atividades;

    /**
     * @brief Coleção de registros de presença, ausência ou atraso.
     */
    vector<Participacao> participacoes;

    /**
     * @brief Coleção de justificativas e seus estados de análise.
     */
    vector<Justificativa> justificativas;

    /**
     * @brief Coleção de alertas associados aos destinatários e às justificativas.
     */
    vector<Alerta> alertas;
private:
    friend void unit_Repositorio_clear(void);   // teste unitario acessa o estado privado
    friend void unit_Repositorio_newId(void);   // teste unitario acessa o estado privado


    /**
     * @brief Inicializa a sequência de identificadores em 100; o acesso ao construtor é privado.
     */
    Repositorio(); // Construtor privado e copia proibida: so pode existir um repositorio.
    Repositorio(const Repositorio&);
    Repositorio& operator=(const Repositorio&);
    int proximoId_;
    IBanco* banco_ = nullptr;
};

#endif
