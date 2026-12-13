#include "unit_ServicoPresenca.h"
#undef NDEBUG
#include <cassert>
#include <iostream>
#include <stdexcept>
#include <type_traits>
#include "Colecao.h"
#include "Repositorio.h"
#include "ServicoPresenca.h"

void unit_ServicoPresenca_listMembers(void) {
    Repositorio& repo = Repositorio::instance();
    repo.clear();
    Usuario chefe(2, DadosUsuario("Carlos", Data(1980, 1, 1), "UEL", "Chefe Escotista", 2));
    Usuario ana(7, DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2));
    ServicoPresenca servico{Repositorio::instance()};
    Sessao sessaoChefe(chefe);
    int idChefe = servico.add(sessaoChefe);
    repo.usuarios.push_back(chefe);
    repo.usuarios.push_back(ana);
    Atividade atividade12(12, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 2, "Confirmada");
    atividade12.enroll(7);
    repo.atividades.push_back(atividade12);
    Colecao<IUsuario, Usuario> membros;
    servico.listMembers(12, membros, idChefe);
    assert(membros.size() == 1 && membros.at(0).id() == 7);
}

void unit_ServicoPresenca_listMembers_interface(void) {
    Repositorio& repo = Repositorio::instance();
    repo.clear();
    Usuario chefe(2, DadosUsuario("Carlos", Data(1980, 1, 1), "UEL", "Chefe Escotista", 2));
    Usuario ana(7, DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2));
    ServicoPresenca servico{Repositorio::instance()};
    Sessao sessaoChefe(chefe);
    int idChefe = servico.add(sessaoChefe);
    repo.usuarios.push_back(chefe);
    repo.usuarios.push_back(ana);
    Atividade atividade12(12, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 2, "Confirmada");
    atividade12.enroll(7);
    repo.atividades.push_back(atividade12);
    IServicoPresenca& api = servico;
    Colecao<IUsuario, Usuario> membros;
    const bool ok = api.listMembers(12, membros, idChefe);
    assert(ok && membros.size() == 1 && membros.at(0).id() == 7);
}

void unit_ServicoPresenca_listMembersInto(void) {
    Repositorio& repo = Repositorio::instance();
    repo.clear();
    Usuario chefe(2, DadosUsuario("Carlos", Data(1980, 1, 1), "UEL", "Chefe Escotista", 2));
    Usuario ana(7, DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2));
    ServicoPresenca servico{Repositorio::instance()};
    Sessao sessaoChefe(chefe);
    int idChefe = servico.add(sessaoChefe);
    repo.usuarios.push_back(chefe);
    repo.usuarios.push_back(ana);
    Atividade atividade12(12, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 2, "Confirmada");
    atividade12.enroll(7);
    repo.atividades.push_back(atividade12);
    repo.atividades[0].enroll(999); // id sem cadastro
    Colecao<IUsuario, Usuario> membros;
    servico.listMembers(12, membros, idChefe);
    assert(membros.size() == 1 && membros.at(0).id() == 7);
}

void unit_ServicoPresenca_record(void) {
    Repositorio& repo = Repositorio::instance();
    repo.clear();
    Usuario chefe(2, DadosUsuario("Carlos", Data(1980, 1, 1), "UEL", "Chefe Escotista", 2));
    Usuario ana(7, DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2));
    ServicoPresenca servico{Repositorio::instance()};
    Sessao sessaoChefe(chefe);
    int idChefe = servico.add(sessaoChefe);
    repo.usuarios.push_back(chefe);
    repo.usuarios.push_back(ana);
    Atividade atividade12(12, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 2, "Confirmada");
    atividade12.enroll(7);
    repo.atividades.push_back(atividade12);
    Participacao p(7, "Atraso");
    const bool ok = servico.record(12, p, idChefe);
    assert(ok && repo.participationCount() == 1);
    const auto& salvo = repo.participationAt(0);
    assert(salvo.memberId() == 7 && salvo.activityId() == 12 && salvo.status() == "Atraso");
}

