#ifndef IBANCO_H
#define IBANCO_H

#include <ctime>
#include <string>
#include <vector>

class IDestinoParticipacoes {
public:
    virtual ~IDestinoParticipacoes() = default;
    virtual void salvarParticipacao(int atividade, int integrante, const std::string& situacao,
                                    std::time_t registradaEm) = 0;
};

class ILoteParticipacoes {
public:
    virtual ~ILoteParticipacoes() = default;
    virtual void transferirPara(IDestinoParticipacoes& destino) const = 0;
};

class IDestinoRegistros : public IDestinoParticipacoes {
public:
    virtual ~IDestinoRegistros() = default;
    virtual void salvarUsuario(int id, const std::string& nome, int anoNascimento, int mesNascimento,
                               int diaNascimento, const std::string& vinculo, const std::string& papel,
                               int secao) = 0;
    virtual void salvarAtividade(int id, const std::string& titulo, int ano, int mes, int dia,
                                 const std::string& horario, const std::string& local,
                                 const std::string& tipo, const std::string& ramo, const std::string& descricao,
                                 int secao, const std::string& situacao, const std::vector<int>& integrantes) = 0;
    virtual void salvarJustificativa(int id, int integrante, int atividade, int secao,
                                     const std::string& estado, const std::string& motivo) = 0;
    virtual void salvarAlerta(int destinatario, int justificativa) = 0;
};

class IBanco : public IDestinoRegistros {
public:
    virtual ~IBanco() = default;
    virtual void salvarLoteParticipacoes(const ILoteParticipacoes& lote) = 0;
    virtual void atualizarEstadoJustificativa(int id, const std::string& estado) = 0;
    virtual void carregar(IDestinoRegistros& destino) const = 0;
    virtual void limpar() = 0;
};

#endif

