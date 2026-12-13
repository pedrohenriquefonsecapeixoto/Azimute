#ifndef IFABRICABANCO_H
#define IFABRICABANCO_H

#include "IBanco.h"

#ifdef AZIMUTE_EXPORTAR_BANCO
#define AZIMUTE_BANCO_API __declspec(dllexport)
#else
#define AZIMUTE_BANCO_API __declspec(dllimport)
#endif

class IFabricaBanco {
public:
    virtual ~IFabricaBanco() = default;
    static AZIMUTE_BANCO_API IFabricaBanco& createFabrica();

    /** @brief Cria um banco pertencente à fábrica. */
    virtual IBanco& createBanco() = 0;
    /** @brief Fecha os bancos antes de encerrar a aplicação Qt. */
    virtual void liberarBancos() = 0;
};

#undef AZIMUTE_BANCO_API
#endif
