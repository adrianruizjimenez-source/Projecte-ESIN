#include "diccionari.hpp"
using namespace std;

diccionari::diccionari() {
    
}

diccionari::diccionari(istream& is) {
    // yo
}

diccionari::diccionari(const diccionari& D) {
    // yo
}   

diccionari& diccionari::operator=(const diccionari& D) {
    // yo
}

diccionari::~diccionari() noexcept {

}

void diccionari::insereix(const string& p) {

}

string diccionari::prefix(const string& p) const {
    // yo
}

void diccionari::satisfan_patro(const vector<string>& q, list<string>& L) const {
    // yo
}
                    
void diccionari::llista_paraules(nat k, list<string>& L) const {

}

nat diccionari::num_pal() const noexcept {

}

string diccionari::operator[](nat i) const {
    if (i >= num_pal()) throw error(INDEX_INCORRECTE);
    // yo
}