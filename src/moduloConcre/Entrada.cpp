#include "Entrada.h"

using namespace std;

// ---------------- DadosUsuario: Body (estado e lógica) ----------------

DadosUsuarioBody::DadosUsuarioBody() : idSecao_(0) {}

DadosUsuarioBody::~DadosUsuarioBody() {}

void DadosUsuarioBody::init(const string& nome, const IData& nascimento, const string& vinculo,
                            const string& papel, int idSecao) {
    nome_ = nome;
    nasc_ = Data(nascimento);
    vinculo_ = vinculo;
    papel_ = papel;
    idSecao_ = idSecao;
}

string DadosUsuarioBody::name() const { 
    return nome_; 
}

const Data& DadosUsuarioBody::birth() const {
    return nasc_; 
}

string DadosUsuarioBody::bond() const { 
    return vinculo_; 
}

string DadosUsuarioBody::role() const { 
    return papel_; 
}

int DadosUsuarioBody::sectionId() const { 
    return idSecao_; 
}

// ---------------- DadosUsuario: Handle (só delega ao Body) ----------------

// Handle<T>() cria o Body vazio (new T + attach); init() preenche. Se init() lançar bad_alloc,
// o destrutor do Handle (já construído) faz detach e o Body é destruído: sem vazamento.
DadosUsuario::DadosUsuario() : Handle<DadosUsuarioBody>() {}

DadosUsuario::DadosUsuario(const string& nome, const IData& nascimento, const string& vinculo,
             const string& papel, int idSecao)
    : Handle<DadosUsuarioBody>() {
    pImpl_->init(nome, nascimento, vinculo, papel, idSecao);
}

// Cópia por Handle: mesmo Body, mais uma referência (nenhuma string é copiada).
DadosUsuario::DadosUsuario(const DadosUsuario& outro)
    : IDadosUsuario(outro), Handle<DadosUsuarioBody>(outro) {}

// A partir de uma interface não há Body para compartilhar: cria um Body novo com os valores.
DadosUsuario::DadosUsuario(const IDadosUsuario& outro)
    : Handle<DadosUsuarioBody>() {
    pImpl_->init(outro.name(), outro.birth(), outro.bond(), outro.role(), outro.sectionId());
}

DadosUsuario& DadosUsuario::operator=(const DadosUsuario& outro) {
    Handle<DadosUsuarioBody>::operator=(outro);
    return *this;
}

DadosUsuario::~DadosUsuario() {}

string DadosUsuario::name() const { 
    return pImpl_->name(); 
}

const Data& DadosUsuario::birth() const {
    return pImpl_->birth(); 
}

string DadosUsuario::bond() const { 
    return pImpl_->bond(); 
}

string DadosUsuario::role() const { 
    return pImpl_->role(); 
}

int DadosUsuario::sectionId() const { 
    return pImpl_->sectionId(); 
}

// ---------------- DadosAtividade: Body (estado e lógica) ----------------

DadosAtividadeBody::DadosAtividadeBody() {}

DadosAtividadeBody::~DadosAtividadeBody() {}

void DadosAtividadeBody::init(const string& titulo, const IData& data, const string& horario,
                              const string& local, const string& tipo, const string& ramo,
                              const string& descricao) {
    titulo_ = titulo;
    data_ = Data(data);
    horario_ = horario;
    local_ = local;
    tipo_ = tipo;
    ramo_ = ramo;
    descricao_ = descricao;
}

string DadosAtividadeBody::title() const { 
    return titulo_; 
}

const Data& DadosAtividadeBody::date() const { 
    return data_; 
}

string DadosAtividadeBody::startTime() const { 
    return horario_; 
}

bool DadosAtividadeBody::validStartTime() const {
    return horario_.size() == 5 && horario_[2] == ':' &&
        horario_[0] >= '0' && horario_[0] <= '2' &&
        horario_[1] >= '0' && horario_[1] <= '9' &&
        (horario_[0] != '2' || horario_[1] <= '3') &&
        horario_[3] >= '0' && horario_[3] <= '5' &&
        horario_[4] >= '0' && horario_[4] <= '9';
}

