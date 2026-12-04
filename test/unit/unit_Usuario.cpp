#include "unit_Usuario.h"
#undef NDEBUG
#include <cassert>
#include <iostream>
#include <stdexcept>
#include <type_traits>
#include "Colecao.h"
#include "Repositorio.h"

void unit_Usuario_operator_assign(void) {
    Usuario origem(7, DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2));
    Usuario destino;
    Usuario& retorno = (destino = origem);
    assert(&retorno == &destino);
    assert(destino.id() == 7);
    assert(destino.role() == "Jovem");
    assert(destino.sectionId() == 2);
    origem = Usuario();
    assert(destino.details().name() == "Ana");
}

void unit_Usuario_id(void) {
    const Usuario valor(7, DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2));
    assert(valor.id() == 7);
}

void unit_Usuario_role(void) {
    const Usuario valor(7, DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2));
    assert(valor.role() == "Jovem");
}

void unit_Usuario_sectionId(void) {
    const Usuario valor(7, DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2));
    assert(valor.sectionId() == 2);
}

void unit_Usuario_details(void) {
    Usuario jovem(7, DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2));
    const IUsuario& interface = jovem;
    assert(interface.details().name() == "Ana");
    assert(jovem.details().birth() == Data(2012, 5, 20));
}

void unit_Usuario_operator_assign_interface(void) {
    Usuario original(7, DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2)), destino;
    static_cast<IUsuario&>(destino) = original;
    original = Usuario();
    assert(destino.id() == 7 && destino.details().name() == "Ana");
}

void run_unit_test_Usuario(void) {
    std::cout << "\n=== UNITARIOS: Usuario ===" << std::endl;
    unit_Usuario_operator_assign();
    unit_Usuario_id();
    unit_Usuario_role();
    unit_Usuario_sectionId();
    unit_Usuario_details();
    unit_Usuario_operator_assign_interface();
    std::cout << "[OK] Usuario\n";
}
