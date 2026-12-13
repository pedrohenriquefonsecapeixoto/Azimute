#include "ServicoPresenca.h"
#include <limits>
#include <set>
#include <ctime>
#include <string>
#include <vector>
#include "Colecao.h"
#include "Entidades.h"
#include "Usuario.h"

using namespace std;

namespace {
class FrequenciaPadrao : public ICalculoFrequencia {
public:
    FrequenciaPadrao() = default;
    FrequenciaPadrao(const FrequenciaPadrao&) = default;
    FrequenciaPadrao& operator=(const FrequenciaPadrao&) = default;
    virtual ~FrequenciaPadrao() = default;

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

const FrequenciaPadrao& frequenciaPadrao() {
    static const FrequenciaPadrao padrao;
    return padrao;
}
}

ServicoPresenca::ServicoPresenca(IRepositorio& repo)
    : repositorio(repo), calculo_(&frequenciaPadrao()) {}
ServicoPresenca::~ServicoPresenca(){}

void ServicoPresenca::setCalculo(ICalculoFrequencia& calculo) {
    calculo_ = &calculo;
}

bool ServicoPresenca::listMembers(int idAtividade, IColecao<IUsuario>& membros, int idSessao) const {
    return listMembersInto(idAtividade, membros, idSessao);
}

bool ServicoPresenca::listMembersInto(int idAtividade, IColecao<IUsuario>& membros, int idSessao) const {
    const IAtividade* atividade = repositorio.findActivity(idAtividade);
    if (!atividade || !canManage(*atividade, idSessao)) 
        return false;
    const vector<int>& ids = atividade->members();
    for (int indice = 0; indice < static_cast<int>(ids.size()); ++indice) {
        const IUsuario* cadastro = repositorio.findUser(ids[indice]);
        if (cadastro && cadastro->role() == "Jovem" && cadastro->sectionId() == atividade->sectionId())
            membros.add(*cadastro);
    }
    return true;
}

bool ServicoPresenca::record(int idAtividade, const IParticipacao& participacao, int idSessao) { //registrar uma pessoa
    Colecao<IParticipacao, Participacao> lista;
    lista.add(Participacao(participacao));   // copia pelo construtor da classe concreta
    return record(idAtividade, lista, idSessao);
}

bool ServicoPresenca::record(int idAtividade, const IColecao<IParticipacao>& lista, int idSessao) {
    return recordList(idAtividade, lista, idSessao);
}

bool ServicoPresenca::recordList(int idAtividade, const IColecao<IParticipacao>& lista, int idSessao) { //registrar uma lista
    const IAtividade* atividade = repositorio.findActivity(idAtividade);
    if (!atividade || !canManage(*atividade, idSessao) || atividade->status() == "Cancelada") 
        return false;
    time_t fim;
    if (lista.size() == 0 || !atividade->details().endTime(DURACAO_MIN, fim) || time(nullptr) < fim)
        return false; // registra somente depois do fim da atividade
    Colecao<IUsuario, Usuario> membros;
    listMembers(idAtividade, membros, idSessao);
    time_t agora = time(nullptr);
    Colecao<IParticipacao, Participacao> pendentes;
    set<int> integrantes;
    for (Iterador<IParticipacao> iterador(&lista); iterador.hasNext(); ) {
        Participacao copia(iterador.next());   // copia concreta: so ela recebe o attach
        string situacao = copia.status();
        if (situacao != "Presente" && situacao != "Ausente" && situacao != "Atraso")
            return false;
        if (!contains(membros, copia.memberId())) //se aquele aluno nao é um aluno cadastrado naquela atividade nao deixa
            return false;
        if (isRecorded(idAtividade, copia.memberId())) //verifica se ja tem participação naquela atividade 
            return false;
        if (!integrantes.insert(copia.memberId()).second) 
            return false;
        copia.attach(idAtividade, agora);
        pendentes.add(copia);
    }
    repositorio.addParticipation(pendentes);
    return true;
}

bool ServicoPresenca::recordingTime(int idAtividade, int& minutos, int idSessao) const {
    const IAtividade* atividade = repositorio.findActivity(idAtividade);
    if (!atividade || !canManage(*atividade, idSessao)) 
        return false;
    time_t primeiro = 0;
    for (int indice = 0; indice < repositorio.participationCount(); ++indice) {
        const IParticipacao& participacao = repositorio.participationAt(indice);
        if (participacao.activityId() != idAtividade) 
            continue;
        if (primeiro == 0 || participacao.recordedAt() < primeiro) 
            primeiro = participacao.recordedAt();
    }
    if (primeiro == 0) 
        return false;
    time_t fim;
    if (!atividade->details().endTime(DURACAO_MIN, fim)) 
        return false;
    double diferenca = difftime(primeiro, fim) / 60;
    if (diferenca > numeric_limits<int>::max()) 
        return false;
    minutos = diferenca < 0 ? 0 : static_cast<int>(diferenca);
    return true;
}

bool ServicoPresenca::query(const IFiltroHistorico& filtro, IColecao<IParticipacao>& resultado, int idSessao) {
    return collect(filtro, resultado, idSessao);
}

bool ServicoPresenca::attendancePercentage(const IFiltroHistorico& filtro, double& percentual, int idSessao) {
    Colecao<IParticipacao, Participacao> registros;
    if (!collect(filtro, registros, idSessao) || registros.size() == 0) 
        return false;
    percentual = calculo_->calculate(registros);
    return true;
}

bool ServicoPresenca::generatePendingAlerts(int idSessao) {
    const ISessao* sessao = session(idSessao);
    if (!sessao) 
        return false;
    if (sessao->user().role() != "Sistema") 
        return false;
    for (int indiceJustificativa = 0; indiceJustificativa < repositorio.justificationCount(); ++indiceJustificativa) {
        const IJustificativa& justificativa = repositorio.justificationAt(indiceJustificativa);
        if (justificativa.status() != "Pendente") 
            continue;
        for (int indiceUsuario = 0; indiceUsuario < repositorio.userCount(); ++indiceUsuario) {
            const IUsuario& chefe = repositorio.userAt(indiceUsuario);
            if (chefe.role() != "Chefe Escotista" || chefe.sectionId() != justificativa.sectionId()) 
                continue; 
            if (!alertExists(chefe.id(), justificativa.id()))
                repositorio.addAlert(Alerta(chefe.id(), justificativa.id()));
        }
    }
    return true;
}

bool ServicoPresenca::query(const IFiltroAlerta&, IColecao<IAlerta>& resultado, int idSessao) {
    return collectAlerts(resultado, idSessao);
}

bool ServicoPresenca::collectAlerts(IColecao<IAlerta>& resultado, int idSessao) const {
    const ISessao* sessao = session(idSessao);
    if (!sessao) 
        return false;
    for (int indice = 0; indice < repositorio.alertCount(); ++indice) {
        const IAlerta& alerta = repositorio.alertAt(indice);
        if (alerta.recipientId() != sessao->user().id()) 
            continue;
        const IJustificativa* justificativa = repositorio.findJustification(alerta.justificationId());
        if (justificativa && justificativa->status() == "Pendente") 
            resultado.add(alerta);
    }
    return true;
}

bool ServicoPresenca::canManage(const IAtividade& atividade, int idSessao) const {
    const ISessao* sessao = session(idSessao);
    if (!sessao) 
        return false;
    const IUsuario& solicitante = sessao->user();
    return solicitante.role() == "Chefe Escotista" && solicitante.sectionId() == atividade.sectionId();
}

bool ServicoPresenca::contains(const IColecao<IUsuario>& usuarios, int id) {
    for (Iterador<IUsuario> iterador(&usuarios); iterador.hasNext(); )
        if (iterador.next().id() == id) 
            return true;
    return false;
}

bool ServicoPresenca::isRecorded(int idAtividade, int idIntegrante) {
    for (int indice = 0; indice < repositorio.participationCount(); ++indice) {
        const IParticipacao& participacao = repositorio.participationAt(indice);
        if (participacao.activityId() == idAtividade && participacao.memberId() == idIntegrante) 
            return true;
    }
    return false;
}

bool ServicoPresenca::alertExists(int idDestinatario, int idJustificativa) {
    for (int indice = 0; indice < repositorio.alertCount(); ++indice)
        if (repositorio.alertAt(indice).recipientId() == idDestinatario &&
            repositorio.alertAt(indice).justificationId() == idJustificativa) 
                return true;
    return false;
}

bool ServicoPresenca::collect(const IFiltroHistorico& filtro, IColecao<IParticipacao>& saida, int idSessao) const {
    const ISessao* sessao = session(idSessao);
    if (!sessao) 
        return false;
    const IUsuario& eu = sessao->user();
    string papel = eu.role();
    if (papel != "Jovem" && papel != "Chefe Escotista" && papel != "Dirigente da UEL") 
        return false;
    bool porSecao = (filtro.memberId() == 0 && filtro.sectionId() != 0);
    int alvo = (filtro.memberId() == 0) ? eu.id() : filtro.memberId();
    if (porSecao) {
        if (papel == "Jovem") 
            return false;
        if (papel == "Chefe Escotista" && filtro.sectionId() != eu.sectionId()) 
            return false;
    } else if (papel == "Jovem") {            //por alvo
        if (alvo != eu.id()) 
            return false;
    } else {
        const IUsuario* aluno = repositorio.findUser(alvo);
        if (!aluno || aluno->role() != "Jovem") 
            return false;   //so pode consultar Jovem
        if (papel == "Chefe Escotista" && aluno->sectionId() != eu.sectionId()) 
            return false; //aluno de outra turma
    }
    for (int indice = 0; indice < repositorio.participationCount(); ++indice) {
        const IParticipacao& participacao = repositorio.participationAt(indice);
        const IAtividade* atividade = repositorio.findActivity(participacao.activityId());
        if (!atividade || atividade->status() == "Cancelada") 
            continue;
        const IData& data = atividade->details().date();
        if (!(filtro.start().lessOrEqual(data) && data.lessOrEqual(filtro.end()))) 
            continue;
        if (porSecao) {
            const IUsuario* cadastro = repositorio.findUser(participacao.memberId());
            if (!cadastro || cadastro->sectionId() != filtro.sectionId()) 
                continue;
        } else if (participacao.memberId() != alvo) {
            continue;
        }
        saida.add(participacao);
    }
    return true;
}
