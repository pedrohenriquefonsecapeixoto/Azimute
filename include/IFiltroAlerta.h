#ifndef IFILTROALERTA_H
#define IFILTROALERTA_H

/**
 * @brief Interface do filtro de alertas, sem critérios (a sessão já delimita os alertas do usuário).
 */
class IFiltroAlerta {
public:
    /** @brief Permite destruir um filtro pelo tipo base. */
    virtual ~IFiltroAlerta() {}
};

#endif
