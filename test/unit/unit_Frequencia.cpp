#include "unit_Frequencia.h"
#include "IFabrica.h"
#undef NDEBUG
#include <cassert>
#include <iostream>

void run_unit_test_Frequencia(void) {
    auto& fabrica = IFabrica::createFabrica();
    auto& repo = fabrica.repositorio();
    repo.clear();
    auto& dia = fabrica.createData(2026, 10, 3);
    auto& jovem = fabrica.createUsuario(7, fabrica.createDadosUsuario("Ana", dia, "UEL", "Jovem", 2));
    repo.addUser(jovem);
    auto& dados = fabrica.createDadosAtividade("Trilha", dia, "08:00", "Sede", "Evento", "Escoteiro");
    auto& registros = fabrica.createColecaoParticipacao();
    for (const char* situacao : {"Presente", "Atraso", "Ausente", "Presente"}) {
        int id = repo.newId();
        repo.addActivity(fabrica.createAtividade(id, dados, 2, "Realizada"));
        auto& registro = fabrica.createParticipacao(jovem.id(), situacao);
        registro.attach(id, 1000);
        registros.add(registro);
    }
    repo.addParticipation(registros);

    static FrequenciaDeTeste parcial(0.5);
    auto& presenca = fabrica.createServicoPresenca();
    int sessao = presenca.add(fabrica.createSessao(jovem));
    auto& filtro = fabrica.createFiltroHistorico(dia, dia, jovem.id());
    double percentual = 0.0;
    assert(presenca.attendancePercentage(filtro, percentual, sessao) && percentual == 75.0);
    presenca.setCalculo(parcial);
    assert(presenca.attendancePercentage(filtro, percentual, sessao) && percentual == 62.5);
    repo.clear();
    std::cout << "[OK] Frequencia" << std::endl;
}
