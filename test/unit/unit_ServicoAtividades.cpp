#include "unit_ServicoAtividades.h"
#undef NDEBUG
#include <cassert>
#include <iostream>
#include <stdexcept>
#include <type_traits>
#include "Colecao.h"
#include "Repositorio.h"
#include "ServicoAtividades.h"

void unit_ServicoAtividades_registrar(void) {
    Repositorio& repo = Repositorio::instance();
    repo.clear();
    Usuario ator(2, DadosUsuario("Chefe", Data(1980, 1, 2), "UEL", "Chefe Escotista", 2));
    Sessao sessao(ator);
    ServicoAtividades servico{Repositorio::instance()};
    int id = servico.add(sessao);
    Atividade saida;
    const bool ok = servico.registrar(DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), saida, id);
    assert(ok && repo.activityCount() == 1 && saida.id() == 100);
}

void unit_ServicoAtividades_registrar_interface(void) {
    Repositorio& repo = Repositorio::instance();
    repo.clear();
    Usuario ator(2, DadosUsuario("Chefe", Data(1980, 1, 2), "UEL", "Chefe Escotista", 2));
    Sessao sessao(ator);
    ServicoAtividades servico{Repositorio::instance()};
    int id = servico.add(sessao);
    Atividade saida;
    IServicoAtividades& api = servico;
    const bool negado = api.registrar(DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), saida, -1);
    assert(!negado && repo.activityCount() == 0 && saida.id() == 0);
    const bool ok = api.registrar(DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), saida, id);
    assert(ok && repo.activityCount() == 1 && saida.id() == 100);
}

void unit_ServicoAtividades_add(void) {
    Repositorio& repo = Repositorio::instance();
    repo.clear();
    Usuario ator(2, DadosUsuario("Chefe", Data(1980, 1, 2), "UEL", "Chefe Escotista", 2));
    Sessao sessao(ator);
    ServicoAtividades servico{Repositorio::instance()};
    int id = servico.add(sessao);
    Atividade saida;
    struct RegraDoTeste : IRegra<IDadosAtividade> {
        mutable int chamadas = 0;
        bool allows(const IDadosAtividade&) const override { ++chamadas; return false; }
    } regra;
    servico.add(regra);
    const bool ok = servico.registrar(DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), saida, id);
    assert(!ok && regra.chamadas == 1 && repo.activityCount() == 0);
}

void unit_ServicoAtividades_add_interface(void) {
    Repositorio& repo = Repositorio::instance();
    repo.clear();
    Usuario ator(2, DadosUsuario("Chefe", Data(1980, 1, 2), "UEL", "Chefe Escotista", 2));
    Sessao sessao(ator);
    ServicoAtividades servico{Repositorio::instance()};
    int id = servico.add(sessao);
    Atividade saida;
    struct RegraDoTeste : IRegra<IDadosAtividade> {
        mutable int chamadas = 0;
        bool allows(const IDadosAtividade&) const override { ++chamadas; return false; }
    } regra;
    static_cast<IServicoAtividades&>(servico).add(regra);
    const bool ok = servico.registrar(DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), saida, id);
    assert(!ok && regra.chamadas == 1 && repo.activityCount() == 0);
}

void unit_ServicoAtividades_query(void) {
    Repositorio& repo = Repositorio::instance();
    repo.clear();
    Usuario ator(2, DadosUsuario("Chefe", Data(1980, 1, 2), "UEL", "Chefe Escotista", 2));
    Sessao sessao(ator);
    ServicoAtividades servico{Repositorio::instance()};
    int id = servico.add(sessao);
    repo.atividades.push_back(Atividade(12, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 2, "Confirmada"));
    repo.atividades.push_back(Atividade(13, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 3, "Confirmada"));
    FiltroAtividade filtro(Data(2020, 6, 10), Data(2020, 6, 10), "Confirmada");
    IConsulta<IAtividade, IFiltroAtividade>& api = servico;
    Colecao<IAtividade, Atividade> resultado;
    api.query(filtro, resultado, id);
    assert(resultado.size() == 1 && resultado.at(0).id() == 12);
}

void unit_ServicoAtividades_query_interface(void) {
    Repositorio& repo = Repositorio::instance();
    repo.clear();
    Usuario ator(2, DadosUsuario("Chefe", Data(1980, 1, 2), "UEL", "Chefe Escotista", 2));
    Sessao sessao(ator);
    ServicoAtividades servico{Repositorio::instance()};
    int id = servico.add(sessao);
    repo.atividades.push_back(Atividade(12, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 2, "Confirmada"));
    repo.atividades.push_back(Atividade(13, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 3, "Confirmada"));
    FiltroAtividade filtro(Data(2020, 6, 10), Data(2020, 6, 10), "Confirmada");
    IServicoAtividades& api = servico;
    Colecao<IAtividade, Atividade> resultado;
    const bool ok = api.query(filtro, resultado, id);
    assert(ok && resultado.size() == 1 && resultado.at(0).id() == 12);
}

void unit_ServicoAtividades_queryInto(void) {
    Repositorio& repo = Repositorio::instance();
    repo.clear();
    Usuario ator(2, DadosUsuario("Chefe", Data(1980, 1, 2), "UEL", "Chefe Escotista", 2));
    Sessao sessao(ator);
    ServicoAtividades servico{Repositorio::instance()};
    repo.atividades.push_back(Atividade(12, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 2, "Confirmada"));
    repo.atividades.push_back(Atividade(13, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 3, "Confirmada"));
    FiltroAtividade filtro(Data(2020, 6, 10), Data(2020, 6, 10), "Confirmada");
    // O auxiliar privado é exercitado por query(). A negativa preserva a saída.
    Colecao<IAtividade, Atividade> resultado;
    resultado.add(Atividade(91, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 8, "Realizada"));
    const bool ok = servico.query(filtro, resultado, -1);
    assert(!ok && resultado.size() == 1 && resultado.at(0).id() == 91);
}

void run_unit_test_ServicoAtividades(void) {
    std::cout << "\n=== UNITARIOS: ServicoAtividades ===" << std::endl;
    unit_ServicoAtividades_registrar();
    unit_ServicoAtividades_registrar_interface();
    unit_ServicoAtividades_add();
    unit_ServicoAtividades_add_interface();
    unit_ServicoAtividades_query();
    unit_ServicoAtividades_query_interface();
    unit_ServicoAtividades_queryInto();
    std::cout << "[OK] ServicoAtividades\n";
}
