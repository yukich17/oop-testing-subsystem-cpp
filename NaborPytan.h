#ifndef NABORPYTAN_H
#define NABORPYTAN_H

#include <vector>
#include <string>
#include <memory>
#include <functional>
#include <iosfwd>
#include "Pitannya.h"

using namespace std;

// Підсумок оцінювання набору питань
struct Rezultat {
    double baly;
    double maxBaly;

    // Відсоток від максимуму (0, якщо максимум нульовий)
    double vidsotok() const { return maxBaly > 0.0 ? baly / maxBaly * 100.0 : 0.0; }
};


// ЛР3 - нові методи:
//   - znayty()   : пошук питань за предикатом          (алгоритм пошуку)
//   - vidsortuvatyZa() : сортування за компаратором    (алгоритм сортування)
//   - zberehty() / zavantazhyty() : серіалізація набору у файл
class NaborPytan {
    vector<shared_ptr<Pitannya>> pytannya;

public:
    void dodaty(const shared_ptr<Pitannya>& p);   // nullptr -> invalid_argument
    bool vydalyty(size_t indeks);                 // false, якщо індекс неправильний
    size_t kilkist() const;
    shared_ptr<Pitannya> otrymaty(size_t indeks) const;   // out_of_range
    const vector<shared_ptr<Pitannya>>& usi() const;

    double maxBaly() const;

    // vidpovidi[i] - відповідь на i-те питання.
    // Менше відповідей, ніж питань -> решта вважається порожніми (0 балів).
    // Більше відповідей, ніж питань -> invalid_argument.
    Rezultat otsinytyVsi(const vector<string>& vidpovidi) const;

    vector<shared_ptr<Pitannya>> znayty(
        const function<bool(const shared_ptr<Pitannya>&)>& predykat) const;

    // Сортує питання в наборі згідно з компаратором (in-place).
    // comp(a, b) == true  =>  a іде перед b.
    void vidsortuvatyZa(
        const function<bool(const shared_ptr<Pitannya>&,
                            const shared_ptr<Pitannya>&)>& comp);


    // Записує всі питання набору в потік (кожне питання зберігає себе сам).
    void zberehty(ostream& os) const;


    int zavantazhyty(istream& is);
};

#endif // NABORPYTAN_H
