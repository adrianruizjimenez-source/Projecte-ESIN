#include "diccionari.hpp"
using namespace std;

diccionari::diccionari() {

}

diccionari::diccionari(istream& is) {

}

diccionari::diccionari(const diccionari& D) {

}   

diccionari& diccionari::operator=(const diccionari& D) {

}

diccionari::~diccionari() noexcept {

}

void diccionari::insereix(const string& p) {

}

string diccionari::prefix(const string& p) const {

}

void diccionari::satisfan_patro(const vector<string>& q, list<string>& L) const {

}
                    
void diccionari::llista_paraules(nat k, list<string>& L) const {

}

nat diccionari::num_pal() const noexcept {

}

string diccionari::operator[](nat i) const {
    if (i >= num_pal()) throw error(INDEX_INCORRECTE);
}