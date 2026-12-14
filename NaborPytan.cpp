#include "NaborPytan.h"
#include <algorithm>
#include <stdexcept>


void NaborPytan::dodaty(const shared_ptr<Pitannya>& p) {
    if (!p) throw invalid_argument("NaborPytan: pytannya ne mozhe buty nullptr");
    pytannya.push_back(p);
}

bool NaborPytan::vydalyty(size_t indeks) {
    if (indeks >= pytannya.size()) return false;
    pytannya.erase(pytannya.begin() + indeks);
    return true;
}

size_t NaborPytan::kilkist() const { return pytannya.size(); }

shared_ptr<Pitannya> NaborPytan::otrymaty(size_t indeks) const {
    if (indeks >= pytannya.size()) throw out_of_range("NaborPytan: indeks poza mezhamy");
    return pytannya[indeks];
}

const vector<shared_ptr<Pitannya>>& NaborPytan::usi() const { return pytannya; }

double NaborPytan::maxBaly() const {
    double suma = 0.0;
    for (size_t i = 0; i < pytannya.size(); ++i) suma += pytannya[i]->getMaxBaly();
    return suma;
}

Rezultat NaborPytan::otsinytyVsi(const vector<string>& vidpovidi) const {
    if (vidpovidi.size() > pytannya.size()) {
        throw invalid_argument("NaborPytan: vidpovidei bilshe nizh pytan");
    }
    Rezultat r;
    r.baly = 0.0;
    r.maxBaly = maxBaly();
    for (size_t i = 0; i < pytannya.size(); ++i) {
        string vidp = (i < vidpovidi.size()) ? vidpovidi[i] : string();
        r.baly += pytannya[i]->otsinyty(vidp);
    }
    return r;
}


vector<shared_ptr<Pitannya>> NaborPytan::znayty(
    const function<bool(const shared_ptr<Pitannya>&)>& predykat) const
{
    vector<shared_ptr<Pitannya>> rezultat;
    for (size_t i = 0; i < pytannya.size(); ++i) {
        if (predykat(pytannya[i])) {
            rezultat.push_back(pytannya[i]);
        }
    }
    return rezultat;
}

void NaborPytan::vidsortuvatyZa(
    const function<bool(const shared_ptr<Pitannya>&,
                        const shared_ptr<Pitannya>&)>& comp)
{
    sort(pytannya.begin(), pytannya.end(), comp);
}

void NaborPytan::zberehty(ostream& os) const {
    for (size_t i = 0; i < pytannya.size(); ++i) {
        pytannya[i]->zberehty(os);
    }
}

int NaborPytan::zavantazhyty(istream& is) {
    int kilk = 0;
    shared_ptr<Pitannya> p;
    while ((p = Pitannya::zavantazhyty(is)) != nullptr) {
        pytannya.push_back(p);
        ++kilk;
    }
    return kilk;
}
