#include "sessao_gui.h"
#include <QSet>

namespace {
class RegraSemAcampamento : public IRegra<IDadosAtividade> {
public:
    RegraSemAcampamento() = default;
    RegraSemAcampamento(const RegraSemAcampamento&) = default;
    RegraSemAcampamento& operator=(const RegraSemAcampamento&) = default;
    ~RegraSemAcampamento() override = default;

    bool allows(const IDadosAtividade& dados) const override {
        const auto tipo = dados.type();
        return tipo == "Reunião" || tipo == "Atividade" || tipo == "Evento";    //implemente sua regra
    }
};

class RegraComAcampamento : public IRegra<IDadosAtividade> {
public:
    RegraComAcampamento() = default;
    RegraComAcampamento(const RegraComAcampamento&) = default;
    RegraComAcampamento& operator=(const RegraComAcampamento&) = default;
    ~RegraComAcampamento() override = default;

    bool allows(const IDadosAtividade& dados) const override {
        const auto tipo = dados.type();
        return tipo == "Reunião" || tipo == "Atividade" || tipo == "Evento"  //implemente sua regra
            || tipo == "Acampamento";
    }
};

class FrequenciaTolerante : public ICalculoFrequencia { //implemente sua regra 
public:
    FrequenciaTolerante() = default;
    FrequenciaTolerante(const FrequenciaTolerante&) = default;
    FrequenciaTolerante& operator=(const FrequenciaTolerante&) = default;
    ~FrequenciaTolerante() override = default;

    double calculate(const IColecao<IParticipacao>& registros) const override {
        if (registros.size() == 0) return 0.0;
        int presentes = 0;
        for (int i = 0; i < registros.size(); ++i) {
            const auto situacao = registros.at(i).status();
            if (situacao == "Presente" || situacao == "Atraso") ++presentes;
        }
        return 100.0 * presentes / registros.size();
    }
};

class FrequenciaRigorosa : public ICalculoFrequencia { //implemente sua regra 
public:
    FrequenciaRigorosa() = default;
    FrequenciaRigorosa(const FrequenciaRigorosa&) = default;
    FrequenciaRigorosa& operator=(const FrequenciaRigorosa&) = default;
    ~FrequenciaRigorosa() override = default;

    double calculate(const IColecao<IParticipacao>& registros) const override {
        if (registros.size() == 0) return 0.0;
        double pontos = 0.0;
        for (int i = 0; i < registros.size(); ++i) {
            const auto situacao = registros.at(i).status();
            if (situacao == "Presente") pontos += 1.0;
            else if (situacao == "Atraso") pontos += 0.5;
        }
        return 100.0 * pontos / registros.size();
    }
};

const IRegra<IDadosAtividade>& regraDeTipo(TiposAtividade tipos) {
    static const RegraComAcampamento com;
    static const RegraSemAcampamento sem;
    if (tipos == TiposAtividade::SemAcampamento) return sem;
    return com;
}

FrequenciaTolerante tolerante;
FrequenciaRigorosa rigorosa;
}

SessaoGui::SessaoGui(IFabrica& f)
    : fabrica(f), usuarios(f.createServicoUsuarios()), atividades(f.createServicoAtividades()),
      presenca(f.createServicoPresenca())
{
    presenca.setCalculo(tolerante);
    auto& repositorio = f.repositorio();
    auto& nascimento = f.createData(1980, 1, 1);
    if (!repositorio.findUser(1)) {
        auto& dirigente = f.createUsuario(1, f.createDadosUsuario("Dirigente da UEL", nascimento, "UEL", "Dirigente da UEL", 0));
        repositorio.addUser(dirigente);
    }
    if (!repositorio.findUser(2)) {
        auto& chefe = f.createUsuario(2, f.createDadosUsuario("Chefe Escotista", nascimento, "UEL", "Chefe Escotista", 2));
        repositorio.addUser(chefe);
    }
    auto& sistema = f.createUsuario(0, f.createDadosUsuario("Sistema", nascimento, "UEL", "Sistema", 0));
    sessaoSistema = presenca.add(f.createSessao(sistema));
    atividades.add(regraDeTipo(tipos_));
    entrar(*repositorio.findUser(2));
}

