#ifndef ISERVICOUSUARIOS_H
#define ISERVICOUSUARIOS_H
#include "IServico.h"
#include "IUsuario.h"
#include "IDadosUsuario.h"
#include "IRegra.h"

/**
 * @brief Interface do serviço de cadastro de usuários (feito pelo Dirigente da UEL).
 */
class IServicoUsuarios : public virtual IServico {
public:
    virtual ~IServicoUsuarios() = default;

    using IServico::add; // mantém visível o add(sessão) ao lado do add(regra)

    /**
     * @brief Cadastra um usuário quando a sessão, os dados e as regras permitem.
     * @param dados Nome, nascimento, vínculo, papel e seção do usuário.
     * @param usuario Parâmetro de saída: recebe o cadastro criado; só é alterado em caso de sucesso.
     * @param idSessao Sessão do Dirigente da UEL, já adicionada ao serviço.
     * @return true se o usuário foi cadastrado; false se a sessão é inválida, o solicitante não é Dirigente,
     *         os dados são inválidos, o cadastro é duplicado ou uma regra recusou.
     * @throw std::bad_alloc Se faltar memória.
     */
    virtual bool registrar(const IDadosUsuario& dados, IUsuario& usuario, int idSessao) = 0;

    /**
     * @brief Adiciona uma regra do cliente que será consultada nos próximos cadastros.
     * @param regra Regra de validação (deve continuar existindo enquanto for usada).
     * @throw std::bad_alloc Se faltar memória.
     */
    virtual void add(const IRegra<IDadosUsuario>& regra) = 0;
};

#endif
