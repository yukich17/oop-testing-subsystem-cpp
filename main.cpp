#include <iostream>
#include <memory>
#include <vector>
#include <sstream>
#include "Pitannya.h"
#include "NaborPytan.h"

using namespace std;

// Тестовий сценарій ЛР3: успадкування, поліморфізм, пошук, сортування, серіалізація.
// Увесь вивід - тут; класи логіки нічого не друкують.

static void pokazatyPytannya(size_t nomer, const shared_ptr<Pitannya>& p) {
    cout << "  " << nomer << ". [" << p->getMaxBaly() << " bal] " << p->getTekst() << "\n";
    vector<string> opcii = p->getOpcii();
    for (size_t i = 0; i < opcii.size(); ++i) {
        cout << "       " << i + 1 << ") " << opcii[i] << "\n";
    }
}

static void pokazatyNabir(const NaborPytan& n) {
    for (size_t i = 0; i < n.kilkist(); ++i) {
        pokazatyPytannya(i + 1, n.otrymaty(i));
    }
    cout << "  Maks baly: " << n.maxBaly() << "\n";
}

int main() {

    // 1. Поліморфізм: один виклик otsinyty() — різна поведінка
    cout << "=== 1. POLIMORFIZM: rizni typy pytan u odnomu nabori ===\n";

    NaborPytan nabir;

    // Питання 1: TekstovePitannya — точний збіг (регістр ігнорується)
    nabir.dodaty(make_shared<TekstovePitannya>(
        "Scho naychastishe trapliayetsya zi studentom IPSA pid chas lektsiyi z vyshchoyi matematyky?",
        5.0, "son"));

    // Питання 2: PitannyaIzVyborom — один правильний варіант
    nabir.dodaty(make_shared<PitannyaIzVyborom>(
        "Koly typovyi student IPSA zdaye laboratornu robotu?",
        10.0,
        vector<string>{
            "za tyzhden do zdachi",
            "den u den zdachi o 9 ranku",
            "o 3-y nochi pered zakhystom",
            "vzahali ne zdaye"
        },
        2));   // правильна: "o 3-y nochi pered zakhystom" (індекс 2)

    // Питання 3: ChastkovePitannya — частковий збіг за Левенштейном
    nabir.dodaty(make_shared<ChastkovePitannya>(
        "Yaki dvi zaholovni slova studenta-programista pered kintsem semestru?",
        8.0, "git push", 0.6));

    // Питання 4: TekstovePitannya — точний збіг
    nabir.dodaty(make_shared<TekstovePitannya>(
        "Yak studenty IPSA nazyvayut sebe sami (odno slovo)?",
        3.0, "ipsiaky"));

    // Питання 5: PitannyaIzVyborom — один правильний варіант
    nabir.dodaty(make_shared<PitannyaIzVyborom>(
        "Yake nayvazhlyvische vminnya programista na pershomu kursi KPI?",
        4.0,
        vector<string>{
            "chystyi kod bez kopipasty",
            "shvydko znahodyty Stack Overflow",
            "napam'yat znaty STL",
            "rozumity usi lektsiyi z OOP"
        },
        1));   // правильна: "shvydko znahodyty Stack Overflow" (індекс 1)

    pokazatyNabir(nabir);

    // Поліморфне оцінювання: один і той самий виклик — різний алгоритм
    vector<string> vidpovidi;
    vidpovidi.push_back("SON");             // TekstovePitannya: ігнорує регістр -> 5
    vidpovidi.push_back("3");               // PitannyaIzVyborom: правильно -> 10
    vidpovidi.push_back("git pish");        // ChastkovePitannya: схожість ~0.9 -> ~7.1
    vidpovidi.push_back("ipsiaky");         // TekstovePitannya: точно -> 3
    vidpovidi.push_back("2");              // PitannyaIzVyborom: правильно -> 4
    Rezultat r = nabir.otsinytyVsi(vidpovidi);
    cout << "\n  Rezultat: " << r.baly << " z " << r.maxBaly
         << " (" << r.vidsotok() << "%)\n";

    // 2. ЛР3: Пошук
    cout << "\n=== 2. POSHUK: pytannia iz vyborom ===\n";
    vector<shared_ptr<Pitannya>> zVyborom = nabir.znayty(
        [](const shared_ptr<Pitannya>& p) {
            return !p->getOpcii().empty();
        }
    );
    cout << "  Znaideno " << zVyborom.size() << " pytan iz vyborom:\n";
    for (size_t i = 0; i < zVyborom.size(); ++i) {
        pokazatyPytannya(i + 1, zVyborom[i]);
    }

    cout << "\n=== 2b. POSHUK: pytannia z baly >= 8 ===\n";
    vector<shared_ptr<Pitannya>> vazhlyvyi = nabir.znayty(
        [](const shared_ptr<Pitannya>& p) {
            return p->getMaxBaly() >= 8.0;
        }
    );
    cout << "  Znaideno " << vazhlyvyi.size() << " pytan z baly >= 8:\n";
    for (size_t i = 0; i < vazhlyvyi.size(); ++i) {
        cout << "    - " << vazhlyvyi[i]->getTekst()
             << " [" << vazhlyvyi[i]->getMaxBaly() << "]\n";
    }

    // 3. ЛР3: Сортування
    cout << "\n=== 3. SORTUVANNIA: za spadanniam baliv ===\n";
    NaborPytan kopia;
    for (size_t i = 0; i < nabir.kilkist(); ++i) kopia.dodaty(nabir.otrymaty(i));
    kopia.vidsortuvatyZa(
        [](const shared_ptr<Pitannya>& a, const shared_ptr<Pitannya>& b) {
            return a->getMaxBaly() > b->getMaxBaly();
        }
    );
    pokazatyNabir(kopia);

    cout << "\n=== 3b. SORTUVANNIA: za zrostanniam dovzhyny tekstu ===\n";
    NaborPytan kopia2;
    for (size_t i = 0; i < nabir.kilkist(); ++i) kopia2.dodaty(nabir.otrymaty(i));
    kopia2.vidsortuvatyZa(
        [](const shared_ptr<Pitannya>& a, const shared_ptr<Pitannya>& b) {
            return a->getTekst().size() < b->getTekst().size();
        }
    );
    for (size_t i = 0; i < kopia2.kilkist(); ++i) {
        const shared_ptr<Pitannya>& p = kopia2.otrymaty(i);
        cout << "  len=" << p->getTekst().size() << " : " << p->getTekst() << "\n";
    }

    // 4. ЛР3: Серіалізація (збереження / відновлення)
    cout << "\n=== 4. SERIALIZATSIIA: zberehty -> zavantazhyty -> otsinuvaty ===\n";
    ostringstream bufOstr;
    nabir.zberehty(bufOstr);
    cout << "  Zbereheno " << nabir.kilkist() << " pytan u bufer.\n";

    NaborPytan vidnovlenyiNabir;
    istringstream bufIstr(bufOstr.str());
    int prochytano = vidnovlenyiNabir.zavantazhyty(bufIstr);
    cout << "  Prochytano z buferu: " << prochytano << " pytan\n";

    Rezultat r2 = vidnovlenyiNabir.otsinytyVsi(vidpovidi);
    cout << "  Rezultat pislia vidnovlennia: " << r2.baly << " z " << r2.maxBaly
         << " (" << r2.vidsotok() << "%)\n";
    cout << "  (Zbigaietsia z orhinalnym: " << (r.baly == r2.baly ? "TAK" : "NI") << ")\n";

    return 0;
}
