#include "unit_Fabrica.h"
#undef NDEBUG
#include <cassert>
#include <iostream>
#include <string>
#include "Fabrica.h"
#include "Colecao.h"
#include "Repositorio.h"
#include "ServicoUsuarios.h"
#include "ServicoAtividades.h"
#include "ServicoPresenca.h"

void unit_Fabrica_createData(void) {
    Fabrica f;
    IData& d = f.createData(2026, 10, 3);
    IData& outra = f.createData(2026, 10, 3);
    assert(&outra != &d);
    assert(d.year() == 2026 && d.month() == 10 && d.day() == 3 && d.valid());
    assert(!f.createData(2012, 2, 30).valid());   // a fabrica nao valida
    assert(dynamic_cast<Data*>(&d) != nullptr);
}

void unit_Fabrica_createDadosUsuario(void) {
    Fabrica f;
    IDadosUsuario& vazios = f.createDadosUsuario();
    assert(vazios.name().empty());
    IDadosUsuario& d = f.createDadosUsuario("Ana", f.createData(2012, 5, 20), "UEL", "Jovem", 2);
    assert(d.name() == "Ana" && d.birth().equals(Data(2012, 5, 20)) && d.bond() == "UEL" && d.role() == "Jovem" && d.sectionId() == 2);
    assert(dynamic_cast<DadosUsuario*>(&d) != nullptr);
}

