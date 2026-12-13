#include "unit_FiltroAtividade.h"
#undef NDEBUG
#include <cassert>
#include <iostream>
#include <stdexcept>
#include <type_traits>
#include "Colecao.h"
#include "Repositorio.h"

void unit_FiltroAtividade_operator_assign(void) {
    FiltroAtividade origem(Data(2020, 6, 1), Data(2020, 6, 30), "Confirmada", 9);
    FiltroAtividade destino;
    FiltroAtividade& retorno = (destino = origem);
    assert(&retorno == &destino);
    assert(destino.start() == Data(2020, 6, 1));
    assert(destino.end() == Data(2020, 6, 30));
    assert(destino.status() == "Confirmada");
    assert(destino.sectionId() == 9);
}

void unit_FiltroAtividade_start(void) {
    const FiltroAtividade valor(Data(2020, 6, 1), Data(2020, 6, 30), "Confirmada", 9);
    assert(valor.start() == Data(2020, 6, 1));
}

void unit_FiltroAtividade_end(void) {
    const FiltroAtividade valor(Data(2020, 6, 1), Data(2020, 6, 30), "Confirmada", 9);
    assert(valor.end() == Data(2020, 6, 30));
}

void unit_FiltroAtividade_status(void) {
    const FiltroAtividade valor(Data(2020, 6, 1), Data(2020, 6, 30), "Confirmada", 9);
    assert(valor.status() == "Confirmada");
}

void unit_FiltroAtividade_sectionId(void) {
    const FiltroAtividade valor(Data(2020, 6, 1), Data(2020, 6, 30), "Confirmada", 9);
    assert(valor.sectionId() == 9);
}

void unit_FiltroAtividade_start_interface(void) {
    const auto valor = FiltroAtividade(Data(2020, 6, 1), Data(2020, 6, 30));
    const IFiltroAtividade& filtro = valor;
    assert(filtro.start().equals(Data(2020, 6, 1)));
}

void unit_FiltroAtividade_end_interface(void) {
    const auto valor = FiltroAtividade(Data(2020, 6, 1), Data(2020, 6, 30));
    const IFiltroAtividade& filtro = valor;
    assert(filtro.end().equals(Data(2020, 6, 30)));
}

void run_unit_test_FiltroAtividade(void) {
    std::cout << "\n=== UNITARIOS: FiltroAtividade ===" << std::endl;
    unit_FiltroAtividade_operator_assign();
    unit_FiltroAtividade_start();
    unit_FiltroAtividade_end();
    unit_FiltroAtividade_status();
    unit_FiltroAtividade_sectionId();
    unit_FiltroAtividade_start_interface();
    unit_FiltroAtividade_end_interface();
    std::cout << "[OK] FiltroAtividade\n";
}