void unit_ServicoPresenca_record_interface(void) {
    Repositorio& repo = Repositorio::instance();
    repo.clear();
    Usuario chefe(2, DadosUsuario("Carlos", Data(1980, 1, 1), "UEL", "Chefe Escotista", 2));
    Usuario ana(7, DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2));
    ServicoPresenca servico{Repositorio::instance()};
    Sessao sessaoChefe(chefe);
    int idChefe = servico.add(sessaoChefe);
    repo.usuarios.push_back(chefe);
    repo.usuarios.push_back(ana);
    Atividade atividade12(12, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 2, "Confirmada");
    atividade12.enroll(7);
    repo.atividades.push_back(atividade12);
    Participacao p(7, "Atraso");
    IServicoPresenca& api = servico;
    const bool ok = api.record(12, p, idChefe);
    assert(ok && repo.participationCount() == 1);
    const auto& salvo = repo.participationAt(0);
    assert(salvo.memberId() == 7 && salvo.activityId() == 12 && salvo.status() == "Atraso");
}

void unit_ServicoPresenca_record_lista(void) {
    Repositorio& repo = Repositorio::instance();
    repo.clear();
    Usuario chefe(2, DadosUsuario("Carlos", Data(1980, 1, 1), "UEL", "Chefe Escotista", 2));
    Usuario ana(7, DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2));
    ServicoPresenca servico{Repositorio::instance()};
    Sessao sessaoChefe(chefe);
    int idChefe = servico.add(sessaoChefe);
    repo.usuarios.push_back(chefe);
    repo.usuarios.push_back(ana);
    Atividade atividade12(12, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 2, "Confirmada");
    atividade12.enroll(7);
    repo.atividades.push_back(atividade12);
    Colecao<IParticipacao, Participacao> lote;
    lote.add(Participacao(7, "Atraso"));
    const bool ok = servico.record(12, lote, idChefe);
    assert(ok && repo.participationCount() == 1);
    const auto& salvo = repo.participationAt(0);
    assert(salvo.memberId() == 7 && salvo.activityId() == 12 && salvo.status() == "Atraso");
}

void unit_ServicoPresenca_record_listaInterface(void) {
    Repositorio& repo = Repositorio::instance();
    repo.clear();
    Usuario chefe(2, DadosUsuario("Carlos", Data(1980, 1, 1), "UEL", "Chefe Escotista", 2));
    Usuario ana(7, DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2));
    ServicoPresenca servico{Repositorio::instance()};
    Sessao sessaoChefe(chefe);
    int idChefe = servico.add(sessaoChefe);
    repo.usuarios.push_back(chefe);
    repo.usuarios.push_back(ana);
    Atividade atividade12(12, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 2, "Confirmada");
    atividade12.enroll(7);
    repo.atividades.push_back(atividade12);
    Colecao<IParticipacao, Participacao> lote;
    lote.add(Participacao(7, "Atraso"));
    IServicoPresenca& api = servico;
    const bool ok = api.record(12, lote, idChefe);
    assert(ok && repo.participationCount() == 1);
    const auto& salvo = repo.participationAt(0);
    assert(salvo.memberId() == 7 && salvo.activityId() == 12 && salvo.status() == "Atraso");
}

void unit_ServicoPresenca_recordList(void) {
    Repositorio& repo = Repositorio::instance();
    repo.clear();
    Usuario chefe(2, DadosUsuario("Carlos", Data(1980, 1, 1), "UEL", "Chefe Escotista", 2));
    Usuario ana(7, DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2));
    ServicoPresenca servico{Repositorio::instance()};
    Sessao sessaoChefe(chefe);
    int idChefe = servico.add(sessaoChefe);
    repo.usuarios.push_back(chefe);
    repo.usuarios.push_back(ana);
    Atividade atividade12(12, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 2, "Confirmada");
    atividade12.enroll(7);
    repo.atividades.push_back(atividade12);
    Colecao<IParticipacao, Participacao> lote;
    lote.add(Participacao(7, "Atraso"));
    lote.add(Participacao(7, "Presente"));
    const bool ok = servico.record(12, lote, idChefe);
    assert(!ok && repo.participationCount() == 0);
}

