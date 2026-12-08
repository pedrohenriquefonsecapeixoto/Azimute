#ifndef IREGRA_H
#define IREGRA_H

// Regra que o cliente pode plugar nos servicos.
/**
 * @brief Define uma regra de validação que pode ser adicionada aos serviços.
 * @tparam T Tipo dos dados avaliados pela regra.
 */
template <class T>
class IRegra {
public:
    /** @brief Inicializa a parte comum de uma regra. */
    IRegra() {}

    /** @brief Permite destruir uma implementação derivada pelo tipo base. */
    virtual ~IRegra() {}

    /**
     * @brief Verifica se os dados atendem à regra.
     * @param dados Dados que serão avaliados.
     * @return true se a regra aceitar os dados; false se os rejeitar.
     */
    virtual bool allows(const T& dados) const = 0; // true = aceita
private:
    // Copia proibida: declarada e nunca implementada.
    IRegra(const IRegra&);
    IRegra& operator=(const IRegra&);
};

#endif
