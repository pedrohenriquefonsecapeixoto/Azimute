#include "Entidades.h"
#include "IBanco.h"
using namespace std;

Atividade::Atividade() : id_(0), idSecao_(0){}
Atividade::Atividade(int id, const IDadosAtividade& dados, int idSecao, const string& situacao)
    : id_(id), dados_(dados), idSecao_(idSecao), situacao_(situacao){}
Atividade::Atividade(const Atividade& outro)
    : id_(outro.id_), dados_(outro.dados_), idSecao_(outro.idSecao_), situacao_(outro.situacao_),
      integrantes_(outro.integrantes_){}
Atividade& Atividade::operator=(const Atividade& outro){
    if (this != &outro) {
        id_ = outro.id_;
        dados_ = outro.dados_;
        idSecao_ = outro.idSecao_;
        situacao_ = outro.situacao_;
        integrantes_ = outro.integrantes_;
    }
    return *this;
}

Atividade::~Atividade(){}

int Atividade::id() const { 
    return id_; 
}
const DadosAtividade& Atividade::details() const{ 
    return dados_; 
}

int Atividade::sectionId() const{ 
    return idSecao_; 
}

const vector<int>& Atividade::members() const{ 
    return integrantes_; 
}

void Atividade::enroll(int idIntegrante){ 
    integrantes_.push_back(idIntegrante); 
}

// Copia tudo para uma atividade temporaria primeiro: se faltar memoria, esta atividade nao muda.
Atividade& Atividade::operator=(const IAtividade& outro){
    Atividade copia(outro.id(), outro.details(), outro.sectionId(), outro.status());
    copia.integrantes_ = outro.members();
    return *this = copia;
}

string Atividade::status() const{ 
    return situacao_; 
}

Participacao::Participacao(int idIntegrante, const string& situacao)
    : idAtividade_(0), idIntegrante_(idIntegrante), situacao_(situacao), registradoEm_(0) {}

Participacao::Participacao(const Participacao& outro)
    : IParticipacao(outro), idAtividade_(outro.idAtividade_), idIntegrante_(outro.idIntegrante_),
      situacao_(outro.situacao_), registradoEm_(outro.registradoEm_){}

Participacao::Participacao(const IParticipacao& outro)
    : idAtividade_(outro.activityId()), idIntegrante_(outro.memberId()),
      situacao_(outro.status()), registradoEm_(outro.recordedAt()){}

Participacao& Participacao::operator=(const Participacao& outro){
    if (this != &outro) {
        idAtividade_ = outro.idAtividade_;
        idIntegrante_ = outro.idIntegrante_;
        situacao_ = outro.situacao_;
        registradoEm_ = outro.registradoEm_;
    }
    return *this;
}

Participacao::~Participacao(){}

int Participacao::memberId() const{ 
    return idIntegrante_; }

string Participacao::status() const { 
    return situacao_; 
}

int Participacao::activityId() const { 
    return idAtividade_; 
}

time_t Participacao::recordedAt() const { 
    return registradoEm_; 
}

void Participacao::attach(int idAtividade, time_t quando) {
    idAtividade_ = idAtividade;
    registradoEm_ = quando;
}

Justificativa::Justificativa(int id, int idIntegrante, int idAtividade, int idSecao,
                       const string& estado, const string& motivo)
    : id_(id), idIntegrante_(idIntegrante), idAtividade_(idAtividade),
      idSecao_(idSecao), estado_(estado), motivo_(motivo) {}

Justificativa::Justificativa(const Justificativa& outro)
    : IJustificativa(outro), id_(outro.id_), idIntegrante_(outro.idIntegrante_), idAtividade_(outro.idAtividade_),
      idSecao_(outro.idSecao_), estado_(outro.estado_), motivo_(outro.motivo_) {}

Justificativa& Justificativa::operator=(const Justificativa& outro) {
    if (this != &outro) {
        id_ = outro.id_;
        idIntegrante_ = outro.idIntegrante_;
        idAtividade_ = outro.idAtividade_;
        idSecao_ = outro.idSecao_;
        estado_ = outro.estado_;
        motivo_ = outro.motivo_;
    }
    return *this;
}

Justificativa::~Justificativa() {}

int Justificativa::id() const{ 
    return id_; 
}

int Justificativa::memberId() const{ 
    return idIntegrante_; 
}

int Justificativa::activityId() const{ 
    return idAtividade_; 
}

int Justificativa::sectionId() const{ 
    return idSecao_; 
}

string Justificativa::status() const{ 
    return estado_; 
}

void Justificativa::setStatus(const string& estado){ 
    string novoEstado = estado;
    if (banco_) banco_->atualizarEstadoJustificativa(id_, novoEstado);
    estado_.swap(novoEstado);
}

string Justificativa::reason() const {
    return motivo_;
}

// ---------------- Alerta: Body (estado) ----------------

AlertaBody::AlertaBody() : idDest_(0), idJust_(0){}

AlertaBody::~AlertaBody(){}

void AlertaBody::init(int idDestinatario, int idJustificativa){
    idDest_ = idDestinatario;
    idJust_ = idJustificativa;
}

int AlertaBody::recipientId() const {
    return idDest_; 
}

int AlertaBody::justificationId() const{ 
    return idJust_; 
}

// ---------------- Alerta: Handle (só delega ao Body) ----------------

Alerta::Alerta(int idDestinatario, int idJustificativa) : Handle<AlertaBody>(){
    pImpl_->init(idDestinatario, idJustificativa);
}

// Cópia por Handle: mesmo Body, mais uma referência.
Alerta::Alerta(const Alerta& outro) : IAlerta(outro), Handle<AlertaBody>(outro) {}

Alerta& Alerta::operator=(const Alerta& outro){
    Handle<AlertaBody>::operator=(outro);
    return *this;
}

Alerta::~Alerta(){}

int Alerta::recipientId() const {
    return pImpl_->recipientId(); 
}

int Alerta::justificationId() const{ 
    return pImpl_->justificationId(); 
}
