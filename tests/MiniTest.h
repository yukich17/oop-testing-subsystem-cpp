#ifndef MINITEST_H
#define MINITEST_H

// Мінімальний фреймворк для юніт-тестів (без зовнішніх бібліотек).
// TEST(ім'я) { ... } реєструє тест; test_main.cpp запускає всі.

#include <cmath>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace minitest {

struct Provalenyi {
    std::string povidomlennia;
};

struct Test {
    const char* nazva;
    void (*funktsiia)();
};

inline std::vector<Test>& reiestr() {
    static std::vector<Test> r;
    return r;
}

struct Reiestrator {
    Reiestrator(const char* nazva, void (*f)()) {
        Test t = { nazva, f };
        reiestr().push_back(t);
    }
};

inline void provalyty(const char* file, int line, const std::string& opys) {
    std::ostringstream os;
    os << file << ":" << line << ": " << opys;
    Provalenyi p;
    p.povidomlennia = os.str();
    throw p;
}

template <class A, class B>
void perevirytyRivnist(const char* file, int line, const char* ea, const char* eb, const A& a, const B& b) {
    if (!(a == b)) {
        std::ostringstream os;
        os << "CHECK_EQ(" << ea << ", " << eb << ") ne zbihaietsia: [" << a << "] != [" << b << "]";
        provalyty(file, line, os.str());
    }
}

inline void perevirytyNablyzhenist(const char* file, int line, double a, double b, double eps) {
    if (std::fabs(a - b) > eps) {
        std::ostringstream os;
        os << "CHECK_NEAR: ochikuvalosia " << b << ", otrymano " << a;
        provalyty(file, line, os.str());
    }
}

} // namespace minitest

#define TEST(nazva) \
    static void nazva(); \
    static minitest::Reiestrator reiestrator_##nazva(#nazva, nazva); \
    static void nazva()

#define CHECK_TRUE(umova) \
    do { if (!(umova)) minitest::provalyty(__FILE__, __LINE__, "CHECK_TRUE(" #umova ")"); } while (0)

#define CHECK_EQ(a, b) minitest::perevirytyRivnist(__FILE__, __LINE__, #a, #b, (a), (b))

#define CHECK_NEAR(a, b, eps) minitest::perevirytyNablyzhenist(__FILE__, __LINE__, (a), (b), (eps))

#define CHECK_THROWS(vyraz, TypVynyatku) \
    do { \
        bool vykynuto = false; \
        try { vyraz; } catch (const TypVynyatku&) { vykynuto = true; } catch (...) {} \
        if (!vykynuto) minitest::provalyty(__FILE__, __LINE__, "ochikuvalosia vynyatok " #TypVynyatku " u: " #vyraz); \
    } while (0)

#endif // MINITEST_H
