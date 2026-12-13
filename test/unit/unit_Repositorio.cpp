#include "unit_Repositorio.h"
#undef NDEBUG
#include <cassert>
#include <iostream>
#include <stdexcept>
#include <type_traits>
#include "Colecao.h"
#include "Repositorio.h"

void unit_Repositorio_instance(void) {
    Repositorio& a = Repositorio::instance();
    IRepositorio& b = Repositorio::instance();
    assert(&a == &b);
}

void unit_Repositorio_clear(void) {
    Repositorio& r = Repositorio::instance();
    r.clear();
    r.proximoId_ = 150;
    r.usuarios.push_back(Usuario(7, DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2)));
    r.atividades.push_back(Atividade(12, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 2, "Confirmada"));
    r.participacoes.push_back(Participacao(7, "Presente"));
    r.justificativas.push_back(Justificativa(20, 7, 12, 2));
    r.alertas.push_back(Alerta(2, 20));
    r.clear();
    assert(r.usuarios.empty() && r.atividades.empty() && r.participacoes.empty());
    assert(r.justificativas.empty() && r.alertas.empty());
    assert(r.proximoId_ == 100);
}

void unit_Repositorio_newId(void) {
    Repositorio& r = Repositorio::instance();
    r.clear();
    const int a = r.newId();
    const int b = r.newId();
    assert(a == 100 && b == 101 && r.proximoId_ == 102);
}

void unit_Repositorio_addUser(void) {
    Repositorio& r = Repositorio::instance();
    r.clear();
    auto origem = Usuario(7, DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2));
    r.addUser(origem);
    assert(r.usuarios.size() == 1);
    assert(r.usuarios.front().id() == 7);
    assert(&origem != &r.usuarios.front());
}

void unit_Repositorio_userCount(void) {
    Repositorio& r = Repositorio::instance();
    r.clear();
    assert(r.userCount() == 0);
    r.usuarios.push_back(Usuario(7, DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2)));
    assert(r.userCount() == 1);
}

void unit_Repositorio_userAt(void) {
    Repositorio& r = Repositorio::instance();
    r.clear();
    r.usuarios.push_back(Usuario(7, DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2)));
    assert(r.userAt(0).id() == 7);
    { bool lancou = false; try { r.userAt(1); } catch (const std::out_of_range&) { lancou = true; } assert(lancou); }
}

void unit_Repositorio_findUser(void) {
    Repositorio& r = Repositorio::instance();
    r.clear();
    r.usuarios.push_back(Usuario(7, DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2)));
    assert(r.findUser(99) == nullptr);
    const auto* encontrado = r.findUser(7);
    assert(encontrado != nullptr && encontrado->id() == 7);
}

void unit_Repositorio_addActivity(void) {
    Repositorio& r = Repositorio::instance();
    r.clear();
    auto origem = Atividade(12, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 2, "Confirmada");
    r.addActivity(origem);
    assert(r.atividades.size() == 1);
    assert(r.atividades.front().id() == 12);
    assert(&origem != &r.atividades.front());
}

void unit_Repositorio_activityCount(void) {
    Repositorio& r = Repositorio::instance();
    r.clear();
    assert(r.activityCount() == 0);
    r.atividades.push_back(Atividade(12, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 2, "Confirmada"));
    assert(r.activityCount() == 1);
}

void unit_Repositorio_activityAt(void) {
    Repositorio& r = Repositorio::instance();
    r.clear();
    r.atividades.push_back(Atividade(12, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 2, "Confirmada"));
    assert(r.activityAt(0).id() == 12);
    { bool lancou = false; try { r.activityAt(1); } catch (const std::out_of_range&) { lancou = true; } assert(lancou); }
}

void unit_Repositorio_findActivity(void) {
    Repositorio& r = Repositorio::instance();
    r.clear();
    r.atividades.push_back(Atividade(12, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 2, "Confirmada"));
    assert(r.findActivity(99) == nullptr);
    const auto* encontrado = r.findActivity(12);
    assert(encontrado != nullptr && encontrado->id() == 12);
}

