#include "unit_Servico.h"
#undef NDEBUG
#include <cassert>
#include <iostream>
#include <stdexcept>
#include <type_traits>
#include "Colecao.h"
#include "Repositorio.h"
#include "Servico.h"

// A lista de sessões (sessoes_) é lida/preparada direto (as funções de teste são friend de Servico): add/remove
// não dependem de session para serem testados, e vice-versa.

void unit_Servico_add(void) {
    Usuario u(7, DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2));
    Sessao sessao(u);
    Servico s;
    const int id = s.add(sessao);
    const int repetido = s.add(sessao);
    assert(id == repetido);
    assert(s.sessoes_.size() == 1 && s.sessoes_[id] == &sessao);
}

void unit_Servico_add_interface(void) {
    Usuario u(7, DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2));
    Sessao sessao(u);
    Servico s;
    IServico& servico = s;
    const int id = servico.add(sessao);
    assert(s.sessoes_.size() == 1 && s.sessoes_[id] == &sessao);
}

void unit_Servico_session(void) {
    Usuario u(7, DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2));
    Sessao sessao(u);
    Servico s;
    s.sessoes_.push_back(&sessao);
    assert(s.session(0) == &sessao);
    assert(s.session(1) == nullptr && s.session(-1) == nullptr);
}

void unit_Servico_session_removida(void) {
    Usuario u(7, DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2));
    Sessao sessao(u);
    Servico s;
    s.sessoes_.push_back(&sessao);
    s.sessoes_.push_back(nullptr);                      // sessão removida
    assert(s.session(0) == &sessao);
    assert(s.session(1) == nullptr && s.session(2) == nullptr);
}

void unit_Servico_remove(void) {
    Usuario u(7, DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2));
    Sessao sessao(u);
    Servico s;
    s.sessoes_.push_back(&sessao);
    const bool primeira = s.remove(0);
    const bool repetida = s.remove(0);
    assert(primeira && !repetida && s.sessoes_[0] == nullptr);
}

void run_unit_test_Servico(void) {
    std::cout << "\n=== UNITARIOS: Servico ===" << std::endl;
    unit_Servico_add();
    unit_Servico_add_interface();
    unit_Servico_session();
    unit_Servico_session_removida();
    unit_Servico_remove();
    std::cout << "[OK] Servico\n";
}
