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
    if (p.size() > 0) {
        bool nova = false;
        insereix_aux(_arrel->_pf, p, 0, nova);
        if (nova) ++_arrel->_n;
    }
}

string diccionari::prefix(const string& p) const {
    string res = "";
    nat max_long = 0;
    node *n = _arrel->_pf;
    nat i = 0;
    while (i < p.size() and n != nullptr and n->_c <= p[i]) {
        if (n->_c < p[i]) n = n->_sg;
        else {
            if (n->_fi) max_long = i+1;
            n = n->_pf;
            ++i;
        }
    }
    for (nat j = 0; j < max_long; ++j) {
        res += p[j];
    }
    return res;
}

void diccionari::satisfan_patro(const vector<string>& q, list<string>& L) const {
    // yo
}
                    
void diccionari::llista_paraules(nat k, list<string>& L) const {
    L.clear();
    string s = "";
    llista_aux(_arrel, s, 0, k, L);
}

nat diccionari::num_pal() const noexcept {
    return _arrel->_n;
}

string diccionari::operator[](nat i) const {
    if (i >= num_pal()) throw error(INDEX_INCORRECTE);
    bool trobat = false;
    string res = "";
    node *p = _arrel;
    while (not trobat) {
        if (i >= p->_n) {
            i -= p->_n;
            p = p->_sg;
        }
        else {
            res += p->_c;
            if (p->_fi) {
                if (i == 0) trobat = true;
                else --i;
            }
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

void diccionari::insereix_aux(node *&t, const string &p, nat i, bool &nova) {
    if (t == nullptr || t->_c > p[i]) {
        node *nou = new node;
        nou->_c = p[i];
        nou->_fi = false;
        nou->_n = 0;
        nou->_pf = nullptr;
        nou->_sg = t;
        t = nou;
    }
    if (t->_c < p[i]) {
        insereix_aux(t->_sg, p, i, nova);
    }
    else if (t->_c == p[i]) {
        if (i == p.size() - 1) {
            nova = !(t->_fi);
            t->_fi = true;
        }
        else {
            insereix_aux(t->_pf, p, i + 1, nova);
        }
        if (nova) ++t->_n;
    }
}

void diccionari::llista_aux(node *t, string s, nat prof, const nat k, list<string>& L) {
    if (t != nullptr) {
        if (prof >= k and t->_fi) {
            L.push_back(s);
        }
        for (node *p = t->_pf; p != nullptr; p = p->_sg) {
            llista_aux(p, s+p->_c, prof + 1, k, L);
        }
    }
}