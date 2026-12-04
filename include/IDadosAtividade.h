#ifndef IDADOSATIVIDADE_H
#define IDADOSATIVIDADE_H
#include <string>
#include <ctime>
#include "IData.h"

/**
 * @brief Interface dos dados de uma atividade (título, data, horário, local, tipo, ramo e descrição).
 */
class IDadosAtividade {
public:
    /** @brief Permite destruir os dados pelo tipo base. */
    virtual ~IDadosAtividade() {}

    /** @brief Obtém o título. @return Título. */
    virtual std::string title() const = 0;
    /** @brief Obtém a data. @return Referência constante para a data. */
    virtual const IData& date() const = 0;
    /** @brief Obtém o horário de início. @return Horário (HH:MM). */
    virtual std::string startTime() const = 0;
    /** @brief Verifica se o horário de início está no formato válido. @return true se é válido. */
    virtual bool validStartTime() const = 0;
    /**
     * @brief Calcula o instante de término a partir da duração.
     * @param duracaoMin Duração em minutos.
     * @param fim Parâmetro de saída com o instante de término.
     * @return true se a data e o horário são válidos e o término foi calculado.
     */
    virtual bool endTime(int duracaoMin, std::time_t& fim) const = 0;
    /** @brief Obtém o local. @return Local. */
    virtual std::string place() const = 0;
    /** @brief Obtém o tipo da atividade. @return Tipo. */
    virtual std::string type() const = 0;
    /** @brief Obtém o ramo escoteiro. @return Ramo. */
    virtual std::string branch() const = 0;
    /** @brief Obtém a descrição. @return Descrição (pode ser vazia). */
    virtual std::string description() const = 0;

};

#endif
