#ifndef SERVICO_H
#define SERVICO_H
#include <vector>
#include "../../include/IServico.h"

using namespace std;

class Sessao;

/**
 * @brief Classe base dos servicos do sistema.
 * Mantem a lista de sessoes autorizadas a usar o servico.
 * Implementa IServico; a heranca de implementacao so existe entre classes concretas
 * (IServico e herdada de forma virtual para nao duplicar a interface nos servicos).
 */
class Servico : public virtual IServico {
public:
    /** @brief Cria um servico sem nenhuma sessao registrada. */
    Servico();

    /** @brief Destrutor virtual. */
    virtual ~Servico();

    /**
     * @brief Registra uma sessao no servico.
     * @param sessao Sessao a ser registrada.
     * @return Identificador da sessao no servico; se ja estava registrada, retorna o id existente.
     */    
    int add(const ISessao& sessao) override;

    /**
     * @brief Remove uma sessao do servico.
     * @param idSessao Identificador da sessao retornado por add().
     * @return true se a sessao existia e foi removida, false se o id e invalido ou ja foi removido.
     */    
    bool remove(int idSessao) override;
protected:
    /**
     * @brief Busca uma sessao registrada pelo identificador.
     * @param idSessao Identificador da sessao retornado por add().
     * @return Ponteiro para a sessao, ou nullptr se o id e invalido ou a sessao foi removida.
     */
    const ISessao* session(int idSessao) const;

private:
    friend void unit_Servico_add(void);   // teste unitario acessa o estado privado
    friend void unit_Servico_add_interface(void);   // teste unitario acessa o estado privado
    friend void unit_Servico_session(void);   // teste unitario acessa o estado privado
    friend void unit_Servico_session_removida(void);   // teste unitario acessa o estado privado
    friend void unit_Servico_remove(void);   // teste unitario acessa o estado privado
    /** @brief Copia proibida. */
    Servico(const Servico&);

    /**
     * @brief Atribuicao proibida.
     * @param outro Servico que seria atribuido.
     * @return Referencia para o proprio objeto.
     */    
    Servico& operator=(const Servico&);

    // Ponteiros para as sessoes de quem chama (nao sao copiadas); nullptr = sessao removida.
    vector<const ISessao*> sessoes_;
};
#endif 
