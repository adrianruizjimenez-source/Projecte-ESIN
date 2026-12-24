#include "word_toolkit.hpp"
using namespace std;

/* Cost: 0(n) en el cas pitjor, on n = s.size(). El cas pitjor
   representa el cas en què les lletres de s estan en ordre
   lexicogràfic ascendent. */
bool word_toolkit::es_canonic(const string& s) noexcept {
    bool ascendent = true;
    char c;
    if (s.size() > 0) c = s[0];
    for (int i = 1; i < s.size() and ascendent; ++i) {
        if (s[i] < c) ascendent = false;
        else c = s[i];
    }
    return ascendent;
}

/* comentario */
/* Cost: 0(n+m), on n = excl.size() i m = nº total de caràcters que conté L. */
char word_toolkit::mes_frequent(const string& excl, const list<string>& L) noexcept {
    char c = '\0';
    int freq[26] = {0};
    for (string s : L) {
        for (int i = 0; i < s.size(); ++i) {
            ++freq[s[i] - 'A'];
        }
    }
    for (int i = 0; i < excl.size(); ++i) {
        freq[excl[i] - 'A'] = -1;
    }
    int maxFreq = -1;
    int index_Max_Freq = -1;
    for (int i = 0; i < 26; ++i) {
        if (freq[i] > maxFreq) {
            maxFreq = freq[i];
            index_Max_Freq = i;
        }
    }
    if (maxFreq > 0) c = 'A' + index_Max_Freq;
    return c;
}