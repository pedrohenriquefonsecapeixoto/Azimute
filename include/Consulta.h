#ifndef CONSULTA_H
#define CONSULTA_H
#include "IConsulta.h"

template<class T, class F>
using Consulta = IConsulta<T, F>;
#endif
