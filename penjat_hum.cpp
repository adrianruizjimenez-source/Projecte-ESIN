#include "penjat_hum.hpp"
#include <cstdlib>
using namespace std;

/* Cost: Θ(1) */
penjat_hum::penjat_hum(const diccionari& D) {
    if (D.num_pal() <= 1) throw error(DICC_BUIT);
    _dicc = &D;
    _max_errors = 0;
    _rondes = 0;
    for (nat i = 0; i < 26; ++i) {
        _provades[i] = false;
    }
}

/* Cost: Θ(assignació dicc) */
penjat_hum::penjat_hum(const penjat_hum& a) {
    _dicc = a._dicc;
    _paraula = a._paraula;
    _parcial = a._parcial;
    _errors = a._errors;
    _max_errors = a._max_errors;
    _rondes = a._rondes;
    for (nat i = 0; i < 26; ++i) {
        _provades[i] = a._provades[i];
    }
}

/* Cost: Θ(assignació dicc) */
penjat_hum& penjat_hum::operator=(const penjat_hum& a) {
    if (this != &a) {
        _dicc = a._dicc;
        _paraula = a._paraula;
        _parcial = a._parcial;
        _errors = a._errors;
        _max_errors = a._max_errors;
        _rondes = a._rondes;
        for (nat i = 0; i < 26; ++i) {
            _provades[i] = a._provades[i];
        }
    }
    return *this;
}

/* Cost: Θ(1) */
penjat_hum::~penjat_hum() noexcept {}

/* Cost: Θ(iessim) + Θ(parcial.size()) */
void penjat_hum::nova_paraula(nat num_err) {
    if (num_err == 0) throw error(ERRORS_INCORRECTE);
    nat aleatori = rand() % (_dicc->num_pal()-1) + 1;
    _paraula = (*_dicc)[aleatori];
    _parcial = "";
    _errors = "";
    _max_errors = num_err;
    _rondes = 0;
    for (nat i = 0; i < _paraula.size(); ++i) {
        _parcial += '_';
    }
    for (nat i = 0; i < 26; ++i) {
        _provades[i] = false;
    }
}

/* Cost: Θ(k), on k = _paraula.size() */
string penjat_hum::registra_ronda(char c) {
    if (c < 'A' or c > 'Z') throw error(CARACTER_INVALID);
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
    if (not trobat) _errors += c;
    return _parcial;
}

/* Cost: Θ(1) */
nat penjat_hum::nr_rondes() const noexcept {
    return _rondes;
}

/* Cost: Θ(1) */
nat penjat_hum::nr_errors() const noexcept {
    return _errors.size();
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
    if (_errors.size() == _max_errors) f = true;
    else if (_paraula == _parcial) f = true;
    return f;
}