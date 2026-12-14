
#include "Editor.h"
#include <fstream>
#include <limits>

using namespace std;

// --- Реалізація методів класу Test ---

Test::Test(const string& n) : nazva(n) {}

void Test::dodatyPytannya(shared_ptr<Pitannya> p) {
    pytannyaList.push_back(p);
}

string Test::getNazva() const { return nazva; }

const vector<shared_ptr<Pitannya>>& Test::getPytannya() const { return pytannyaList; }

void Test::pokazatyPytannya() const {
    if (pytannyaList.empty()) {
        cout << "Test porozhniy.\n";
        return;
    }
    for (size_t i = 0; i < pytannyaList.size(); ++i) {
        cout << "  [" << i << "] " << pytannyaList[i]->getTekst()
             << " (Baly: " << pytannyaList[i]->getMaxBaly() << ")\n";
    }
}

void Test::vydalytyPytannya(size_t index) {
    if (index < pytannyaList.size()) {
        pytannyaList.erase(pytannyaList.begin() + index);
        cout << "[System] Pytannya vydaleno.\n";
    } else {
        cout << "[System] Nevelydnyi indeks pytannya.\n";
    }
}

void Test::zberehty(ofstream& file) const {
    file << nazva << "\n";
    file << pytannyaList.size() << "\n";
    for (const auto& p : pytannyaList) {
        // Ми делегуємо збереження самому питанню.
        // Учасник 1 ПОВИНЕН написати цей метод у своєму класі.
        p->zberehty(file);
    }
}

// --- Реалізація методів TestManager ---

TestManager* TestManager::instance = nullptr;

TestManager* TestManager::getInstance() {
    if (instance == nullptr) {
        instance = new TestManager();
    }
    return instance;
}

void TestManager::dodatyTest(const Test& t) {
    database.push_back(t);
}

Test* TestManager::getTest(size_t index) {
    if (index < database.size()) {
        return &database[index];
    }
    return nullptr;
}

void TestManager::pokazatyVsiTesty() const {
    cout << "\n--- Baza Testiv ---\n";
    if (database.empty()) {
        cout << "Baza porozhnya.\n";
        return;
    }
    for (size_t i = 0; i < database.size(); ++i) {
        cout << "[" << i + 1 << "] " << database[i].getNazva()
             << " (Kilkist pytan: " << database[i].getPytannya().size() << ")\n";
    }
}

void TestManager::vydalytyTest(size_t index) {
    if (index < database.size()) {
        database.erase(database.begin() + index);
        cout << "[System] Test povnistyu vydaleno z bazy.\n";
    } else {
        cout << "[System] Nevelydnyi indeks testu.\n";
    }
}

void TestManager::zberehtyUFail(const string& filename) const {
    ofstream file(filename);
    if (!file.is_open()) {
        cout << "[System] Pomylka zapysu u fail!\n";
        return;
    }
    file << database.size() << "\n";
    for (const auto& test : database) {
        test.zberehty(file);
    }
    file.close();
    cout << "[System] Bazu uspihno zberezheno u fail: " << filename << "\n";
}

void TestManager::zavantazhytyZFailu(const string& filename) {
    // Поки що залишаємо порожнім.
    // Завантаження потребує фабричного методу від Учасника 1,
    // щоб створювати правильні дочірні класи з файлу.
}

// --- Адмін-панель ---

void adminPanel() {
    TestManager* db = TestManager::getInstance();
    int vybir;

    while (true) {
        cout << "\n=== ADMIN PANEL (Redaktor) ===\n";
        cout << "1. Stvoryty novyi test\n";
        cout << "2. Pokazaty vsi testy u bazi\n";
        cout << "3. Zberehty bazu u fail\n";
        cout << "4. Redahuvaty test (vydalyty pytannya)\n";
        cout << "5. Vydalyty cilyi test\n";
        cout << "0. Povernutysia do holovnoho menyu\n";
        cout << "Vash vybir: ";

        if (!(cin >> vybir)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (vybir == 0) break;

        if (vybir == 1) {
            cout << "Vvedit nazvu testu: ";
            string nazva;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            getline(cin, nazva);
            Test novyiTest(nazva);

            cout << "Skilky pytan hochete dodaty? ";
            int kilkist;
            cin >> kilkist;

            for (int i = 0; i < kilkist; ++i) {
                cout << "\nTyp pytannya (1 - Tekstove, 2 - Z vyborom): ";
                int typ;
                cin >> typ;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                cout << "Vvedit tekst pytannya: ";
                string tekst;
                getline(cin, tekst);

                cout << "Maksymalnyi bal: ";
                double bal;
                cin >> bal;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                if (typ == 1) {
                    cout << "Pravylna vidpovid: ";
                    string pravylna;
                    getline(cin, pravylna);
                    novyiTest.dodatyPytannya(make_shared<TekstovePitannya>(tekst, bal, pravylna, false));
                }
                else if (typ == 2) {
                    cout << "Kilkist variantiv vidpovidei: ";
                    int varCount;
                    cin >> varCount;
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');

                    vector<string> opcii;
                    for (int v = 0; v < varCount; ++v) {
                        cout << "Variant [" << v << "]: ";
                        string op;
                        getline(cin, op);
                        opcii.push_back(op);
                    }
                    cout << "Indeks pravylnoho variantu (vid 0): ";
                    int correctIdx;
                    cin >> correctIdx;
                    novyiTest.dodatyPytannya(make_shared<PitannyaIzVyborom>(tekst, bal, opcii, correctIdx));
                }
            }
            db->dodatyTest(novyiTest);
            cout << "Test uspihno zberezheno u bazi!\n";
        }
        else if (vybir == 2) {
            db->pokazatyVsiTesty();
        }
        else if (vybir == 3) {
            db->zberehtyUFail("database.txt");
        }
        else if (vybir == 4) {
            db->pokazatyVsiTesty();
            cout << "Vvedit nomer testu dlya redahuvannya (vid 1): ";
            int testIdx;
            cin >> testIdx;

            Test* testToEdit = db->getTest(testIdx - 1);

            if (testToEdit) {
                cout << "\n--- Redahuvannya testu: " << testToEdit->getNazva() << " ---\n";
                testToEdit->pokazatyPytannya();
                cout << "Vvedit indeks pytannya dlya vydalennya (abo -1 dlya skasuvannya): ";
                int qIdx;
                cin >> qIdx;
                if (qIdx != -1) {
                    testToEdit->vydalytyPytannya(qIdx);
                }
            } else {
                cout << "Test ne znaideno.\n";
            }
        }
        else if (vybir == 5) {
            db->pokazatyVsiTesty();
            cout << "Vvedit nomer testu dlya vydalennya (vid 1): ";
            int testIdx;
            cin >> testIdx;
            db->vydalytyTest(testIdx - 1);
        }
    }
}
