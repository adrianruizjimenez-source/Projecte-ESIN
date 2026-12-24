#include "penjat_hum.hpp"
using namespace std;

penjat_hum::penjat_hum(const diccionari& D) {
    _dicc = &D;
}

penjat_hum::penjat_hum(const penjat_hum& a) {
    _dicc = a._dicc;
    _paraula = a._paraula;
    _parcial = a._parcial;
    _errors = a._errors;
    _max_errors = a._max_errors;
    _rondes = a._rondes;
    for (int i = 0; i < 26; ++i) {
        _provades[i] = a._provades[i];
    }
}

penjat_hum& penjat_hum::operator=(const penjat_hum& a) {
    if (this != &a) {
        _dicc = a._dicc;
        _paraula = a._paraula;
        _parcial = a._parcial;
        _errors = a._errors;
        _max_errors = a._max_errors;
        _rondes = a._rondes;
        for (int i = 0; i < 26; ++i) {
            _provades[i] = a._provades[i];
        }   
    }
    return *this;
}

penjat_hum::~penjat_hum() noexcept {
    if (_dicc != nullptr) {
        delete _dicc;
    }
}

void penjat_hum::nova_paraula(nat num_err) {
    
}

string penjat_hum::registra_ronda(char c) {

}

nat penjat_hum::nr_rondes() const noexcept {

}

nat penjat_hum::nr_errors() const noexcept {

}

string penjat_hum::errors() const noexcept {

}

string penjat_hum::reconstruccio_parcial() const noexcept {

}

bool penjat_hum::final() const noexcept {

}