#pragma once

#include "IFabrica.h"
#include <QDate>
#include <QList>
#include <QString>

enum class TiposAtividade { ComAcampamento, SemAcampamento };
enum class Frequencia { Padrao, Rigorosa };

struct AlertaGui {
    AlertaGui() = default;
    AlertaGui(const QString& resumo, const QString& motivo) : resumo(resumo), motivo(motivo) {}
    AlertaGui(const AlertaGui&) = default;
    AlertaGui& operator=(const AlertaGui&) = default;
    virtual ~AlertaGui() = default;

    QString resumo;
    QString motivo;
};

// Contexto criado no main e emprestado às telas. Os objetos da API pertencem à fábrica.
class SessaoGui {
public:
    explicit SessaoGui(IFabrica& fabrica);
    virtual ~SessaoGui() = default;

    TiposAtividade tiposAtivos() const { return tipos_; }
    Frequencia frequenciaAtiva() const { return frequencia_; }
    bool definirTipos(TiposAtividade tipos);
    bool definirFrequencia(Frequencia modo);
    bool permiteTipo(const IDadosAtividade& dados) const;

    void entrar(const IUsuario& usuario);
    const IUsuario& atual() const { return *usuarioAtual; }
    IData& data(const QDate& dia) const;
    QList<int> faltasJustificaveis() const;
    bool registrarJustificativa(int idAtividade, const QString& motivo);
    bool consultarAlertas(QList<AlertaGui>& resultado) const;
    bool consultarAtividades(const QDate& inicio, const QDate& fim, const QString& situacao,
                            int secao, IColecao<IAtividade>& resultado) const;

    IFabrica& fabrica;
    IServicoUsuarios& usuarios;
    IServicoAtividades& atividades;
    IServicoPresenca& presenca;
    int sessaoUsuarios = -1;
    int sessaoAtividades = -1;
    int sessaoPresenca = -1;

private:
    SessaoGui(const SessaoGui&) = delete;
    SessaoGui& operator=(const SessaoGui&) = delete;

    TiposAtividade tipos_ = TiposAtividade::ComAcampamento;
    Frequencia frequencia_ = Frequencia::Padrao;
    const IUsuario* usuarioAtual = nullptr;
    int sessaoSistema;
};
