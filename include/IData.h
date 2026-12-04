#ifndef IDATA_H
#define IDATA_H

/**
 * @brief Interface de uma data do calendário (ano, mês e dia).
 */
class IData {
public:
    /** @brief Permite destruir uma data derivada pelo tipo base. */
    virtual ~IData() {}

    /** @brief Informa o ano da data. @return Ano. */
    virtual int year() const = 0;
    /** @brief Informa o mês da data. @return Mês, de 1 a 12 (quando válida). */
    virtual int month() const = 0;
    /** @brief Informa o dia da data. @return Dia do mês (quando válida). */
    virtual int day() const = 0;
    /** @brief Verifica se a data existe no calendário. @return true se ano, mês e dia formam uma data real. */
    virtual bool valid() const = 0;

    /**
     * @brief Compara cronologicamente: esta data é anterior ou igual a outra?
     * @param outro Data com a qual será comparada.
     * @return true se esta data vem antes de @p outro ou é a mesma data.
     */
    virtual bool lessOrEqual(const IData& outro) const = 0;

    /**
     * @brief Verifica se duas datas são iguais (mesmo ano, mês e dia).
     * @param outro Data com a qual será comparada.
     * @return true se as duas datas forem iguais.
     */
    virtual bool equals(const IData& outro) const = 0;
};

#endif
