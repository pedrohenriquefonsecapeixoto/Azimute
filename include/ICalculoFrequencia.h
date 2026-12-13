#ifndef ICALCULOFREQUENCIA_H
#define ICALCULOFREQUENCIA_H

#include "IColecao.h"
#include "IParticipacao.h"

/**
 * @brief Interface das estratégias de cálculo de frequência.
 *
 * Cada implementação define como os estados Presente, Atraso e Ausente
 * contribuem para o percentual final.
 */
class ICalculoFrequencia {
public:
    virtual ~ICalculoFrequencia() {}

    /**
     * @brief Calcula a frequência de um conjunto de participações.
     * @param registros Histórico de participações do integrante.
     * @return Percentual calculado, de 0 a 100.
     */
    virtual double calculate(const IColecao<IParticipacao>& registros) const = 0;
};

#endif
