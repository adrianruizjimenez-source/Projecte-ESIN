#include "penjat_hum.hpp"
#include <cstdlib>
using namespace std;

penjat_hum::penjat_hum(const diccionari& D) {
    if (D.num_pal() == 0) throw error(DICC_BUIT);
    _dicc = &D;
    _max_errors = 0;      
    _rondes = 0;
    for (int i = 0; i < 26; ++i) {
        _provades[i] = false;
    }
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
    if (num_err == 0) throw error(ERRORS_INCORRECTE);
    nat aleatori = rand() % _dicc->num_pal();
    _paraula = _dicc[aleatori];
    _parcial = _paraula;
    _errors = "";
    _max_errors = num_err;
    _rondes = 0;
    for (int i = 0; i < _parcial.size(); ++i) {
        _parcial[i] = '_';
    }
    for (int i = 0; i < 26; ++i) {
        _provades[i] = false;
    }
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

/* Cost: Θ(1) */
nat penjat_hum::nr_rondes() const noexcept {
    return _rondes;
}

/* Cost: Θ(1) */
nat penjat_hum::nr_errors() const noexcept {
    return nat(_errors.size());
}

/* Cost: Θ(1) */
string penjat_hum::errors() const noexcept {
    return _errors;
}

/* Cost: Θ(1) */
string penjat_hum::reconstruccio_parcial() const noexcept {
    return _parcial;
}

/* Cost: Θ(1) */
bool penjat_hum::final() const noexcept {
    bool f = false;
    if (nat(_errors.size()) == _max_errors) f = true;
    else if (_paraula == _parcial) f = true;
    return f;
}