void unit_ServicoPresenca_recordingTime(void) {
    Repositorio& repo = Repositorio::instance();
    repo.clear();
    Usuario chefe(2, DadosUsuario("Carlos", Data(1980, 1, 1), "UEL", "Chefe Escotista", 2));
    Usuario ana(7, DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2));
    ServicoPresenca servico{Repositorio::instance()};
    Sessao sessaoChefe(chefe);
    int idChefe = servico.add(sessaoChefe);
    repo.usuarios.push_back(chefe);
    repo.usuarios.push_back(ana);
    Atividade atividade12(12, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 2, "Confirmada");
    atividade12.enroll(7);
    repo.atividades.push_back(atividade12);
    int minutos = -1;
    const bool semRegistro = servico.recordingTime(12, minutos, idChefe);
    assert(!semRegistro && minutos == -1);
    std::time_t fim = 0;
    const bool calculou = DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta").endTime(120, fim);
    assert(calculou);
    Participacao p(7, "Presente");
    p.attach(12, fim + 5 * 60);
    repo.participacoes.push_back(p);
    p.attach(12, fim + 2 * 60);
    repo.participacoes.push_back(p);
    const bool ok = servico.recordingTime(12, minutos, idChefe);
    assert(ok && minutos == 2);
}

void unit_ServicoPresenca_query_historico(void) {
    Repositorio& repo = Repositorio::instance();
    repo.clear();
    Usuario chefe(2, DadosUsuario("Carlos", Data(1980, 1, 1), "UEL", "Chefe Escotista", 2));
    Usuario ana(7, DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2));
    ServicoPresenca servico{Repositorio::instance()};
    Sessao sessaoChefe(chefe);
    Sessao sessaoAna(ana);
    int idAna = servico.add(sessaoAna);
    repo.usuarios.push_back(chefe);
    repo.usuarios.push_back(ana);
    Atividade atividade12(12, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 2, "Confirmada");
    atividade12.enroll(7);
    repo.atividades.push_back(atividade12);
    { Participacao marca(7, "Presente"); marca.attach(12, 1000); repo.participacoes.push_back(marca); }
    Colecao<IParticipacao, Participacao> lista;
    servico.query(FiltroHistorico(Data(2020, 6, 1), Data(2020, 6, 30), 7), lista, idAna);
    assert(lista.size() == 1 && lista.at(0).status() == "Presente");
}

void unit_ServicoPresenca_query_historicoInterface(void) {
    Repositorio& repo = Repositorio::instance();
    repo.clear();
    Usuario chefe(2, DadosUsuario("Carlos", Data(1980, 1, 1), "UEL", "Chefe Escotista", 2));
    Usuario ana(7, DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2));
    ServicoPresenca servico{Repositorio::instance()};
    Sessao sessaoChefe(chefe);
    Sessao sessaoAna(ana);
    int idAna = servico.add(sessaoAna);
    repo.usuarios.push_back(chefe);
    repo.usuarios.push_back(ana);
    Atividade atividade12(12, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 2, "Confirmada");
    atividade12.enroll(7);
    repo.atividades.push_back(atividade12);
    { Participacao marca(7, "Presente"); marca.attach(12, 1000); repo.participacoes.push_back(marca); }
    IServicoPresenca& api = servico;
    Colecao<IParticipacao, Participacao> registros;
    const bool ok = api.query(FiltroHistorico(Data(2020, 6, 1), Data(2020, 6, 30), 7), registros, idAna);
    assert(ok && registros.size() == 1 && registros.at(0).activityId() == 12);
}

void unit_ServicoPresenca_collect(void) {
    Repositorio& repo = Repositorio::instance();
    repo.clear();
    Usuario chefe(2, DadosUsuario("Carlos", Data(1980, 1, 1), "UEL", "Chefe Escotista", 2));
    Usuario ana(7, DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2));
    ServicoPresenca servico{Repositorio::instance()};
    Sessao sessaoChefe(chefe);
    Sessao sessaoAna(ana);
    int idAna = servico.add(sessaoAna);
    repo.usuarios.push_back(chefe);
    repo.usuarios.push_back(ana);
    Atividade atividade12(12, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 2, "Confirmada");
    atividade12.enroll(7);
    repo.atividades.push_back(atividade12);
    { Participacao marca(7, "Presente"); marca.attach(12, 1000); repo.participacoes.push_back(marca); }
    repo.atividades.push_back(Atividade(13, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 2, "Cancelada"));
    { Participacao marca(7, "Ausente"); marca.attach(13, 1000); repo.participacoes.push_back(marca); }
    Colecao<IParticipacao, Participacao> lista;
    servico.query(FiltroHistorico(Data(2020, 6, 1), Data(2020, 6, 30), 7), lista, idAna);
    assert(lista.size() == 1 && lista.at(0).activityId() == 12);
}

