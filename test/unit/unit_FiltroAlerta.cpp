#include "unit_FiltroAlerta.h"
#undef NDEBUG
#include <cassert>
#include <iostream>
#include <stdexcept>
#include <type_traits>
#include "Colecao.h"
#include "Repositorio.h"

void unit_FiltroAlerta_operator_assign(void) {
    FiltroAlerta a, b;
    FiltroAlerta& destino = (a = b);
    assert(&destino == &a);
}

void run_unit_test_FiltroAlerta(void) {
    std::cout << "\n=== UNITARIOS: FiltroAlerta ===" << std::endl;
    unit_FiltroAlerta_operator_assign();
    std::cout << "[OK] FiltroAlerta\n";
}
