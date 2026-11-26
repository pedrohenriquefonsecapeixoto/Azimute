#include "unit_Atividade.h"
#undef NDEBUG
#include <cassert>
#include <iostream>
#include <stdexcept>
#include <type_traits>
#include "Colecao.h"
#include "Repositorio.h"

void unit_Atividade_operator_assign(void) {
    Atividade origem(12, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 2, "Confirmada");
    origem.integrantes_.push_back(7);
    Atividade destino;
    Atividade& retorno = (destino = origem);
    assert(&retorno == &destino);
    assert(destino.id() == 12);
    assert(destino.sectionId() == 2);
    assert(destino.status() == "Confirmada");
    origem.integrantes_.push_back(8);
    assert((destino.integrantes_ == std::vector<int>{7}));
}

void unit_Atividade_id(void) {
    const Atividade valor(12, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 2, "Confirmada");
    assert(valor.id() == 12);
}

void unit_Atividade_sectionId(void) {
    const Atividade valor(12, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 2, "Confirmada");
    assert(valor.sectionId() == 2);
}

void unit_Atividade_status(void) {
    const Atividade valor(12, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 2, "Confirmada");
    assert(valor.status() == "Confirmada");
}

void unit_Atividade_details(void) {
    const Atividade a = Atividade(12, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 2, "Confirmada");
    const IAtividade& interface = a;
    assert(interface.details().startTime() == "08:30");
    assert(a.details().date() == Data(2020, 6, 10));
}

void unit_Atividade_members(void) {
    Atividade a = Atividade(12, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 2, "Confirmada");
    a.integrantes_ = {7, 9};      // estado preparado direto, sem usar enroll
    assert((a.members() == std::vector<int>{7, 9}));
}

void unit_Atividade_enroll(void) {
    Atividade a = Atividade(12, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 2, "Confirmada");
    a.enroll(7);
    a.enroll(9);
    assert((a.integrantes_ == std::vector<int>{7, 9}));   // conferido direto, sem usar members
}

void unit_Atividade_operator_assign_interface(void) {
    Atividade origem = Atividade(12, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 2, "Confirmada"), destino;
    origem.integrantes_.push_back(7);
    static_cast<IAtividade&>(destino) = origem;
    origem.integrantes_.push_back(8);
    assert(destino.id() == 12 && destino.details().title() == "Trilha");
    assert((destino.integrantes_ == std::vector<int>{7}));
}

void run_unit_test_Atividade(void) {
    std::cout << "\n=== UNITARIOS: Atividade ===" << std::endl;
    unit_Atividade_operator_assign();
    unit_Atividade_id();
    unit_Atividade_sectionId();
    unit_Atividade_status();
    unit_Atividade_details();
    unit_Atividade_members();
    unit_Atividade_enroll();
    unit_Atividade_operator_assign_interface();
    std::cout << "[OK] Atividade\n";
}
