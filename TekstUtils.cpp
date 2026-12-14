#include "TekstUtils.h"
#include <algorithm>
#include <vector>

namespace tekstutils {

std::u32string dekoduvatyUtf8(const std::string& s) {
    std::u32string res;
    size_t i = 0;
    while (i < s.size()) {
        unsigned char c = static_cast<unsigned char>(s[i]);
        size_t len = 1;
        char32_t cp = c;

        if (c >= 0xC0 && c < 0xE0)      { len = 2; cp = c & 0x1F; }
        else if (c >= 0xE0 && c < 0xF0) { len = 3; cp = c & 0x0F; }
        else if (c >= 0xF0 && c < 0xF8) { len = 4; cp = c & 0x07; }

        if (len > 1) {
            bool ok = (i + len <= s.size());
            for (size_t k = 1; ok && k < len; ++k) {
                unsigned char cc = static_cast<unsigned char>(s[i + k]);
                if ((cc & 0xC0) != 0x80) {
                    ok = false;
                } else {
                    cp = (cp << 6) | (cc & 0x3F);
                }
            }
            if (!ok) {          // некоректна послідовність - беремо байт як є
                cp = c;
                len = 1;
            }
        }
        res.push_back(cp);
        i += len;
    }
    return res;
}

char32_t domalykh(char32_t c) {
    if (c >= U'A' && c <= U'Z') return c + 32;           // латиниця
    if (c >= 0x0410 && c <= 0x042F) return c + 32;       // А-Я -> а-я
    if (c >= 0x0400 && c <= 0x040F) return c + 80;       // Є, І, Ї, Ё ...
    if (c == 0x0490) return 0x0491;                      // Ґ -> ґ
    return c;
}

std::u32string normalizuvaty(const std::string& s, bool ihnoruvatyRehistr) {
    std::u32string dec = dekoduvatyUtf8(s);
    std::u32string res;
    bool probilChekaie = false;

    for (size_t i = 0; i < dec.size(); ++i) {
        char32_t c = dec[i];
        if (c == U' ' || c == U'\t' || c == U'\n' || c == U'\r' || c == 0x00A0) {
            probilChekaie = !res.empty();    // пробіли на початку відкидаємо
            continue;
        }
        if (probilChekaie) {
            res.push_back(U' ');
            probilChekaie = false;
        }
        res.push_back(ihnoruvatyRehistr ? domalykh(c) : c);
    }
    return res;
}

size_t vidstanLevenshteina(const std::u32string& a, const std::u32string& b) {
    std::vector<size_t> poperednii(b.size() + 1), potochnyi(b.size() + 1);
    for (size_t j = 0; j <= b.size(); ++j) poperednii[j] = j;

    for (size_t i = 1; i <= a.size(); ++i) {
        potochnyi[0] = i;
        for (size_t j = 1; j <= b.size(); ++j) {
            size_t zamina = poperednii[j - 1] + (a[i - 1] == b[j - 1] ? 0 : 1);
            size_t vydalennia = poperednii[j] + 1;
            size_t vstavka = potochnyi[j - 1] + 1;
            potochnyi[j] = std::min(zamina, std::min(vydalennia, vstavka));
        }
        poperednii.swap(potochnyi);
    }
    return poperednii[b.size()];
}

double podibnist(const std::u32string& a, const std::u32string& b) {
    size_t maxLen = std::max(a.size(), b.size());
    if (maxLen == 0) return 1.0;
    double d = static_cast<double>(vidstanLevenshteina(a, b));
    return 1.0 - d / static_cast<double>(maxLen);
}

} // namespace tekstutils
