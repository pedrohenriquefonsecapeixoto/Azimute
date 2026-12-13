#include "unit_Colecao.h"
#undef NDEBUG
#include <cassert>
#include <iostream>
#include <stdexcept>
#include <type_traits>
#include "Colecao.h"
#include "Repositorio.h"

// O estado interno (itens_) é lido e preparado direto (as funções de teste são friend de Colecao): nenhum teste
// usa add/set/at/size para preparar ou conferir o outro.

void unit_Colecao_operator_assign(void) {
    Colecao<Alerta> a, b;
    a.itens_.push_back(Alerta(2, 20));
    b.itens_.push_back(Alerta(4, 21));
    Colecao<Alerta>& retorno = (b = a);
    a.itens_[0] = Alerta(3, 22);
    assert(&retorno == &b);
    assert(b.itens_.size() == 1);
    assert(b.itens_[0].justificationId() == 20);       // cópia profunda
}

void unit_Colecao_add(void) {
    Colecao<Usuario> lista;
    Usuario original(7, DadosUsuario("Ana", Data(2012, 5, 20), "UEL A", "Jovem", 2));
    lista.add(original);
    original = Usuario();
    assert(lista.itens_.size() == 1);
    assert(lista.itens_[0].id() == 7);                 // guardou cópia
}

void unit_Colecao_set(void) {
    Colecao<Alerta> lista;
    lista.itens_.push_back(Alerta(2, 20));
    lista.set(0, Alerta(3, 21));
    assert(lista.itens_.size() == 1);
    assert(lista.itens_[0].recipientId() == 3);
    { bool lancou = false; try { lista.set(1, Alerta()); } catch (const std::out_of_range&) { lancou = true; } assert(lancou); }
}

void unit_Colecao_iterator(void) {
    Colecao<Alerta> lista;
    lista.itens_.push_back(Alerta(2, 20));
    Iterador<Alerta> i = lista.iterator();
    assert(i.colecao_ == &lista);
    assert(i.pos_ == 0);
}

void unit_Colecao_size(void) {
    Colecao<Alerta> lista;
    assert(lista.size() == 0);
    lista.itens_.push_back(Alerta());
    lista.itens_.push_back(Alerta());
    assert(lista.size() == 2);
}

void unit_Colecao_at(void) {
    Colecao<Alerta> lista;
    lista.itens_.push_back(Alerta(2, 20));
    lista.itens_.push_back(Alerta(3, 21));
    assert(lista.at(1).recipientId() == 3);
    { bool lancou = false; try { lista.at(-1); } catch (const std::out_of_range&) { lancou = true; } assert(lancou); }
    { bool lancou = false; try { lista.at(2); } catch (const std::out_of_range&) { lancou = true; } assert(lancou); }
}

void run_unit_test_Colecao(void) {
    std::cout << "\n=== UNITARIOS: Colecao ===" << std::endl;
    unit_Colecao_operator_assign();
    unit_Colecao_add();
    unit_Colecao_set();
    unit_Colecao_iterator();
    unit_Colecao_size();
    unit_Colecao_at();
    std::cout << "[OK] Colecao\n";
}
