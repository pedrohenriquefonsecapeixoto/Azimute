#include "unit_DadosAtividade.h"
#undef NDEBUG
#include <cassert>
#include <iostream>
#include <stdexcept>
#include <type_traits>
#include "Colecao.h"
#include "Repositorio.h"
#include <ctime>

void unit_DadosAtividade_operator_assign(void) {
    DadosAtividade origem("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta");
    DadosAtividade destino;
    DadosAtividade& retorno = (destino = origem);
    assert(&retorno == &destino);
    assert(destino.title() == "Trilha");
    assert(destino.date() == Data(2020, 6, 10));
    assert(destino.startTime() == "08:30");
    assert(destino.place() == "Parque");
    assert(destino.type() == "Passeio");
    assert(destino.branch() == "Escoteiro");
    assert(destino.description() == "Trilha curta");
}

void unit_DadosAtividade_title(void) {
    const DadosAtividade valor("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta");
    assert(valor.title() == "Trilha");
}

void unit_DadosAtividade_date(void) {
    const DadosAtividade valor("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta");
    assert(valor.date() == Data(2020, 6, 10));
}

void unit_DadosAtividade_startTime(void) {
    const DadosAtividade valor("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta");
    assert(valor.startTime() == "08:30");
}

void unit_DadosAtividade_place(void) {
    const DadosAtividade valor("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta");
    assert(valor.place() == "Parque");
}

void unit_DadosAtividade_type(void) {
    const DadosAtividade valor("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta");
    assert(valor.type() == "Passeio");
}

void unit_DadosAtividade_branch(void) {
    const DadosAtividade valor("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta");
    assert(valor.branch() == "Escoteiro");
}

void unit_DadosAtividade_description(void) {
    const DadosAtividade valor("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta");
    assert(valor.description() == "Trilha curta");
}

void unit_DadosAtividade_validStartTime(void) {
    assert(DadosAtividade("Trilha", Data(2020, 6, 10), "00:00", "Parque", "Passeio", "Escoteiro", "Trilha curta").validStartTime());
    assert(DadosAtividade("Trilha", Data(2020, 6, 10), "23:59", "Parque", "Passeio", "Escoteiro", "Trilha curta").validStartTime());
    for (const char* horario : {"24:00", "09:60", "9:30", "08-30", "ab:00"})
        assert(!DadosAtividade("Trilha", Data(2020, 6, 10), horario, "Parque", "Passeio", "Escoteiro", "Trilha curta").validStartTime());
}

void unit_DadosAtividade_endTime(void) {
    std::time_t fim = 0;
    const bool calculou = DadosAtividade("Trilha", Data(2020, 6, 10), "23:30", "Parque", "Passeio", "Escoteiro", "Trilha curta").endTime(120, fim);
    assert(calculou);
    const std::tm local = *std::localtime(&fim);
    assert(local.tm_year == 120 && local.tm_mon == 5 && local.tm_mday == 11);
    assert(local.tm_hour == 1 && local.tm_min == 30);
    const bool invalido = DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta").endTime(-1, fim);
    assert(!invalido);
}

void unit_DadosAtividade_date_interface(void) {
    const auto valor = DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta");
    const IDadosAtividade& filtro = valor;
    assert(filtro.date().equals(Data(2020, 6, 10)));
}

void run_unit_test_DadosAtividade(void) {
    std::cout << "\n=== UNITARIOS: DadosAtividade ===" << std::endl;
    unit_DadosAtividade_operator_assign();
    unit_DadosAtividade_title();
    unit_DadosAtividade_date();
    unit_DadosAtividade_startTime();
    unit_DadosAtividade_place();
    unit_DadosAtividade_type();
    unit_DadosAtividade_branch();
    unit_DadosAtividade_description();
    unit_DadosAtividade_validStartTime();
    unit_DadosAtividade_endTime();
    unit_DadosAtividade_date_interface();
    std::cout << "[OK] DadosAtividade\n";
}