void unit_Fabrica_createDadosAtividade(void) {
    Fabrica f;
    IDadosAtividade& sem = f.createDadosAtividade("Trilha", f.createData(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro");
    assert(sem.title() == "Trilha" && sem.startTime() == "08:30" && sem.place() == "Parque" && sem.type() == "Passeio"
           && sem.branch() == "Escoteiro" && sem.description().empty() && sem.date().equals(Data(2020, 6, 10)));
    IDadosAtividade& com = f.createDadosAtividade("Trilha", f.createData(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro", "Curta");
    assert(com.description() == "Curta");
    assert(dynamic_cast<DadosAtividade*>(&com) != nullptr);
}

void unit_Fabrica_createUsuario(void) {
    Fabrica f;
    IUsuario& vazio = f.createUsuario();
    assert(vazio.id() == 0);
    IUsuario& u = f.createUsuario(7, f.createDadosUsuario("Ana", f.createData(2012, 5, 20), "UEL", "Jovem", 2));
    assert(u.id() == 7 && u.details().name() == "Ana" && u.role() == "Jovem" && u.sectionId() == 2);
    vazio = u;   // operator= da interface
    assert(vazio.id() == 7);
    assert(dynamic_cast<Usuario*>(&u) != nullptr);
}

void unit_Fabrica_createSessao(void) {
    Fabrica f;
    IUsuario& u = f.createUsuario(7, f.createDadosUsuario("Ana", f.createData(2012, 5, 20), "UEL", "Jovem", 2));
    ISessao& s = f.createSessao(u);
    assert(&s.user() == &u);   // a sessao aponta para o usuario, sem copiar
    assert(dynamic_cast<Sessao*>(&s) != nullptr);
}

void unit_Fabrica_createAtividade(void) {
    Fabrica f;
    IAtividade& vazia = f.createAtividade();
    assert(vazia.id() == 0 && vazia.sectionId() == 0);
    IAtividade& a = f.createAtividade(12, f.createDadosAtividade("Trilha", f.createData(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro"), 2, "Confirmada");
    assert(a.id() == 12 && a.sectionId() == 2 && a.status() == "Confirmada" && a.details().title() == "Trilha");
    a.enroll(7);
    assert(a.members().size() == 1 && vazia.members().empty());
    assert(dynamic_cast<Atividade*>(&a) != nullptr);
}

void unit_Fabrica_createParticipacao(void) {
    Fabrica f;
    IParticipacao& p = f.createParticipacao(7, "Presente");
    assert(p.memberId() == 7 && p.status() == "Presente" && p.activityId() == 0 && p.recordedAt() == 0);
    p.attach(12, 1000);
    assert(p.activityId() == 12 && p.recordedAt() == 1000);
    assert(dynamic_cast<Participacao*>(&p) != nullptr);
}

void unit_Fabrica_createJustificativa(void) {
    Fabrica f;
    IJustificativa& pendente = f.createJustificativa(20, 7, 12, 2);
    assert(pendente.id() == 20 && pendente.memberId() == 7 && pendente.activityId() == 12 && pendente.sectionId() == 2 && pendente.status() == "Pendente");
    IJustificativa& aceita = f.createJustificativa(21, 7, 12, 2, "Aceita");
    assert(aceita.status() == "Aceita");
    aceita.setStatus("Recusada");
    assert(aceita.status() == "Recusada" && pendente.status() == "Pendente");
    assert(dynamic_cast<Justificativa*>(&aceita) != nullptr);
}

void unit_Fabrica_createAlerta(void) {
    Fabrica f;
    IAlerta& a = f.createAlerta(2, 20);
    assert(a.recipientId() == 2 && a.justificationId() == 20);
    assert(dynamic_cast<Alerta*>(&a) != nullptr);
}

void unit_Fabrica_createFiltroAtividade(void) {
    Fabrica f;
    IFiltroAtividade& periodo = f.createFiltroAtividade(f.createData(2026, 10, 1), f.createData(2026, 10, 31));
    assert(periodo.start().equals(Data(2026, 10, 1)) && periodo.end().equals(Data(2026, 10, 31)) && periodo.status().empty() && periodo.sectionId() == 0);
    IFiltroAtividade& situacao = f.createFiltroAtividade(f.createData(2026, 10, 1), f.createData(2026, 10, 31), "Confirmada");
    assert(situacao.status() == "Confirmada" && situacao.sectionId() == 0);
    IFiltroAtividade& completo = f.createFiltroAtividade(f.createData(2026, 10, 1), f.createData(2026, 10, 31), "Confirmada", 2);
    assert(completo.status() == "Confirmada" && completo.sectionId() == 2);
    assert(dynamic_cast<FiltroAtividade*>(&completo) != nullptr);
}

void unit_Fabrica_createFiltroHistorico(void) {
    Fabrica f;
    IFiltroHistorico& periodo = f.createFiltroHistorico(f.createData(2026, 10, 1), f.createData(2026, 10, 31));
    assert(periodo.start().equals(Data(2026, 10, 1)) && periodo.end().equals(Data(2026, 10, 31)) && periodo.memberId() == 0 && periodo.sectionId() == 0);
    IFiltroHistorico& membro = f.createFiltroHistorico(f.createData(2026, 10, 1), f.createData(2026, 10, 31), 7);
    assert(membro.memberId() == 7 && membro.sectionId() == 0);
    IFiltroHistorico& completo = f.createFiltroHistorico(f.createData(2026, 10, 1), f.createData(2026, 10, 31), 7, 2);
    assert(completo.memberId() == 7 && completo.sectionId() == 2);
    assert(dynamic_cast<FiltroHistorico*>(&completo) != nullptr);
}

void unit_Fabrica_createFiltroAlerta(void) {
    Fabrica f;
    IFiltroAlerta& a = f.createFiltroAlerta();
    IFiltroAlerta& b = f.createFiltroAlerta();
    assert(&a != &b);
    assert(dynamic_cast<FiltroAlerta*>(&a) != nullptr);
}

void unit_Fabrica_createColecao(void) {
    Fabrica f;
    IColecao<IUsuario>& usuarios = f.createColecaoUsuario();
    IColecao<IAtividade>& atividades = f.createColecaoAtividade();
    IColecao<IParticipacao>& participacoes = f.createColecaoParticipacao();
    IColecao<IAlerta>& alertas = f.createColecaoAlerta();
    assert(usuarios.size() == 0 && atividades.size() == 0 && participacoes.size() == 0 && alertas.size() == 0);
    participacoes.add(f.createParticipacao(7, "Presente"));
    alertas.add(f.createAlerta(2, 20));
    usuarios.add(f.createUsuario(7, f.createDadosUsuario("Ana", f.createData(2012, 5, 20), "UEL", "Jovem", 2)));
    atividades.add(f.createAtividade(12, f.createDadosAtividade("Trilha", f.createData(2020, 6, 10), "08:30", "Parque", "Passeio", "Escoteiro"), 2, "Confirmada"));
    assert(usuarios.size() == 1 && usuarios.at(0).id() == 7);
    assert(atividades.size() == 1 && atividades.at(0).id() == 12);
    assert(participacoes.size() == 1 && participacoes.at(0).memberId() == 7);
    assert(alertas.size() == 1 && alertas.at(0).recipientId() == 2);
}

void unit_Fabrica_createIterador(void) {
    Fabrica f;
    IColecao<IParticipacao>& lista = f.createColecaoParticipacao();
    lista.add(f.createParticipacao(7, "Presente"));
    lista.add(f.createParticipacao(8, "Atraso"));
    IIterador<IParticipacao>& it = f.createIteradorParticipacao(lista);
    assert(it.hasNext() && it.next().memberId() == 7);
    assert(it.hasNext() && it.next().memberId() == 8);
    assert(!it.hasNext());
    IColecao<IUsuario>& usuarios = f.createColecaoUsuario();
    IColecao<IAtividade>& atividades = f.createColecaoAtividade();
    IColecao<IAlerta>& alertas = f.createColecaoAlerta();
    alertas.add(f.createAlerta(2, 20));
    assert(!f.createIteradorUsuario(usuarios).hasNext());
    assert(!f.createIteradorAtividade(atividades).hasNext());
    assert(f.createIteradorAlerta(alertas).hasNext());
}

void unit_Fabrica_repositorio(void) {
    Fabrica f;
    assert(&f.repositorio() == &Repositorio::instance());   // o repositorio e unico e nao pertence a fabrica
}

void unit_Fabrica_createServico(void) {
    Fabrica f;
    IRepositorio& repo = f.repositorio();
    repo.clear();
    IUsuario& dirigente = f.createUsuario(1, f.createDadosUsuario("Dirigente", f.createData(1980, 1, 1), "UEL", "Dirigente da UEL", 0));
    ISessao& sessao = f.createSessao(dirigente);
    IServicoUsuarios& usuarios = f.createServicoUsuarios();
    int id = usuarios.add(sessao);
    IUsuario& saida = f.createUsuario();
    assert(usuarios.registrar(f.createDadosUsuario("Ana", f.createData(2012, 5, 20), "UEL", "Jovem", 2), saida, id) && saida.id() == 100);
    IServicoAtividades& atividades = f.createServicoAtividades();
    IServicoPresenca& presenca = f.createServicoPresenca();
    assert(atividades.add(sessao) == 0 && presenca.add(sessao) == 0);   // o primeiro id de sessao de cada servico e 0
    assert(dynamic_cast<ServicoUsuarios*>(&usuarios) != nullptr);
    assert(dynamic_cast<ServicoAtividades*>(&atividades) != nullptr);
    assert(dynamic_cast<ServicoPresenca*>(&presenca) != nullptr);
    repo.clear();
}

void unit_Fabrica_referencias_estaveis(void) {
    Fabrica f;
    IAlerta& primeiro = f.createAlerta(1, 1);
    for (int i = 2; i < 500; ++i) f.createAlerta(i, i);   // forca o vector interno a crescer
    assert(primeiro.recipientId() == 1 && primeiro.justificationId() == 1);   // a referencia continua valida
}

void unit_Fabrica_interface(void) {
    Fabrica concreta;
    IFabrica& f = concreta;
    IUsuario& u = f.createUsuario(7, f.createDadosUsuario("Ana", f.createData(2012, 5, 20), "UEL", "Jovem", 2));
    assert(u.id() == 7 && u.role() == "Jovem");
}

void run_unit_test_Fabrica(void) {
    std::cout << "\n=== UNITARIOS: Fabrica ===" << std::endl;
    unit_Fabrica_createData();
    unit_Fabrica_createDadosUsuario();
    unit_Fabrica_createDadosAtividade();
    unit_Fabrica_createUsuario();
    unit_Fabrica_createSessao();
    unit_Fabrica_createAtividade();
    unit_Fabrica_createParticipacao();
    unit_Fabrica_createJustificativa();
    unit_Fabrica_createAlerta();
    unit_Fabrica_createFiltroAtividade();
    unit_Fabrica_createFiltroHistorico();
    unit_Fabrica_createFiltroAlerta();
    unit_Fabrica_createColecao();
    unit_Fabrica_createIterador();
    unit_Fabrica_repositorio();
    unit_Fabrica_createServico();
    unit_Fabrica_referencias_estaveis();
    unit_Fabrica_interface();
    std::cout << "[OK] Fabrica\n";
}
