#include "Data.h"
#include <ctime>
#include <limits>
#include <stdexcept>
#include <tuple>
using namespace std;

// ---------------- Data: Body (estado e lógica) ----------------

DataBody::DataBody() : ano_(0), mes_(0), dia_(0){}

DataBody::~DataBody(){}

void DataBody::init(int ano, int mes, int dia){
    ano_ = ano;
    mes_ = mes;
    dia_ = dia;
}

int DataBody::year() const{ 
    return ano_; 
}

int DataBody::month() const{ 
    return mes_; 
}

int DataBody::day() const{ 
    return dia_; 
}

bool DataBody::valid() const{ 
    if (ano_ <= 0 || mes_ < 1 || mes_ > 12 || dia_ < 1) 
        return false;
    const int dias[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int limite = dias[mes_ - 1];
    if (mes_ == 2 && ano_ % 4 == 0 && (ano_ % 100 != 0 || ano_ % 400 == 0)) 
        ++limite;
    return dia_ <= limite; 
}
bool DataBody::lessOrEqual(const IData& outro) const {
    return tie(ano_, mes_, dia_) <= make_tuple(outro.year(), outro.month(), outro.day());
}

bool DataBody::equals(const IData& outro) const {
    return tie(ano_, mes_, dia_) == make_tuple(outro.year(), outro.month(), outro.day());
}

// ---------------- Data: Handle (só delega ao Body) ----------------

Data::Data() : Handle<DataBody>(){}

Data::Data(int ano, int mes, int dia) : Handle<DataBody>(){
    pImpl_->init(ano, mes, dia);
}

// Cópia por Handle: mesmo Body, mais uma referência.
Data::Data(const Data& outro) : IData(outro), Handle<DataBody>(outro){}

Data::Data(const IData& outro) : Handle<DataBody>(){
    pImpl_->init(outro.year(), outro.month(), outro.day());
}

Data& Data::operator=(const Data& outro){
    Handle<DataBody>::operator=(outro);
    return *this;
}

Data::~Data(){}

int Data::year() const{ 
    return pImpl_->year(); 
}

int Data::month() const{ 
    return pImpl_->month(); 
}

int Data::day() const{ 
    return pImpl_->day(); 
}

bool Data::valid() const{ 
    return pImpl_->valid(); 
}

bool Data::operator<=(const Data& outro) const { 
    return pImpl_->lessOrEqual(outro); 
}

bool Data::operator==(const Data& outro) const { 
    return pImpl_->equals(outro); 
}

bool Data::lessOrEqual(const IData& outro) const {
    return pImpl_->lessOrEqual(outro);
}

bool Data::equals(const IData& outro) const {
    return pImpl_->equals(outro);
}

Data Data::today() {
    time_t instante = time(nullptr);
    tm* agora = localtime(&instante);
    return Data(agora->tm_year + 1900, agora->tm_mon + 1, agora->tm_mday);
}
