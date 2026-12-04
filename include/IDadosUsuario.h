#ifndef IDADOSUSUARIO_H
#define IDADOSUSUARIO_H
#include <string>
#include "IData.h"

/**
 * @brief Interface dos dados de cadastro de um usuário (nome, nascimento, vínculo, papel e seção).
 */
class IDadosUsuario {
public:
    /** @brief Permite destruir os dados pelo tipo base. */
    virtual ~IDadosUsuario() {}

    /** @brief Obtém o nome do usuário. @return Nome. */
    virtual std::string name() const = 0;
    /** @brief Obtém a data de nascimento. @return Referência constante para a data. */
    virtual const IData& birth() const = 0;
    /** @brief Obtém o vínculo com o grupo. @return Vínculo. */
    virtual std::string bond() const = 0;
    /** @brief Obtém o papel no sistema. @return Papel (ex.: "Chefe Escotista" ou "Jovem"). */
    virtual std::string role() const = 0;
    /** @brief Obtém o identificador da seção. @return Id da seção (0 = sem seção). */
    virtual int sectionId() const = 0;

};

#endif