bool DadosAtividadeBody::endTime(int duracaoMin, time_t& fim) const {
    if (!data_.valid() || !validStartTime() || duracaoMin < 0) 
        return false;
    tm inicio = tm();
    inicio.tm_year = data_.year() - 1900;
    inicio.tm_mon = data_.month() - 1;
    inicio.tm_mday = data_.day();
    inicio.tm_hour = (horario_[0] - '0') * 10 + horario_[1] - '0';
    inicio.tm_min = (horario_[3] - '0') * 10 + horario_[4] - '0';
    inicio.tm_isdst = -1;
    time_t quando = mktime(&inicio);
    if (quando == time_t(-1)) 
        return false;
    // Rejeita horarios locais inexistentes, normalizados pelo mktime.
    if (inicio.tm_year != data_.year() - 1900 || inicio.tm_mon != data_.month() - 1 ||
        inicio.tm_mday != data_.day() ||
        inicio.tm_hour != (horario_[0] - '0') * 10 + horario_[1] - '0' ||
        inicio.tm_min != (horario_[3] - '0') * 10 + horario_[4] - '0') 
            return false;
    fim = quando + static_cast<time_t>(duracaoMin) * 60;
    return true;
}

string DadosAtividadeBody::place() const { 
    return local_; 
}

string DadosAtividadeBody::type() const { 
    return tipo_; 
}

string DadosAtividadeBody::branch() const { 
    return ramo_; 
}

string DadosAtividadeBody::description() const { 
    return descricao_; 
}

// ---------------- DadosAtividade: Handle (só delega ao Body) ----------------

DadosAtividade::DadosAtividade() : Handle<DadosAtividadeBody>() {}

DadosAtividade::DadosAtividade(const string& titulo, const IData& data, const string& horario,
               const string& local, const string& tipo, const string& ramo,
               const string& descricao)
    : Handle<DadosAtividadeBody>() {
    pImpl_->init(titulo, data, horario, local, tipo, ramo, descricao);
}

DadosAtividade::DadosAtividade(const DadosAtividade& outro)
    : IDadosAtividade(outro), Handle<DadosAtividadeBody>(outro) {}

DadosAtividade::DadosAtividade(const IDadosAtividade& outro)
    : Handle<DadosAtividadeBody>() {
    pImpl_->init(outro.title(), outro.date(), outro.startTime(), outro.place(),
                 outro.type(), outro.branch(), outro.description());
}

DadosAtividade& DadosAtividade::operator=(const DadosAtividade& outro) {
    Handle<DadosAtividadeBody>::operator=(outro);
    return *this;
}

DadosAtividade::~DadosAtividade() {}

string DadosAtividade::title() const { 
    return pImpl_->title(); 
}

const Data& DadosAtividade::date() const { 
    return pImpl_->date(); 
}

string DadosAtividade::startTime() const { 
    return pImpl_->startTime(); 
}

bool DadosAtividade::validStartTime() const {
    return pImpl_->validStartTime();
}

bool DadosAtividade::endTime(int duracaoMin, time_t& fim) const {
    return pImpl_->endTime(duracaoMin, fim);
}

string DadosAtividade::place() const { 
    return pImpl_->place(); 
}

string DadosAtividade::type() const { 
    return pImpl_->type(); 
}

string DadosAtividade::branch() const { 
    return pImpl_->branch(); 
}

string DadosAtividade::description() const { 
    return pImpl_->description(); 
}

// ---------------- FiltroAtividade: Body (estado) ----------------

FiltroAtividadeBody::FiltroAtividadeBody() : idSecao_(0) {}

FiltroAtividadeBody::~FiltroAtividadeBody() {}

void FiltroAtividadeBody::init(const IData& inicio, const IData& fim, const string& situacao, int idSecao) {
    inicio_ = Data(inicio);
    fim_ = Data(fim);
    situacao_ = situacao;
    idSecao_ = idSecao;
}

const Data& FiltroAtividadeBody::start() const { 
    return inicio_; 
}

