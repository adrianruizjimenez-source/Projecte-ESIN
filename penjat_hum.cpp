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

/* Cost: Θ(k), on k és la longitud de la paraula */
string penjat_hum::registra_ronda(char c) {
    if (c <  'A' or c > 'Z') throw error(CARACTER_INVALID);
    if (_provades[c - 'A']) throw error (RONDA_REPETEIX_LLETRA);
    if (final()) throw error (PARTIDA_ACABADA);

    _provades[c - 'A'] = true;
    ++_rondes;

    bool trobat = false;
    for (nat i = 0; i < _paraula.size(); ++i) {
        if (_paraula[i] == c) {
            _parcial[i] = c;
            trobat = true;
        }
    }
    if (!trobat) _errors += c;
    return _parcial;
}

nat penjat_hum::nr_rondes() const noexcept {
    return _rondes;
}

nat penjat_hum::nr_errors() const noexcept {
    return nat(_errors.size());
}

string penjat_hum::errors() const noexcept {
    return _errors;
}

string penjat_hum::reconstruccio_parcial() const noexcept {
    return _parcial;
}

bool penjat_hum::final() const noexcept {
    bool f = false;
    if (nat(_errors.size()) == _max_errors) f = true;
    else if (_paraula == _parcial) f = true;
    return f;
}