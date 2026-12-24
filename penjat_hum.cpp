#include "penjat_hum.hpp"
using namespace std;

penjat_hum::penjat_hum(const diccionari& D) {

}

penjat_hum::penjat_hum(const penjat_hum& a) {

}

penjat_hum& penjat_hum::operator=(const penjat_hum& a) {

}

penjat_hum::~penjat_hum() noexcept {

}

void penjat_hum::nova_paraula(nat num_err) {

}

string penjat_hum::registra_ronda(char c) {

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