void unit_ServicoPresenca_attendancePercentage(void) {
    Repositorio& repo = Repositorio::instance();
    repo.clear();
    Usuario chefe(2, DadosUsuario("Carlos", Data(1980, 1, 1), "UEL", "Chefe Escotista", 2));
    Usuario ana(7, DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2));
    ServicoPresenca servico{Repositorio::instance()};
    Sessao sessaoChefe(chefe);
    Sessao sessaoAna(ana);
    int idAna = servico.add(sessaoAna);
    repo.usuarios.push_back(chefe);
    repo.usuarios.push_back(ana);
    Atividade atividade12(12, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 2, "Confirmada");
    atividade12.enroll(7);
    repo.atividades.push_back(atividade12);
    repo.atividades.push_back(Atividade(13, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 2, "Realizada"));
    { Participacao marca(7, "Atraso"); marca.attach(12, 1000); repo.participacoes.push_back(marca); }
    { Participacao marca(7, "Ausente"); marca.attach(13, 1000); repo.participacoes.push_back(marca); }
    double percentual = -1.0;
    const bool ok = servico.attendancePercentage(FiltroHistorico(Data(2020, 6, 1), Data(2020, 6, 30), 7), percentual, idAna);
    assert(ok && percentual == 50.0);
}

void unit_ServicoPresenca_attendancePercentage_interface(void) {
    Repositorio& repo = Repositorio::instance();
    repo.clear();
    Usuario chefe(2, DadosUsuario("Carlos", Data(1980, 1, 1), "UEL", "Chefe Escotista", 2));
    Usuario ana(7, DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2));
    ServicoPresenca servico{Repositorio::instance()};
    Sessao sessaoChefe(chefe);
    Sessao sessaoAna(ana);
    int idAna = servico.add(sessaoAna);
    repo.usuarios.push_back(chefe);
    repo.usuarios.push_back(ana);
    Atividade atividade12(12, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 2, "Confirmada");
    atividade12.enroll(7);
    repo.atividades.push_back(atividade12);
    repo.atividades.push_back(Atividade(13, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 2, "Realizada"));
    { Participacao marca(7, "Atraso"); marca.attach(12, 1000); repo.participacoes.push_back(marca); }
    { Participacao marca(7, "Ausente"); marca.attach(13, 1000); repo.participacoes.push_back(marca); }
    double percentual = -1.0;
    IServicoPresenca& api = servico;
    const bool ok = api.attendancePercentage(FiltroHistorico(Data(2020, 6, 1), Data(2020, 6, 30), 7), percentual, idAna);
    assert(ok && percentual == 50.0);
    percentual = -1.0;
    const bool negado = api.attendancePercentage(FiltroHistorico(Data(2020, 6, 1), Data(2020, 6, 30), 7), percentual, -1);
    assert(!negado && percentual == -1.0);
}

void unit_ServicoPresenca_generatePendingAlerts(void) {
    Repositorio& repo = Repositorio::instance();
    repo.clear();
    Usuario chefe(2, DadosUsuario("Carlos", Data(1980, 1, 1), "UEL", "Chefe Escotista", 2));
    Usuario ana(7, DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2));
    Usuario sistema(0, DadosUsuario("Sistema", Data(), "UEL", "Sistema", 0));
    ServicoPresenca servico{Repositorio::instance()};
    Sessao sessaoChefe(chefe);
    Sessao sessaoSistema(sistema);
    int idChefe = servico.add(sessaoChefe);
    int idSistema = servico.add(sessaoSistema);
    repo.usuarios.push_back(chefe);
    repo.usuarios.push_back(ana);
    Atividade atividade12(12, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 2, "Confirmada");
    atividade12.enroll(7);
    repo.atividades.push_back(atividade12);
    repo.justificativas.push_back(Justificativa(20, 7, 12, 2));
    const bool negado = servico.generatePendingAlerts(idChefe);
    assert(!negado && repo.alertCount() == 0);
    const bool ok = servico.generatePendingAlerts(idSistema);
    assert(ok && repo.alertCount() == 1);
    assert(repo.alertAt(0).recipientId() == 2 && repo.alertAt(0).justificationId() == 20);
}