const Data& FiltroAtividadeBody::end() const { 
    return fim_; 
}

string FiltroAtividadeBody::status() const { 
    return situacao_; 
}

int FiltroAtividadeBody::sectionId() const { 
    return idSecao_; 
}

// ---------------- FiltroAtividade: Handle (só delega ao Body) ----------------

FiltroAtividade::FiltroAtividade(const IData& inicio, const IData& fim,
                         const string& situacao, int idSecao)
    : Handle<FiltroAtividadeBody>() {
    pImpl_->init(inicio, fim, situacao, idSecao);
}

// Cópia por Handle: mesmo Body, mais uma referência.
FiltroAtividade::FiltroAtividade(const FiltroAtividade& outro)
    : IFiltroAtividade(outro), Handle<FiltroAtividadeBody>(outro) {}

FiltroAtividade& FiltroAtividade::operator=(const FiltroAtividade& outro) {
    Handle<FiltroAtividadeBody>::operator=(outro);
    return *this;
}

FiltroAtividade::~FiltroAtividade() {}

const Data& FiltroAtividade::start() const { 
    return pImpl_->start(); 
}

const Data& FiltroAtividade::end() const { 
    return pImpl_->end(); 
}

string FiltroAtividade::status() const { 
    return pImpl_->status(); 
}

int FiltroAtividade::sectionId() const { 
    return pImpl_->sectionId(); 
}

// ---------------- FiltroHistorico: Body (estado) ----------------

FiltroHistoricoBody::FiltroHistoricoBody() : idIntegrante_(0), idSecao_(0) {}

FiltroHistoricoBody::~FiltroHistoricoBody() {}

void FiltroHistoricoBody::init(const IData& inicio, const IData& fim, int idIntegrante, int idSecao) {
    inicio_ = Data(inicio);
    fim_ = Data(fim);
    idIntegrante_ = idIntegrante;
    idSecao_ = idSecao;
}

const Data& FiltroHistoricoBody::start() const { 
    return inicio_; 
}

const Data& FiltroHistoricoBody::end() const { 
    return fim_; 
}

int FiltroHistoricoBody::memberId() const { 
    return idIntegrante_; 
}

int FiltroHistoricoBody::sectionId() const { 
    return idSecao_; 
}

// ---------------- FiltroHistorico: Handle (só delega ao Body) ----------------

FiltroHistorico::FiltroHistorico(const IData& inicio, const IData& fim,
                         int idIntegrante, int idSecao)
    : Handle<FiltroHistoricoBody>() {
    pImpl_->init(inicio, fim, idIntegrante, idSecao);
}

FiltroHistorico::FiltroHistorico(const FiltroHistorico& outro)
    : IFiltroHistorico(outro), Handle<FiltroHistoricoBody>(outro) {}

FiltroHistorico& FiltroHistorico::operator=(const FiltroHistorico& outro) {
    Handle<FiltroHistoricoBody>::operator=(outro);
    return *this;
}
//destrutor
FiltroHistorico::~FiltroHistorico() {}

const Data& FiltroHistorico::start() const { 
    return pImpl_->start(); 
}

const Data& FiltroHistorico::end() const { 
    return pImpl_->end(); 
}

int FiltroHistorico::memberId() const { 
    return pImpl_->memberId(); 
}

int FiltroHistorico::sectionId() const { 
    return pImpl_->sectionId(); 
}

// ---------------- FiltroAlerta: Body (sem estado) e Handle ----------------

FiltroAlertaBody::FiltroAlertaBody() {}

FiltroAlertaBody::~FiltroAlertaBody() {}

FiltroAlerta::FiltroAlerta() : Handle<FiltroAlertaBody>() {}

FiltroAlerta::FiltroAlerta(const FiltroAlerta& outro) 
    : IFiltroAlerta(outro), Handle<FiltroAlertaBody>(outro) {}

FiltroAlerta& FiltroAlerta::operator=(const FiltroAlerta& outro) { 
    Handle<FiltroAlertaBody>::operator=(outro);
    return *this; 
}

FiltroAlerta::~FiltroAlerta() {}
