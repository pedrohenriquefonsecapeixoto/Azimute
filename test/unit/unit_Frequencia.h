#ifndef UNIT_FREQUENCIA_H
#define UNIT_FREQUENCIA_H

#include "ICalculoFrequencia.h"

// Estratégia do cliente de teste para exercitar a injeção no serviço de presença.
class FrequenciaDeTeste : public ICalculoFrequencia {
public:
    explicit FrequenciaDeTeste(double pesoAtraso = 1.0) : pesoAtraso_(pesoAtraso) {}

    double calculate(const IColecao<IParticipacao>& registros) const override {
        if (registros.size() == 0) return 0.0;
        double pontos = 0.0;
        for (int i = 0; i < registros.size(); ++i) {
            const auto situacao = registros.at(i).status();
            if (situacao == "Presente") pontos += 1.0;
            else if (situacao == "Atraso") pontos += pesoAtraso_;
        }
        return 100.0 * pontos / registros.size();
    }

private:
    double pesoAtraso_;
};

void run_unit_test_Frequencia(void);

#endif
