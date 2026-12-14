#include "MiniTest.h"
#include <exception>

int main() {
    int uspishno = 0, provaleno = 0;
    std::vector<minitest::Test>& testy = minitest::reiestr();

    for (size_t i = 0; i < testy.size(); ++i) {
        try {
            testy[i].funktsiia();
            std::cout << "[ OK ] " << testy[i].nazva << "\n";
            ++uspishno;
        } catch (const minitest::Provalenyi& p) {
            std::cout << "[FAIL] " << testy[i].nazva << "\n       " << p.povidomlennia << "\n";
            ++provaleno;
        } catch (const std::exception& e) {
            std::cout << "[FAIL] " << testy[i].nazva << "\n       neochikuvanyi vynyatok: " << e.what() << "\n";
            ++provaleno;
        }
    }

    std::cout << "\nPidsumok: " << uspishno << " uspishno, " << provaleno << " provaleno, vsioho "
              << testy.size() << "\n";
    return provaleno == 0 ? 0 : 1;
}
