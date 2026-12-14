#ifndef PITANNYA_H
#define PITANNYA_H

#include <string>
#include <vector>
#include <memory>
#include <iosfwd>

using namespace std;

// Варіант відповіді. КОМПОЗИЦІЯ: Variant не існує сам по собі -
// його створює та знищує питання PitannyaIzVyborom, якому він належить.
class Variant {
    string tekst;
    bool pravylnyy;

public:
    explicit Variant(const string& t, bool isPravylnyy = false);

    string getTekst() const;
    bool isPravylnyy() const;
};

// Базовий клас питання.
// Контракт оцінювання: otsinyty() завжди повертає число з [0; maxBaly].
// Класи логіки НЕ виконують введення/виведення (див. вимоги до ЛР).
class Pitannya {
protected:
    string tekst;      // Текст питання
    double maxBaly;    // Максимальна кількість балів (>= 0)

public:
    Pitannya(const string& tekstPytannya, double baly);
    virtual ~Pitannya() = default;

    string getTekst() const;
    double getMaxBaly() const;

    // Оцінює відповідь користувача: [0; maxBaly]
    virtual double otsinyty(const string& vidpovidKorystuvacha) const = 0;

    // Варіанти відповіді (для питань без вибору - порожній список).
    // Повертається за значенням, бо варіанти збираються з об'єктів Variant.
    virtual vector<string> getOpcii() const;

    // Збереження у потік (його викликає Editor: Test::zberehty -> p->zberehty(file))
    virtual void zberehty(ostream& os) const = 0;

    // Фабрика: читає одне питання з потоку.
    // Повертає nullptr, якщо дані закінчились; кидає runtime_error при пошкоджених даних.
    static shared_ptr<Pitannya> zavantazhyty(istream& is);
};

// 1. Питання з текстовою відповіддю: точний збіг (все або нічого)
class TekstovePitannya : public Pitannya {
    string pravylnaVidpovid;
    bool chutlyviDoRegistru;

public:
    TekstovePitannya(const string& qText, double baly, const string& correct, bool sensitive = false);

    double otsinyty(const string& vidpovidKorystuvacha) const override;
    void zberehty(ostream& os) const override;
};

// 2. Питання з вибором із переліку (одна або кілька правильних відповідей).
//    Відповідь користувача: номери варіантів з 1, через кому/пробіл: "2" або "1,3".
//    Бали = maxBaly * max(0, (вірно_обрані - хибно_обрані) / кількість_правильних).
class PitannyaIzVyborom : public Pitannya {
    vector<Variant> varianty;   // КОМПОЗИЦІЯ: варіанти належать питанню

    static vector<Variant> pobuduvatyVarianty(const vector<string>& opts, int correctIdx);

public:
    PitannyaIzVyborom(const string& qText, double baly, const vector<Variant>& variants);

    // Зручний конструктор для однієї правильної відповіді (correctIdx - з 0)
    PitannyaIzVyborom(const string& qText, double baly, const vector<string>& opts, int correctIdx);

    double otsinyty(const string& vidpovidKorystuvacha) const override;
    vector<string> getOpcii() const override;
    void zberehty(ostream& os) const override;
};

// 3. Питання з частковим збігом: бали пропорційні схожості відповіді з еталоном.
//    схожість >= порога -> бали = maxBaly * схожість; нижче порога -> 0.
class ChastkovePitannya : public Pitannya {
    string pravylnaVidpovid;
    double porih;               // [0; 1]
    bool chutlyviDoRegistru;

public:
    ChastkovePitannya(const string& qText, double baly, const string& correct,
                      double porihSchozhosti = 0.6, bool sensitive = false);

    double getPorih() const;

    double otsinyty(const string& vidpovidKorystuvacha) const override;
    void zberehty(ostream& os) const override;
};

#endif // PITANNYA_H
