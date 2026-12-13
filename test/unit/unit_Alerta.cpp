#include "unit_Alerta.h"
#undef NDEBUG
#include <cassert>
#include <iostream>
#include <stdexcept>
#include <type_traits>
#include "Colecao.h"
#include "Repositorio.h"

void unit_Alerta_operator_assign(void) {
    Alerta origem(2, 20);
    Alerta destino;
    Alerta& retorno = (destino = origem);
    assert(&retorno == &destino);
    assert(destino.recipientId() == 2);
    assert(destino.justificationId() == 20);
}

void unit_Alerta_recipientId(void) {
    const Alerta valor(2, 20);
    assert(valor.recipientId() == 2);
}

void unit_Alerta_justificationId(void) {
    const Alerta valor(2, 20);
    assert(valor.justificationId() == 20);
}

void run_unit_test_Alerta(void) {
    std::cout << "\n=== UNITARIOS: Alerta ===" << std::endl;
    unit_Alerta_operator_assign();
    unit_Alerta_recipientId();
    unit_Alerta_justificationId();
    std::cout << "[OK] Alerta\n";
}
