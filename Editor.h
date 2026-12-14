
#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <memory>
// Підключаємо файл Учасника 1 (він має створити його у своїй гілці)
#include "Pitannya.h"

class Test {
private:
    std::string nazva;
    std::vector<std::shared_ptr<Pitannya>> pytannyaList;

public:
    Test(const std::string& n);

    void dodatyPytannya(std::shared_ptr<Pitannya> p);
    std::string getNazva() const;
    const std::vector<std::shared_ptr<Pitannya>>& getPytannya() const;

    void pokazatyPytannya() const;
    void vydalytyPytannya(size_t index);
    void zberehty(std::ofstream& file) const;
};

class TestManager {
private:
    static TestManager* instance;
    std::vector<Test> database;

    TestManager() {} // Приватний конструктор (Singleton)

public:
    TestManager(const TestManager&) = delete;
    TestManager& operator=(const TestManager&) = delete;

    static TestManager* getInstance();

    void dodatyTest(const Test& t);
    Test* getTest(size_t index);
    void pokazatyVsiTesty() const;
    void vydalytyTest(size_t index);

    void zberehtyUFail(const std::string& filename) const;
    void zavantazhytyZFailu(const std::string& filename);
};

// Оголошення функції запуску твоєї адмінки
void adminPanel();
