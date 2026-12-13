#include "Usuario.h"

using namespace std;

// ---------------- Usuario: Body (estado) ----------------

UsuarioBody::UsuarioBody() : id_(0){}

UsuarioBody::~UsuarioBody(){}

void UsuarioBody::init(int id, const IDadosUsuario& dados){
    id_ = id;
    dados_ = DadosUsuario(dados);
}

int UsuarioBody::id() const{ 
    return id_; 
}

const DadosUsuario& UsuarioBody::details() const{ 
    return dados_; 
}

string UsuarioBody::role() const{ 
    return dados_.role(); 
}

int UsuarioBody::sectionId() const{ 
    return dados_.sectionId();
}

// ---------------- Usuario: Handle (só delega ao Body) ----------------

Usuario::Usuario() : Handle<UsuarioBody>(){}

Usuario::Usuario(int id, const IDadosUsuario& dados) : Handle<UsuarioBody>(){
    pImpl_->init(id, dados);
}

// Cópia por Handle: mesmo Body, mais uma referência.
Usuario::Usuario(const Usuario& outro) : Handle<UsuarioBody>(outro){}

Usuario& Usuario::operator=(const Usuario& outro){
    Handle<UsuarioBody>::operator=(outro);
    return *this;
}

Usuario::~Usuario(){}

// Copia para um usuario temporario primeiro: se faltar memoria, este usuario nao muda.
Usuario& Usuario::operator=(const IUsuario& outro){
    Usuario copia(outro.id(), outro.details());
    return *this = copia;
}

int Usuario::id() const{ 
    return pImpl_->id(); 
}

const DadosUsuario& Usuario::details() const{ 
    return pImpl_->details(); 
}

string Usuario::role() const{ 
    return pImpl_->role(); 
}

int Usuario::sectionId() const{ 
    return pImpl_->sectionId();
}

Sessao::Sessao(const IUsuario& usuario) : usuario_(&usuario){}

Sessao::Sessao(const Sessao& outro) : ISessao(outro), usuario_(outro.usuario_){}

Sessao& Sessao::operator=(const Sessao& outro){
    if (this != &outro) usuario_ = outro.usuario_;
    return *this;
}

Sessao::~Sessao(){}

const IUsuario& Sessao::user() const{ 
    return *usuario_; 
}