void unit_Repositorio_addParticipation(void) {
    Repositorio& r = Repositorio::instance();
    r.clear();
    auto origem = Participacao(7, "Atraso");
    Colecao<IParticipacao, Participacao> lote;
    lote.add(origem);
    r.addParticipation(lote);
    assert(r.participacoes.size() == 1);
    assert(r.participacoes.front().memberId() == 7);
    assert(&origem != &r.participacoes.front());
}

void unit_Repositorio_participationCount(void) {
    Repositorio& r = Repositorio::instance();
    r.clear();
    assert(r.participationCount() == 0);
    r.participacoes.push_back(Participacao(7, "Atraso"));
    assert(r.participationCount() == 1);
}

void unit_Repositorio_participationAt(void) {
    Repositorio& r = Repositorio::instance();
    r.clear();
    r.participacoes.push_back(Participacao(7, "Atraso"));
    assert(r.participationAt(0).memberId() == 7);
    { bool lancou = false; try { r.participationAt(1); } catch (const std::out_of_range&) { lancou = true; } assert(lancou); }
}

void unit_Repositorio_addJustification(void) {
    Repositorio& r = Repositorio::instance();
    r.clear();
    auto origem = Justificativa(20, 7, 12, 2);
    r.addJustification(origem);
    assert(r.justificativas.size() == 1);
    assert(r.justificativas.front().id() == 20);
    assert(&origem != &r.justificativas.front());
}

void unit_Repositorio_justificationCount(void) {
    Repositorio& r = Repositorio::instance();
    r.clear();
    assert(r.justificationCount() == 0);
    r.justificativas.push_back(Justificativa(20, 7, 12, 2));
    assert(r.justificationCount() == 1);
}

void unit_Repositorio_justificationAt(void) {
    Repositorio& r = Repositorio::instance();
    r.clear();
    r.justificativas.push_back(Justificativa(20, 7, 12, 2));
    assert(r.justificationAt(0).id() == 20);
    { bool lancou = false; try { r.justificationAt(1); } catch (const std::out_of_range&) { lancou = true; } assert(lancou); }
}

void unit_Repositorio_findJustification(void) {
    Repositorio& r = Repositorio::instance();
    r.clear();
    r.justificativas.push_back(Justificativa(20, 7, 12, 2));
    assert(r.findJustification(99) == nullptr);
    const auto* encontrado = r.findJustification(20);
    assert(encontrado != nullptr && encontrado->id() == 20);
}

void unit_Repositorio_addAlert(void) {
    Repositorio& r = Repositorio::instance();
    r.clear();
    auto origem = Alerta(2, 20);
    r.addAlert(origem);
    assert(r.alertas.size() == 1);
    assert(r.alertas.front().justificationId() == 20);
    assert(&origem != &r.alertas.front());
}

void unit_Repositorio_alertCount(void) {
    Repositorio& r = Repositorio::instance();
    r.clear();
    assert(r.alertCount() == 0);
    r.alertas.push_back(Alerta(2, 20));
    assert(r.alertCount() == 1);
}

void unit_Repositorio_alertAt(void) {
    Repositorio& r = Repositorio::instance();
    r.clear();
    r.alertas.push_back(Alerta(2, 20));
    assert(r.alertAt(0).justificationId() == 20);
    { bool lancou = false; try { r.alertAt(1); } catch (const std::out_of_range&) { lancou = true; } assert(lancou); }
}

void run_unit_test_Repositorio(void) {
    std::cout << "\n=== UNITARIOS: Repositorio ===" << std::endl;
    unit_Repositorio_instance();
    unit_Repositorio_clear();
    unit_Repositorio_newId();
    unit_Repositorio_addUser();
    unit_Repositorio_userCount();
    unit_Repositorio_userAt();
    unit_Repositorio_findUser();
    unit_Repositorio_addActivity();
    unit_Repositorio_activityCount();
    unit_Repositorio_activityAt();
    unit_Repositorio_findActivity();
    unit_Repositorio_addParticipation();
    unit_Repositorio_participationCount();
    unit_Repositorio_participationAt();
    unit_Repositorio_addJustification();
    unit_Repositorio_justificationCount();
    unit_Repositorio_justificationAt();
    unit_Repositorio_findJustification();
    unit_Repositorio_addAlert();
    unit_Repositorio_alertCount();
    unit_Repositorio_alertAt();
    std::cout << "[OK] Repositorio\n";
}
