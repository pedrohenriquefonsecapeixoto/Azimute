#ifndef IUSUARIO_H
#define IUSUARIO_H
#include <string>
#include "IDadosUsuario.h"

/**
 * @brief Interface de um usuário do sistema, identificado por um id e com seus dados cadastrais.
 */
class IUsuario {
public:
    /** @brief Permite destruir um usuário derivado pelo tipo base. */
    virtual ~IUsuario() {}

    /** @brief Obtém o identificador do usuário. @return Id. */
    virtual int id() const = 0;
    /** @brief Obtém os dados cadastrais. @return Referência constante para os dados. */
    virtual const IDadosUsuario& details() const = 0;
    /** @brief Obtém o papel do usuário. @return Papel (ex.: "Chefe Escotista" ou "Jovem"). */
    virtual std::string role() const = 0;
    /** @brief Obtém a seção do usuário. @return Id da seção. */
    virtual int sectionId() const = 0;

    /**
     * @brief Copia o id e os dados de outro usuário para este.
     * @param outro Usuário cujos dados serão copiados.
     */
    virtual IUsuario& operator=(const IUsuario& outro) = 0;

};

#endif
