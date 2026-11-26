#include "unit_Data.h"
#undef NDEBUG
#include <cassert>
#include <iostream>
#include <stdexcept>
#include <type_traits>
#include "Colecao.h"
#include "Repositorio.h"
#include <ctime>

void unit_Data_operator_assign(void) {
    Data origem(2024, 2, 29);
    Data destino;
    Data& retorno = (destino = origem);
    assert(&retorno == &destino);
    assert(destino.year() == 2024);
    assert(destino.month() == 2);
    assert(destino.day() == 29);
}

void unit_Data_year(void) {
    const Data valor(2024, 2, 29);
    assert(valor.year() == 2024);
}

void unit_Data_month(void) {
    const Data valor(2024, 2, 29);
    assert(valor.month() == 2);
}

void unit_Data_day(void) {
    const Data valor(2024, 2, 29);
    assert(valor.day() == 29);
}

void unit_Data_valid(void) {
    assert(Data(2000, 2, 29).valid());
    assert(!Data(1900, 2, 29).valid());
    assert(Data(2024, 2, 29).valid());
    assert(!Data(2023, 2, 29).valid());
    assert(!Data(2024, 4, 31).valid());
    assert(!Data(0, 1, 1).valid());
    assert(!Data(2024, 13, 1).valid());
    assert(!Data(2024, 1, 0).valid());
}

void unit_Data_operator_lessEqual(void) {
    const Data a(2024, 12, 31), b(2025, 1, 1);
    assert(a <= a);
    assert(a <= b);
    assert(!(b <= a));
}

void unit_Data_operator_equal(void) {
    const Data a(2024, 10, 2);
    assert(a == Data(2024, 10, 2));
    assert(!(a == Data(2024, 2, 10)));
}

void unit_Data_lessOrEqual(void) {
    const Data a(2024, 1, 31), b(2024, 2, 1);
    const IData& data = a;
    assert(data.lessOrEqual(a));
    assert(data.lessOrEqual(b));
    assert(!b.lessOrEqual(data));
}

void unit_Data_equals(void) {
    const Data a(2024, 6, 1);
    const IData& data = a;
    assert(data.equals(Data(2024, 6, 1)));
    assert(!data.equals(Data(2024, 6, 2)));
}

void unit_Data_today(void) {
    const auto antes = std::time(nullptr);
    const Data hoje = Data::today();
    const auto depois = std::time(nullptr);
    // Também funciona se o relógio passar da meia-noite durante a chamada.
    const auto local = [](std::time_t t) {
        const std::tm calendario = *std::localtime(&t);
        return Data(calendario.tm_year + 1900, calendario.tm_mon + 1, calendario.tm_mday);
    };
    assert(hoje == local(antes) || hoje == local(depois));
}

void run_unit_test_Data(void) {
    std::cout << "\n=== UNITARIOS: Data ===" << std::endl;
    unit_Data_operator_assign();
    unit_Data_year();
    unit_Data_month();
    unit_Data_day();
    unit_Data_valid();
    unit_Data_operator_lessEqual();
    unit_Data_operator_equal();
    unit_Data_lessOrEqual();
    unit_Data_equals();
    unit_Data_today();
    std::cout << "[OK] Data\n";
}
