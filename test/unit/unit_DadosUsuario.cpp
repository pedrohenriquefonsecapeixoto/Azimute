#include "unit_DadosUsuario.h"
#undef NDEBUG
#include <cassert>
#include <iostream>
#include <stdexcept>
#include <type_traits>
#include "Colecao.h"
#include "Repositorio.h"

void unit_DadosUsuario_operator_assign(void) {
    DadosUsuario origem("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2);
    DadosUsuario destino;
    DadosUsuario& retorno = (destino = origem);
    assert(&retorno == &destino);
    assert(destino.name() == "Ana");
    assert(destino.birth() == Data(2012, 5, 20));
    assert(destino.bond() == "UEL A");
    assert(destino.role() == "Jovem");
    assert(destino.sectionId() == 2);
}

void unit_DadosUsuario_name(void) {
    const DadosUsuario valor("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2);
    assert(valor.name() == "Ana");
}

void unit_DadosUsuario_birth(void) {
    const DadosUsuario valor("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2);
    assert(valor.birth() == Data(2012, 5, 20));
}

void unit_DadosUsuario_bond(void) {
    const DadosUsuario valor("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2);
    assert(valor.bond() == "UEL A");
}

void unit_DadosUsuario_role(void) {
    const DadosUsuario valor("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2);
    assert(valor.role() == "Jovem");
}

void unit_DadosUsuario_sectionId(void) {
    const DadosUsuario valor("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2);
    assert(valor.sectionId() == 2);
}

void unit_DadosUsuario_birth_interface(void) {
    const auto valor = DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2);
    const IDadosUsuario& filtro = valor;
    assert(filtro.birth().equals(Data(2012, 5, 20)));
}

void run_unit_test_DadosUsuario(void) {
    std::cout << "\n=== UNITARIOS: DadosUsuario ===" << std::endl;
    unit_DadosUsuario_operator_assign();
    unit_DadosUsuario_name();
    unit_DadosUsuario_birth();
    unit_DadosUsuario_bond();
    unit_DadosUsuario_role();
    unit_DadosUsuario_sectionId();
    unit_DadosUsuario_birth_interface();
    std::cout << "[OK] DadosUsuario\n";
}
