#ifndef TEKSTUTILS_H
#define TEKSTUTILS_H

#include <string>

// Допоміжні функції для порівняння текстових відповідей.
// Працюють з UTF-8 (кирилиця теж), без вводу/виводу.
namespace tekstutils {

// Розкодовує UTF-8 у послідовність кодових точок.
// Некоректні байти (напр. CP1251 з консолі Windows) не ламають роботу:
// кожен такий байт стає окремим символом.
std::u32string dekoduvatyUtf8(const std::string& s);

// Переводить символ у нижній регістр (латиниця + українська/російська кирилиця).
char32_t domalykh(char32_t c);

// Прибирає пробіли по краях, стискає внутрішні пробіли до одного,
// за потреби ігнорує регістр.
std::u32string normalizuvaty(const std::string& s, bool ihnoruvatyRehistr);

// Відстань Левенштейна (мінімум вставок/видалень/замін символів).
size_t vidstanLevenshteina(const std::u32string& a, const std::u32string& b);

// Міра схожості в межах [0; 1]: 1 - повний збіг, 0 - нічого спільного.
double podibnist(const std::u32string& a, const std::u32string& b);

} // namespace tekstutils

#endif // TEKSTUTILS_H