void unit_ServicoPresenca_query_alerta(void) {
    Repositorio& repo = Repositorio::instance();
    repo.clear();
    Usuario chefe(2, DadosUsuario("Carlos", Data(1980, 1, 1), "UEL", "Chefe Escotista", 2));
    Usuario ana(7, DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2));
    ServicoPresenca servico{Repositorio::instance()};
    Sessao sessaoChefe(chefe);
    int idChefe = servico.add(sessaoChefe);
    repo.usuarios.push_back(chefe);
    repo.usuarios.push_back(ana);
    Atividade atividade12(12, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 2, "Confirmada");
    atividade12.enroll(7);
    repo.atividades.push_back(atividade12);
    repo.justificativas.push_back(Justificativa(20, 7, 12, 2));
    repo.alertas.push_back(Alerta(2, 20));
    Colecao<IAlerta, Alerta> lista;
    servico.query(FiltroAlerta(), lista, idChefe);
    assert(lista.size() == 1 && lista.at(0).justificationId() == 20);
}

void unit_ServicoPresenca_query_alertaInterface(void) {
    Repositorio& repo = Repositorio::instance();
    repo.clear();
    Usuario chefe(2, DadosUsuario("Carlos", Data(1980, 1, 1), "UEL", "Chefe Escotista", 2));
    Usuario ana(7, DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2));
    ServicoPresenca servico{Repositorio::instance()};
    Sessao sessaoChefe(chefe);
    int idChefe = servico.add(sessaoChefe);
    repo.usuarios.push_back(chefe);
    repo.usuarios.push_back(ana);
    Atividade atividade12(12, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 2, "Confirmada");
    atividade12.enroll(7);
    repo.atividades.push_back(atividade12);
    repo.justificativas.push_back(Justificativa(20, 7, 12, 2));
    repo.alertas.push_back(Alerta(2, 20));
    IServicoPresenca& api = servico;
    Colecao<IAlerta, Alerta> lista;
    const bool ok = api.query(FiltroAlerta(), lista, idChefe);
    assert(ok && lista.size() == 1 && lista.at(0).recipientId() == 2);
}

void unit_ServicoPresenca_collectAlerts(void) {
    Repositorio& repo = Repositorio::instance();
    repo.clear();
    Usuario chefe(2, DadosUsuario("Carlos", Data(1980, 1, 1), "UEL", "Chefe Escotista", 2));
    Usuario ana(7, DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2));
    ServicoPresenca servico{Repositorio::instance()};
    Sessao sessaoChefe(chefe);
    int idChefe = servico.add(sessaoChefe);
    repo.usuarios.push_back(chefe);
    repo.usuarios.push_back(ana);
    Atividade atividade12(12, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 2, "Confirmada");
    atividade12.enroll(7);
    repo.atividades.push_back(atividade12);
    repo.justificativas.push_back(Justificativa(20, 7, 12, 2));
    repo.alertas.push_back(Alerta(2, 20));
    repo.justificativas[0].setStatus("Aceita");
    Colecao<IAlerta, Alerta> lista;
    servico.query(FiltroAlerta(), lista, idChefe);
    assert(lista.size() == 0);
}

void unit_ServicoPresenca_canManage(void) {
    Repositorio& repo = Repositorio::instance();
    repo.clear();
    Usuario chefe(2, DadosUsuario("Carlos", Data(1980, 1, 1), "UEL", "Chefe Escotista", 2));
    Usuario ana(7, DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2));
    ServicoPresenca servico{Repositorio::instance()};
    Sessao sessaoChefe(chefe);
    Sessao sessaoAna(ana);
    int idAna = servico.add(sessaoAna);
    repo.usuarios.push_back(chefe);
    repo.usuarios.push_back(ana);
    Atividade atividade12(12, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 2, "Confirmada");
    atividade12.enroll(7);
    repo.atividades.push_back(atividade12);
    Colecao<IUsuario, Usuario> lista;
    servico.listMembers(12, lista, idAna);
    assert(lista.size() == 0);
}

