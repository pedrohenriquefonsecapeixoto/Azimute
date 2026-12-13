#include "unit_FiltroHistorico.h"
#undef NDEBUG
#include <cassert>
#include <iostream>
#include <stdexcept>
#include <type_traits>
#include "Colecao.h"
#include "Repositorio.h"

void unit_FiltroHistorico_operator_assign(void) {
    FiltroHistorico origem(Data(2020, 6, 1), Data(2020, 6, 30), 7, 9);
    FiltroHistorico destino;
    FiltroHistorico& retorno = (destino = origem);
    assert(&retorno == &destino);
    assert(destino.start() == Data(2020, 6, 1));
    assert(destino.end() == Data(2020, 6, 30));
    assert(destino.memberId() == 7);
    assert(destino.sectionId() == 9);
}

void unit_FiltroHistorico_start(void) {
    const FiltroHistorico valor(Data(2020, 6, 1), Data(2020, 6, 30), 7, 9);
    assert(valor.start() == Data(2020, 6, 1));
}

void unit_FiltroHistorico_end(void) {
    const FiltroHistorico valor(Data(2020, 6, 1), Data(2020, 6, 30), 7, 9);
    assert(valor.end() == Data(2020, 6, 30));
}

void unit_FiltroHistorico_memberId(void) {
    const FiltroHistorico valor(Data(2020, 6, 1), Data(2020, 6, 30), 7, 9);
    assert(valor.memberId() == 7);
}

void unit_FiltroHistorico_sectionId(void) {
    const FiltroHistorico valor(Data(2020, 6, 1), Data(2020, 6, 30), 7, 9);
    assert(valor.sectionId() == 9);
}

void unit_FiltroHistorico_start_interface(void) {
    const auto valor = FiltroHistorico(Data(2020, 6, 1), Data(2020, 6, 30));
    const IFiltroHistorico& filtro = valor;
    assert(filtro.start().equals(Data(2020, 6, 1)));
}

void unit_FiltroHistorico_end_interface(void) {
    const auto valor = FiltroHistorico(Data(2020, 6, 1), Data(2020, 6, 30));
    const IFiltroHistorico& filtro = valor;
    assert(filtro.end().equals(Data(2020, 6, 30)));
}

void run_unit_test_FiltroHistorico(void) {
    std::cout << "\n=== UNITARIOS: FiltroHistorico ===" << std::endl;
    unit_FiltroHistorico_operator_assign();
    unit_FiltroHistorico_start();
    unit_FiltroHistorico_end();
    unit_FiltroHistorico_memberId();
    unit_FiltroHistorico_sectionId();
    unit_FiltroHistorico_start_interface();
    unit_FiltroHistorico_end_interface();
    std::cout << "[OK] FiltroHistorico\n";
}
