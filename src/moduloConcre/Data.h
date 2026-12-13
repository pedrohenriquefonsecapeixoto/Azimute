#ifndef DATA_H
#define DATA_H
#include "../../include/IData.h"
#include "handleBodySemDebug.h"

/**
 * @brief Body (implementação) de Data no padrão Handle/Body do professor.
 * Guarda o estado; fica compartilhado entre as cópias do Handle e não é alterado
 * depois de criado (só init(), chamado pelo Handle logo depois de criá-lo).
 */
class DataBody : public Body {
public:
    DataBody();
    virtual ~DataBody();

    /** @brief Preenche o body recém-criado (usado só pelos construtores do Handle). */
    void init(int ano, int mes, int dia);

    int year() const;
    int month() const;
    int day() const;
    bool valid() const;
    bool lessOrEqual(const IData& outro) const;
    bool equals(const IData& outro) const;

private:
    DataBody(const DataBody&) = delete;
    DataBody& operator=(const DataBody&) = delete;

    int ano_;
    int mes_;
    int dia_;
};

/**
  @brief Representa uma data do calendário (ano, mês e dia).
  Atributos: ano_ (ano), mes_ (mês) e dia_ (dia).
 
  A classe apenas guarda os valores; usa valid() para saber se a data existe de fato no calendário.
 */
class Data : public IData, public Handle<DataBody> {
public:
    /**
       @brief Construtor padrão. Cria uma data zerada (0/0/0), que é considerada inválida por valid().
     */
    Data();

    /**
      @brief Cria uma data a partir de ano, mês e dia.
     
      Os valores não são validados aqui; use valid() para conferir.
     
      @param ano Ano da data (deve ser maior que zero para ser válida).
      @param mes Mês da data, de 1 (janeiro) a 12 (dezembro).
      @param dia Dia do mês, de 1 até o último dia do mês informado.
     */
    Data(int ano, int mes, int dia);

    /**
      @brief Construtor de cópia.
     
      @param outro Data que será copiada.
     */
    Data(const Data& outro);

    /**
      @brief Cria uma data copiando ano, mês e dia de qualquer IData.
     
      @param outro Data (interface) cujos valores serão copiados.
     */
    explicit Data(const IData& outro);

    /**
      @brief Atribui os valores de outra data a esta.
     
      @param outro Data cujos valores serão copiados.
      @return Referência para esta data, permitindo atribuições encadeadas.
     */
    Data& operator=(const Data& outro);

    /**
      @brief Destrutor.
     */
    virtual ~Data();

    /**
      @brief Informa o ano da data.
      @return Ano da data.
     */
    int year() const override;

    /**
      @brief Informa o mês da data.
      @return Mês da data, de 1 a 12 (quando a data é válida).
     */
    int month() const override;

    /**
      @brief Informa o dia da data.
      @return Dia do mês (quando a data é válida).
     */
    int day() const override;

    /**
      @brief Verifica se a data existe no calendário.
     
      Considera o número de dias de cada mês e os anos bissextos (fevereiro com 29 dias).
     
      @return true se ano, mês e dia formam uma data real; false caso contrário.
     */
    bool valid() const override;

    /**
      @brief Compara cronologicamente: verifica se esta data é anterior ou igual a outra.
     
      @param outro Data com a qual será comparada.
      @return true se esta data vem antes de @p outro ou é a mesma data.
     */
    bool operator<=(const Data& outro) const;

    /**
      @brief Compara cronologicamente com qualquer IData: esta data é anterior ou igual?
     
      @param outro Data (interface) com a qual será comparada.
      @return true se esta data vem antes de @p outro ou é a mesma data.
     */
    bool lessOrEqual(const IData& outro) const override;

    /**
      @brief Verifica se duas datas são iguais (mesmo ano, mês e dia).
     
      @param outro Data com a qual será comparada.
      @return true se as duas datas forem iguais.
     */
    bool operator==(const Data& outro) const;

    /**
      @brief Verifica se é igual a qualquer IData (mesmo ano, mês e dia).
     
      @param outro Data (interface) com a qual será comparada.
      @return true se as duas datas forem iguais.
     */
    bool equals(const IData& outro) const override;

    /**
      @brief Obtém a data atual, segundo o relógio do sistema.
     
      @return Data de hoje.
     */
    static Data today();
};
#endif
