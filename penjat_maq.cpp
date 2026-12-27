#include "penjat_maq.hpp"
#include "word_toolkit.hpp"
#include <esin/error>
using namespace std;

penjat_maq::penjat_maq(const diccionari& D) {
    _dicc = &D;
    _mida_par = 0;
    _rondes = 0;
    for (nat i = 0; i < 26; ++i) {
        _provades[i] = false;
    }
}

penjat_maq::penjat_maq(const penjat_maq& a) {
    _dicc = a._dicc;
    _parcial = a._parcial;
    _errors = a._errors;
    _mida_par = a._mida_par;
    _rondes = a._rondes;
    for (nat i = 0; i < 26; ++i) {
        _provades[i] = a._provades[i];
    }
}

penjat_maq& penjat_maq::operator=(const penjat_maq& a) {
    if (this != &a) {
        _dicc = a._dicc;
        _parcial = a._parcial;
        _errors = a._errors;
        _mida_par = a._mida_par;
        _rondes = a._rondes;
        for (nat i = 0; i < 26; ++i) {
            _provades[i] = a._provades[i];
        }
    }
    return *this;
}

penjat_maq::~penjat_maq() noexcept {}

void penjat_maq::nova_paraula(nat k) {
    _mida_par = k;
    _rondes = 0;
    _errors = "";
    _parcial = "";
    for (nat i = 0; i < k; ++i) {
        _parcial += '_';
    }
    for (nat i = 0; i < 26; ++i) {
        _provades[i] = false;
    }
}

void penjat_maq::registra_ronda(char c, const vector<nat>& on) {
    if (c < 'A' or c > 'Z') throw error(CARACTER_INVALID);
    if (_provades[c - 'A']) throw error(RONDA_REPETEIX_LLETRA);
    _provades[c - 'A'] = true;
    for (nat i = 0; i < on.size(); ++i) {
        if (on[i] < 0 or on[i] >= _mida_par or _parcial[on[i]] != '_') {
            throw error(POSICIO_INVALIDA);
        }
        _parcial[on[i]] = c;
    }
    if (on.size() == 0) _errors += c;
    ++_rondes;
}

void penjat_maq::solucions_candidates(list<string>& candidates, char& seg_intent) const {
    seg_intent = '\0';
    vector<string> q(_parcial.size());
    for (nat i = 0; i < q.size(); ++i) {
        if (_parcial[i] == '_') {
            q.push_back("ABCDEFGHIJKLMNOPQRSTUVWXYZ");
        } 
        else {
            string s = "" + _parcial[i];
            q.push_back(s);
        }
    }
    _dicc->satisfan_patro(q, candidates);
    if (candidates.size() > 1) {
        string excl = "";
        for (nat i = 0; i < 26; ++i) {
            if (_provades[i]) excl += 'A' + i;
        }
        seg_intent = word_toolkit::mes_frequent(excl, candidates);
    }
}

nat penjat_maq::nr_rondes() const noexcept {
    return _rondes;
}

nat penjat_maq::nr_errors() const noexcept {
    return _errors.size();
}

string penjat_maq::errors() const noexcept {
    return _errors;
}

string penjat_maq::reconstruccio_parcial() const noexcept {
    return _parcial;
}