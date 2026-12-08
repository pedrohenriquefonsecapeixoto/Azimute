#include "unit_ServicoUsuarios.h"
#undef NDEBUG
#include <cassert>
#include <iostream>
#include <stdexcept>
#include <type_traits>
#include "Colecao.h"
#include "Repositorio.h"
#include "ServicoUsuarios.h"

void unit_ServicoUsuarios_registrar(void) {
    Repositorio& repo = Repositorio::instance();
    repo.clear();
    Usuario ator(2, DadosUsuario("Dirigente", Data(1980, 1, 2), "UEL", "Dirigente da UEL", 0));
    Sessao sessao(ator);
    ServicoUsuarios servico{Repositorio::instance()};
    int id = servico.add(sessao);
    Usuario saida;
    const bool ok = servico.registrar(DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2), saida, id);
    assert(ok && repo.userCount() == 1 && saida.id() == 100);
}

void unit_ServicoUsuarios_registrar_interface(void) {
    Repositorio& repo = Repositorio::instance();
    repo.clear();
    Usuario ator(2, DadosUsuario("Dirigente", Data(1980, 1, 2), "UEL", "Dirigente da UEL", 0));
    Sessao sessao(ator);
    ServicoUsuarios servico{Repositorio::instance()};
    int id = servico.add(sessao);
    Usuario saida;
    IServicoUsuarios& api = servico;
    const bool negado = api.registrar(DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2), saida, -1);
    assert(!negado && repo.userCount() == 0 && saida.id() == 0);
    const bool ok = api.registrar(DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2), saida, id);
    assert(ok && repo.userCount() == 1 && saida.id() == 100);
}

void unit_ServicoUsuarios_add(void) {
    Repositorio& repo = Repositorio::instance();
    repo.clear();
    Usuario ator(2, DadosUsuario("Dirigente", Data(1980, 1, 2), "UEL", "Dirigente da UEL", 0));
    Sessao sessao(ator);
    ServicoUsuarios servico{Repositorio::instance()};
    int id = servico.add(sessao);
    Usuario saida;
    struct RegraDoTeste : IRegra<IDadosUsuario> {
        mutable int chamadas = 0;
        bool allows(const IDadosUsuario&) const override { ++chamadas; return false; }
    } regra;
    servico.add(regra);
    const bool ok = servico.registrar(DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2), saida, id);
    assert(!ok && regra.chamadas == 1 && repo.userCount() == 0);
}

void unit_ServicoUsuarios_add_interface(void) {
    Repositorio& repo = Repositorio::instance();
    repo.clear();
    Usuario ator(2, DadosUsuario("Dirigente", Data(1980, 1, 2), "UEL", "Dirigente da UEL", 0));
    Sessao sessao(ator);
    ServicoUsuarios servico{Repositorio::instance()};
    int id = servico.add(sessao);
    Usuario saida;
    struct RegraDoTeste : IRegra<IDadosUsuario> {
        mutable int chamadas = 0;
        bool allows(const IDadosUsuario&) const override { ++chamadas; return false; }
    } regra;
    static_cast<IServicoUsuarios&>(servico).add(regra);
    const bool ok = servico.registrar(DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2), saida, id);
    assert(!ok && regra.chamadas == 1 && repo.userCount() == 0);
}

void run_unit_test_ServicoUsuarios(void) {
    std::cout << "\n=== UNITARIOS: ServicoUsuarios ===" << std::endl;
    unit_ServicoUsuarios_registrar();
    unit_ServicoUsuarios_registrar_interface();
    unit_ServicoUsuarios_add();
    unit_ServicoUsuarios_add_interface();
    std::cout << "[OK] ServicoUsuarios\n";
}
