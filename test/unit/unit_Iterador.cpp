#include "unit_Iterador.h"
#undef NDEBUG
#include <cassert>
#include <iostream>
#include <stdexcept>
#include <type_traits>
#include "Colecao.h"
#include "Repositorio.h"

// Coleção e posição internas são lidas/escritas direto (as funções de teste são friend de Iterador e Colecao):
// o teste não usa Colecao::add para montar a lista.

void unit_Iterador_operator_assign(void) {
    Colecao<Alerta> lista;
    lista.itens_.push_back(Alerta(1, 20));
    lista.itens_.push_back(Alerta(2, 21));
    Iterador<Alerta> i(&lista);
    i.pos_ = 1;
    Iterador<Alerta> destino;
    Iterador<Alerta>& retorno = (destino = i);
    i.pos_ = 2;
    assert(&retorno == &destino);
    assert(destino.colecao_ == &lista && destino.pos_ == 1);
}

void unit_Iterador_hasNext(void) {
    Colecao<Alerta> lista;
    lista.itens_.push_back(Alerta(1, 20));
    lista.itens_.push_back(Alerta(2, 21));
    Iterador<Alerta> i(&lista);
    assert(i.hasNext());
    i.pos_ = 1;
    assert(i.hasNext());
    i.pos_ = 2;
    assert(!i.hasNext());
    Iterador<Alerta> semColecao;
    assert(!semColecao.hasNext());
}

void unit_Iterador_next(void) {
    Colecao<Alerta> lista;
    lista.itens_.push_back(Alerta(1, 20));
    lista.itens_.push_back(Alerta(2, 21));
    Iterador<Alerta> i(&lista);
    const int primeiro = i.next().justificationId();
    assert(primeiro == 20 && i.pos_ == 1);
    const int segundo = i.next().justificationId();
    assert(segundo == 21 && i.pos_ == 2);
    { bool lancou = false; try { i.next(); } catch (const std::out_of_range&) { lancou = true; } assert(lancou); }
}

void run_unit_test_Iterador(void) {
    std::cout << "\n=== UNITARIOS: Iterador ===" << std::endl;
    unit_Iterador_operator_assign();
    unit_Iterador_hasNext();
    unit_Iterador_next();
    std::cout << "[OK] Iterador\n";
}