void unit_ServicoPresenca_contains(void) {
    Repositorio& repo = Repositorio::instance();
    repo.clear();
    Usuario chefe(2, DadosUsuario("Carlos", Data(1980, 1, 1), "UEL", "Chefe Escotista", 2));
    Usuario ana(7, DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2));
    ServicoPresenca servico{Repositorio::instance()};
    Sessao sessaoChefe(chefe);
    int idChefe = servico.add(sessaoChefe);
    repo.usuarios.push_back(chefe);
    repo.usuarios.push_back(ana);
    Atividade atividade12(12, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 2, "Confirmada");
    atividade12.enroll(7);
    repo.atividades.push_back(atividade12);
    const bool ok = servico.record(12, Participacao(8, "Ausente"), idChefe);
    assert(!ok && repo.participationCount() == 0);
}

void unit_ServicoPresenca_isRecorded(void) {
    Repositorio& repo = Repositorio::instance();
    repo.clear();
    Usuario chefe(2, DadosUsuario("Carlos", Data(1980, 1, 1), "UEL", "Chefe Escotista", 2));
    Usuario ana(7, DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2));
    ServicoPresenca servico{Repositorio::instance()};
    Sessao sessaoChefe(chefe);
    int idChefe = servico.add(sessaoChefe);
    repo.usuarios.push_back(chefe);
    repo.usuarios.push_back(ana);
    Atividade atividade12(12, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 2, "Confirmada");
    atividade12.enroll(7);
    repo.atividades.push_back(atividade12);
    { Participacao marca(7, "Presente"); marca.attach(12, 1000); repo.participacoes.push_back(marca); }
    const bool ok = servico.record(12, Participacao(7, "Ausente"), idChefe);
    assert(!ok && repo.participationCount() == 1);
    assert(repo.participationAt(0).status() == "Presente");
}

void unit_ServicoPresenca_alertExists(void) {
    Repositorio& repo = Repositorio::instance();
    repo.clear();
    Usuario chefe(2, DadosUsuario("Carlos", Data(1980, 1, 1), "UEL", "Chefe Escotista", 2));
    Usuario ana(7, DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2));
    Usuario sistema(0, DadosUsuario("Sistema", Data(), "UEL", "Sistema", 0));
    ServicoPresenca servico{Repositorio::instance()};
    Sessao sessaoChefe(chefe);
    Sessao sessaoSistema(sistema);
    int idSistema = servico.add(sessaoSistema);
    repo.usuarios.push_back(chefe);
    repo.usuarios.push_back(ana);
    Atividade atividade12(12, DadosAtividade("Trilha", Data(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Trilha curta"), 2, "Confirmada");
    atividade12.enroll(7);
    repo.atividades.push_back(atividade12);
    repo.justificativas.push_back(Justificativa(20, 7, 12, 2));
    repo.alertas.push_back(Alerta(2, 20));
    const bool ok = servico.generatePendingAlerts(idSistema);
    assert(ok && repo.alertCount() == 1);
}

void run_unit_test_ServicoPresenca(void) {
    std::cout << "\n=== UNITARIOS: ServicoPresenca ===" << std::endl;
    unit_ServicoPresenca_listMembers();
    unit_ServicoPresenca_listMembers_interface();
    unit_ServicoPresenca_listMembersInto();
    unit_ServicoPresenca_record();
    unit_ServicoPresenca_record_interface();
    unit_ServicoPresenca_record_lista();
    unit_ServicoPresenca_record_listaInterface();
    unit_ServicoPresenca_recordList();
    unit_ServicoPresenca_recordingTime();
    unit_ServicoPresenca_query_historico();
    unit_ServicoPresenca_query_historicoInterface();
    unit_ServicoPresenca_collect();
    unit_ServicoPresenca_attendancePercentage();
    unit_ServicoPresenca_attendancePercentage_interface();
    unit_ServicoPresenca_generatePendingAlerts();
    unit_ServicoPresenca_query_alerta();
    unit_ServicoPresenca_query_alertaInterface();
    unit_ServicoPresenca_collectAlerts();
    unit_ServicoPresenca_canManage();
    unit_ServicoPresenca_contains();
    unit_ServicoPresenca_isRecorded();
    unit_ServicoPresenca_alertExists();
    std::cout << "[OK] ServicoPresenca\n";
}
