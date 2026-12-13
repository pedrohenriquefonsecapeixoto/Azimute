#include "unit_Repositorio.h"
#include "unit_Data.h"
#include "unit_DadosUsuario.h"
#include "unit_DadosAtividade.h"
#include "unit_FiltroAtividade.h"
#include "unit_FiltroHistorico.h"
#include "unit_FiltroAlerta.h"
#include "unit_Usuario.h"
#include "unit_Sessao.h"
#include "unit_Atividade.h"
#include "unit_Participacao.h"
#include "unit_Justificativa.h"
#include "unit_Alerta.h"
#include "unit_Colecao.h"
#include "unit_Iterador.h"
#include "unit_Fabrica.h"
#include "unit_Servico.h"
#include "unit_ServicoUsuarios.h"
#include "unit_ServicoAtividades.h"
#include "unit_ServicoPresenca.h"
#include "unit_Frequencia.h"
#include "unit_tests.h"
#include <iostream>

int main() {
    run_unit_test_Repositorio();
    run_unit_test_Data();
    run_unit_test_DadosUsuario();
    run_unit_test_DadosAtividade();
    run_unit_test_FiltroAtividade();
    run_unit_test_FiltroHistorico();
    run_unit_test_FiltroAlerta();
    run_unit_test_Usuario();
    run_unit_test_Sessao();
    run_unit_test_Atividade();
    run_unit_test_Participacao();
    run_unit_test_Justificativa();
    run_unit_test_Alerta();
    run_unit_test_Colecao();
    run_unit_test_Iterador();
    run_unit_test_Fabrica();
    run_unit_test_Servico();
    run_unit_test_ServicoUsuarios();
    run_unit_test_ServicoAtividades();
    run_unit_test_ServicoPresenca();
    run_unit_test_Frequencia();
    run_unit_test_globals();
    std::cout << "\nUNITARIOS: OK\n";
    return 0;
}
