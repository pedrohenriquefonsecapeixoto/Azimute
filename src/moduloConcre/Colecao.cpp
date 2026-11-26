#include "Colecao.h"
#include "Entidades.h"
#include "Usuario.h"
#include <stdexcept>

template <class T>
Iterador<T>::Iterador() : colecao_(nullptr), pos_(0) {}

template <class T>
Iterador<T>::Iterador(const IColecao<T>* colecao) : colecao_(colecao), pos_(0) {}

template <class T>
Iterador<T>::Iterador(const Iterador<T>& outro) : IIterador<T>(outro), colecao_(outro.colecao_), pos_(outro.pos_) {}

template <class T>
Iterador<T>& Iterador<T>::operator=(const Iterador<T>& outro) {
    if (this != &outro) {
        colecao_ = outro.colecao_;
        pos_ = outro.pos_;
    }
    return *this;
}

template <class T>
Iterador<T>::~Iterador() {}

template <class T>
bool Iterador<T>::hasNext() const {
    return colecao_ && pos_ < colecao_->size();
}

template <class T>
const T& Iterador<T>::next() {
    if (!hasNext()) throw out_of_range("Iterador::next sem elemento");
    return colecao_->at(pos_++);
}

template <class T, class Valor>
Colecao<T, Valor>::Colecao() {}

// Copia profunda: o vector copia cada T pelo construtor de copia de T; se faltar memoria, nada muda.
template <class T, class Valor>
Colecao<T, Valor>::Colecao(const Colecao<T, Valor>& outro) : IColecao<T>(outro), itens_(outro.itens_) {}

template <class T, class Valor>
Colecao<T, Valor>& Colecao<T, Valor>::operator=(const Colecao<T, Valor>& outro) {
    if (this != &outro) {
        Colecao<T, Valor> copia(outro);   // se falhar, esta colecao nao muda
        itens_.swap(copia.itens_);
    }
    return *this;
}

template <class T, class Valor>
Colecao<T, Valor>::~Colecao() {}

template <class T, class Valor>
void Colecao<T, Valor>::add(const T& item) {
    itens_.push_back(item);
}

template <class T, class Valor>
void Colecao<T, Valor>::set(int indice, const T& item) {
    itens_.at(indice) = item;
}

template <class T, class Valor>
Iterador<T> Colecao<T, Valor>::iterator() const {
    return Iterador<T>(this);
}

template <class T, class Valor>
int Colecao<T, Valor>::size() const {
    return (int)itens_.size();
}

template <class T, class Valor>
const T& Colecao<T, Valor>::at(int indice) const {
    return itens_.at(indice);
}

template <>
void Colecao<IAtividade, Atividade>::add(const IAtividade& item) {
    Atividade copia;
    copia = item;
    itens_.push_back(copia);
}

template <>
void Colecao<IUsuario, Usuario>::add(const IUsuario& item) {
    Usuario copia;
    copia = item;
    itens_.push_back(copia);
}

template <>
void Colecao<IAlerta, Alerta>::add(const IAlerta& item) {
    itens_.push_back(Alerta(item.recipientId(), item.justificationId()));
}

template <>
void Colecao<IAlerta, Alerta>::set(int indice, const IAlerta& item) {
    itens_.at(indice) = Alerta(item.recipientId(), item.justificationId());
}

template <>
void Colecao<IParticipacao, Participacao>::add(const IParticipacao& item) {
    itens_.push_back(Participacao(item));
}

template <>
void Colecao<IParticipacao, Participacao>::set(int indice, const IParticipacao& item) {
    itens_.at(indice) = Participacao(item);
}

// Instanciações usadas pelo projeto; as coleções são donas dos valores.
template class Colecao<const Sessao*>;
template class Iterador<const Sessao*>;
template class Colecao<Usuario>;
template class Iterador<Usuario>;
template class Colecao<Participacao>;
template class Iterador<Participacao>;
template class Colecao<Atividade>;
template class Iterador<Atividade>;
template class Colecao<Alerta>;
template class Iterador<Alerta>;
template class Colecao<IUsuario, Usuario>;
template class Iterador<IUsuario>;
template class Colecao<IAtividade, Atividade>;
template class Iterador<IAtividade>;
template class Colecao<IParticipacao, Participacao>;
template class Iterador<IParticipacao>;
template class Colecao<IAlerta, Alerta>;
template class Iterador<IAlerta>;