bool SessaoGui::definirTipos(TiposAtividade tipos)
{
    if (atual().role() != "Dirigente da UEL") return false;
    if (!atividades.substituirRegra(regraDeTipo(tipos_), regraDeTipo(tipos))) return false;
    tipos_ = tipos;
    return true;
}

bool SessaoGui::definirFrequencia(Frequencia modo)
{
    if (atual().role() != "Dirigente da UEL") return false;
    if (modo == Frequencia::Rigorosa)
        presenca.setCalculo(rigorosa);
    else
        presenca.setCalculo(tolerante);
    frequencia_ = modo;
    return true;
}

bool SessaoGui::permiteTipo(const IDadosAtividade& dados) const
{
    return regraDeTipo(tipos_).allows(dados);
}

void SessaoGui::entrar(const IUsuario& usuario)
{
    if (usuarioAtual) {
        usuarios.remove(sessaoUsuarios);
        atividades.remove(sessaoAtividades);
        presenca.remove(sessaoPresenca);
    }
    // O repositório pode realocar as cópias quando outro usuário é cadastrado.
    usuarioAtual = &fabrica.createUsuario(usuario.id(), usuario.details());
    auto& sessao = fabrica.createSessao(*usuarioAtual);
    sessaoUsuarios = usuarios.add(sessao);
    sessaoAtividades = atividades.add(sessao);
    sessaoPresenca = presenca.add(sessao);
}

IData& SessaoGui::data(const QDate& dia) const
{
    return fabrica.createData(dia.year(), dia.month(), dia.day());
}

bool SessaoGui::consultarAtividades(const QDate& inicio, const QDate& fim, const QString& situacao,
                                    int secao, IColecao<IAtividade>& resultado) const
{
    auto& filtro = fabrica.createFiltroAtividade(data(inicio), data(fim), situacao.toStdString(), secao);
    return atividades.query(filtro, resultado, sessaoAtividades);
}

QList<int> SessaoGui::faltasJustificaveis() const
{
    if (atual().role() != "Jovem") return {};

    auto& repo = fabrica.repositorio();
    QSet<int> jaJustificadas;
    for (int i = 0; i < repo.justificationCount(); ++i) {
        const auto& justificativa = repo.justificationAt(i);
        if (justificativa.memberId() == atual().id())
            jaJustificadas.insert(justificativa.activityId());
    }

    QList<int> faltas;
    for (int i = 0; i < repo.participationCount(); ++i) {
        const auto& registro = repo.participationAt(i);
        if (registro.memberId() == atual().id() && registro.status() == "Ausente" &&
            !jaJustificadas.contains(registro.activityId()) && repo.findActivity(registro.activityId()))
            faltas.append(registro.activityId());
    }
    return faltas;
}

bool SessaoGui::registrarJustificativa(int idAtividade, const QString& motivo)
{
    const QString texto = motivo.trimmed();
    if (texto.isEmpty() || !faltasJustificaveis().contains(idAtividade))
        return false;

    auto& repo = fabrica.repositorio();
    const int id = repo.newId();
    const int secao = repo.findActivity(idAtividade)->sectionId();
    auto& justificativa = fabrica.createJustificativa(id, atual().id(), idAtividade, secao,
                                                       "Pendente", texto.toStdString());
    repo.addJustification(justificativa);
    return true;
}

bool SessaoGui::consultarAlertas(QList<AlertaGui>& resultado) const
{
    auto& alertas = fabrica.createColecaoAlerta();
    if (!presenca.generatePendingAlerts(sessaoSistema) ||
        !presenca.query(fabrica.createFiltroAlerta(), alertas, sessaoPresenca)) return false;
    auto& repo = fabrica.repositorio();
    for (int i = 0; i < alertas.size(); ++i) {
        const auto* j = repo.findJustification(alertas.at(i).justificationId());
        if (!j) continue;
        const auto* u = repo.findUser(j->memberId());
        const auto* a = repo.findActivity(j->activityId());
        const QString resumo = QStringLiteral("Justificativa #%1 — %2 | %3 | %4").arg(j->id())
            .arg(u ? QString::fromStdString(u->details().name()) : QString::number(j->memberId()),
                 a ? QString::fromStdString(a->details().title()) : QString::number(j->activityId()),
                 QString::fromStdString(j->status()));
        resultado.append({resumo, QString::fromStdString(j->reason())});
    }
    return true;
}
