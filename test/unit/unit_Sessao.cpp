#include "unit_Sessao.h"
#undef NDEBUG
#include <cassert>
#include <iostream>
#include <stdexcept>
#include <type_traits>
#include "Colecao.h"
#include "Repositorio.h"

void unit_Sessao_operator_assign(void) {
    Usuario a, b;
    Sessao primeira(a), segunda(b);
    Sessao& retorno = (segunda = primeira);
    assert(&retorno == &segunda && &segunda.user() == &a);
}

void unit_Sessao_user(void) {
    Usuario a(7, DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2));
    Sessao sessao(a);
    const ISessao& interface = sessao;
    assert(interface.user().id() == 7);
    a = Usuario(12, DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2));
    assert(sessao.user().id() == 12);
}

void run_unit_test_Sessao(void) {
    std::cout << "\n=== UNITARIOS: Sessao ===" << std::endl;
    unit_Sessao_operator_assign();
    unit_Sessao_user();
    std::cout << "[OK] Sessao\n";
}
