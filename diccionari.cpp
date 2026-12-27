#include "diccionari.hpp"
#include <string>
using namespace std;

diccionari::diccionari() {
    _arrel = new node;
    _arrel->_c = '\0';
    _arrel->_fi = true;
    _arrel->_n = 1;
    _arrel->_pf = nullptr;
    _arrel->_sg = nullptr;
}

diccionari::diccionari(istream& is) {
    string p;
    while (is >> p) {
        insereix(p);
    }
}

diccionari::diccionari(const diccionari& D) {
    _arrel = copia_nodes(D._arrel);
}   

diccionari& diccionari::operator=(const diccionari& D) {
    if (this != &D) {
        esborrar_nodes(_arrel);
        _arrel = copia_nodes(D._arrel);
    }
    return *this;
}

diccionari::~diccionari() noexcept {
    esborrar_nodes(_arrel);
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
    string res = "";
    node *p = _arrel;
    while (i > 0) {
        if (i >= p->_n) {
            i -= p->_n;
            p = p->_sg;
        }
        else {
            res += p->_c;
            p = p->_pf;
        } 
    }
    while (p != nullptr) {
        res += p->_c;
        p = p->_pf; 
    }
    return res;
}

void diccionari::esborrar_nodes(node *t) {
    if (t != nullptr) {
        esborrar_nodes(t->_pf);
        esborrar_nodes(t->_sg);
        delete t;
    }
}

diccionari::node* diccionari::copia_nodes(node *p) {
    node *n = nullptr;
    if (p != nullptr) {
        n = new node;
        n->_c = p->_c;
        n->_fi = p->_fi;
        n->_n = p->_n;
        n->_pf = copia_nodes(p->_pf);
        n->_sg = copia_nodes(p->_sg);
    }
    return n;
}