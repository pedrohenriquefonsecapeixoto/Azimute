#include "unit_Participacao.h"
#undef NDEBUG
#include <cassert>
#include <iostream>
#include <stdexcept>
#include <type_traits>
#include "Colecao.h"
#include "Repositorio.h"

void unit_Participacao_operator_assign(void) {
    Participacao origem(7, "Atraso");
    origem.idAtividade_ = 12;
    origem.registradoEm_ = 300;
    Participacao destino;
    Participacao& retorno = (destino = origem);
    assert(&retorno == &destino);
    assert(destino.memberId() == 7);
    assert(destino.status() == "Atraso");
    origem.idAtividade_ = 99;
    origem.registradoEm_ = 600;
    assert(destino.idAtividade_ == 12 && destino.registradoEm_ == 300);
}

void unit_Participacao_memberId(void) {
    const Participacao valor(7, "Atraso");
    assert(valor.memberId() == 7);
}

void unit_Participacao_status(void) {
    const Participacao valor(7, "Atraso");
    assert(valor.status() == "Atraso");
}

void unit_Participacao_activityId(void) {
    Participacao p(7, "Presente");
    p.idAtividade_ = 12;
    p.registradoEm_ = 300;
    assert(p.activityId() == 12);
}

void unit_Participacao_recordedAt(void) {
    Participacao p(7, "Presente");
    p.idAtividade_ = 12;
    p.registradoEm_ = 300;
    assert(p.recordedAt() == 300);
}

void unit_Participacao_attach(void) {
    Participacao p(7, "Ausente");
    p.attach(12, 300);
    assert(p.idAtividade_ == 12 && p.registradoEm_ == 300);   // direto, sem getters
}

void run_unit_test_Participacao(void) {
    std::cout << "\n=== UNITARIOS: Participacao ===" << std::endl;
    unit_Participacao_operator_assign();
    unit_Participacao_memberId();
    unit_Participacao_status();
    unit_Participacao_activityId();
    unit_Participacao_recordedAt();
    unit_Participacao_attach();
    std::cout << "[OK] Participacao\n";
}
