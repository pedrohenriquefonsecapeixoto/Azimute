#include "unit_Justificativa.h"
#undef NDEBUG
#include <cassert>
#include <iostream>
#include <stdexcept>
#include <type_traits>
#include "Colecao.h"
#include "Repositorio.h"

void unit_Justificativa_operator_assign(void) {
    Justificativa origem(20, 7, 12, 2, "Aceita");
    Justificativa destino;
    Justificativa& retorno = (destino = origem);
    assert(&retorno == &destino);
    assert(destino.id() == 20);
    assert(destino.memberId() == 7);
    assert(destino.activityId() == 12);
    assert(destino.sectionId() == 2);
    assert(destino.status() == "Aceita");
}

void unit_Justificativa_id(void) {
    const Justificativa valor(20, 7, 12, 2, "Aceita");
    assert(valor.id() == 20);
}

void unit_Justificativa_memberId(void) {
    const Justificativa valor(20, 7, 12, 2, "Aceita");
    assert(valor.memberId() == 7);
}

void unit_Justificativa_activityId(void) {
    const Justificativa valor(20, 7, 12, 2, "Aceita");
    assert(valor.activityId() == 12);
}

void unit_Justificativa_sectionId(void) {
    const Justificativa valor(20, 7, 12, 2, "Aceita");
    assert(valor.sectionId() == 2);
}

void unit_Justificativa_status(void) {
    const Justificativa valor(20, 7, 12, 2, "Aceita");
    assert(valor.status() == "Aceita");
}

void unit_Justificativa_setStatus(void) {
    Justificativa j(20, 7, 12, 2);
    j.setStatus("Recusada");
    assert(j.estado_ == "Recusada");      // conferido direto, sem usar status()
    assert(j.id() == 20);
}

void run_unit_test_Justificativa(void) {
    std::cout << "\n=== UNITARIOS: Justificativa ===" << std::endl;
    unit_Justificativa_operator_assign();
    unit_Justificativa_id();
    unit_Justificativa_memberId();
    unit_Justificativa_activityId();
    unit_Justificativa_sectionId();
    unit_Justificativa_status();
    unit_Justificativa_setStatus();
    std::cout << "[OK] Justificativa\n";
}
