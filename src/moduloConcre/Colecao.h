#ifndef COLECAO_H
#define COLECAO_H
#include <vector>
#include "../../include/IColecao.h"
#include "../../include/IIterador.h"

using namespace std;

template <class T, class Valor = T> class Colecao;

/**
  @brief Percorre uma Colecao (ou qualquer IColecao), elemento por elemento, sem conhecer o domínio do cliente.
  Atributos: colecao_ (coleção que está sendo percorrida) e pos_ (posição do próximo elemento a ser devolvido).
 
  Uso típico: enquanto hasNext() for verdadeiro, chame next() para obter o próximo elemento.
  É uma classe de valor: cópia rasa é segura, pois só guarda o ponteiro da coleção e a posição.

  @tparam T Tipo dos elementos da coleção percorrida.
 */
template <class T>
class Iterador : public IIterador<T> {
public:
    /**
      @brief Construtor padrão. Cria um iterador sem coleção associada (hasNext() devolve false).
     */
    Iterador();

    /**
      @brief Cria um iterador posicionado no primeiro elemento da coleção.
     
      @param colecao Coleção que será percorrida (deve continuar existindo durante a iteração).
     */
    explicit Iterador(const IColecao<T>* colecao);

    /**
      @brief Construtor de cópia.
     
      @param outro Iterador que será copiado (mantém a mesma coleção e a mesma posição).
     */
    Iterador(const Iterador& outro);

    /**
      @brief Atribui a coleção e a posição de outro iterador a este.
     
      @param outro Iterador cujos dados serão copiados.
      @return Referência para este iterador.
     */
    Iterador& operator=(const Iterador& outro);

    /**
         @brief Destrutor.
     */
    virtual ~Iterador();

    /**
      @brief Verifica se ainda existem elementos a percorrer.
     
      @return true se há um próximo elemento; false se a coleção acabou ou não há coleção associada.
     */
    bool hasNext() const override;

    /**
      @brief Devolve o elemento atual e avança para o próximo.
     
      @return Referência constante para o elemento atual.
      @throw std::out_of_range Se não houver mais elementos (chame hasNext() antes).
     */
    const T& next() override;

private:
    friend void unit_Iterador_operator_assign(void);   // teste unitario acessa o estado privado
    friend void unit_Iterador_hasNext(void);   // teste unitario acessa o estado privado
    friend void unit_Iterador_next(void);   // teste unitario acessa o estado privado
    friend void unit_Colecao_iterator(void);   // teste unitario acessa o estado privado
    /** @brief Coleção que está sendo percorrida. */
    const IColecao<T>* colecao_;
    int pos_;
};

/**
  @brief Coleção concreta de elementos, que mantém a ordem de inserção e é acessada por posição.
  Atributo: itens_ (cópias dos elementos, na ordem de inserção; a coleção é dona das cópias e as destrói).
 
  Implementa IColecao<T>. Ao copiar a coleção, copia seus elementos pela mesma regra usada por add().
  @tparam T Tipo exposto por IColecao e pelo iterador.
  @tparam Valor Tipo concreto armazenado por valor; as cópias pertencem à coleção.
 */
template <class T, class Valor>
class Colecao : public IColecao<T> {
public:
    /**
      @brief Construtor padrão. Cria uma coleção vazia.
     */
    Colecao();

    /**
      @brief Construtor de cópia (cada elemento é copiado).
     
      @param outro Coleção cujos elementos serão copiados.
      @throw std::bad_alloc Se faltar memória.
     */
    Colecao(const Colecao& outro);

    /**
      @brief Substitui o conteúdo desta coleção pelo de outra (cópia profunda).
     
      @param outro Coleção cujos elementos serão copiados.
      @return Referência para esta coleção.
      @throw std::bad_alloc Se faltar memória; nesse caso esta coleção não muda.
     */
    Colecao& operator=(const Colecao& outro);

    /**
      @brief Destrutor. Destrói as cópias guardadas.
     */
    virtual ~Colecao();

    /**
      @brief Adiciona uma cópia do elemento ao final da coleção.
     
      @param item Elemento que será copiado para a coleção.
      @throw std::bad_alloc Se faltar memória para guardar o elemento.
     */
    void add(const T& item) override;

    /**
      @brief Substitui o elemento de uma posição existente por uma cópia de @p item.
     
      @param indice Posição (começando em 0) do elemento que será substituído.
      @param item Novo elemento que ocupará a posição.
      @throw std::out_of_range Se @p indice não for uma posição válida.
     */
    void set(int indice, const T& item) override;

    /**
      @brief Cria um iterador para percorrer a coleção do primeiro ao último elemento.
      Não faz parte de IColecao: o iterador é um objeto de valor, criado na pilha de quem percorre.
     
      @return Iterador posicionado no primeiro elemento.
     */
    Iterador<T> iterator() const;

    /**
      @brief Informa quantos elementos a coleção possui.
     
      @return Quantidade de elementos (0 se estiver vazia).
     */
    int size() const override;

    /**
      @brief Obtém o elemento de uma posição.
     
      @param indice Posição (começando em 0) do elemento desejado.
      @return Referência constante para o elemento.
      @throw std::out_of_range Se @p indice não for uma posição válida.
     */
    const T& at(int indice) const override;

private:
    friend void unit_Colecao_operator_assign(void);   // teste unitario acessa o estado privado
    friend void unit_Colecao_add(void);   // teste unitario acessa o estado privado
    friend void unit_Colecao_set(void);   // teste unitario acessa o estado privado
    friend void unit_Colecao_iterator(void);   // teste unitario acessa o estado privado
    friend void unit_Colecao_size(void);   // teste unitario acessa o estado privado
    friend void unit_Colecao_at(void);   // teste unitario acessa o estado privado
    friend void unit_Iterador_operator_assign(void);   // teste unitario acessa o estado privado
    friend void unit_Iterador_hasNext(void);   // teste unitario acessa o estado privado
    friend void unit_Iterador_next(void);   // teste unitario acessa o estado privado
    vector<Valor> itens_;
};

#endif 
