# UML-діаграма класів (ЛР3, зона «Питання»)

Mermaid-діаграма: GitHub відображає її прямо в репозиторії.

```mermaid
classDiagram
    class Pitannya {
        <<abstract>>
        #string tekst
        #double maxBaly
        +getTekst() string
        +getMaxBaly() double
        +otsinyty(vidpovid) double*
        +getOpcii() vector~string~
        +zberehty(ostream) void*
        +zavantazhyty(istream)$ shared_ptr~Pitannya~
    }
    class TekstovePitannya {
        -string pravylnaVidpovid
        -bool chutlyviDoRegistru
        +otsinyty(vidpovid) double
        +zberehty(ostream) void
    }
    class PitannyaIzVyborom {
        -vector~Variant~ varianty
        +otsinyty(vidpovid) double
        +getOpcii() vector~string~
        +zberehty(ostream) void
    }
    class ChastkovePitannya {
        -string pravylnaVidpovid
        -double porih
        -bool chutlyviDoRegistru
        +getPorih() double
        +otsinyty(vidpovid) double
        +zberehty(ostream) void
    }
    class Variant {
        -string tekst
        -bool pravylnyy
        +getTekst() string
        +isPravylnyy() bool
    }
    class NaborPytan {
        -vector~shared_ptr~Pitannya~~ pytannya
        +dodaty(p) void
        +vydalyty(indeks) bool
        +kilkist() size_t
        +otrymaty(indeks) shared_ptr~Pitannya~
        +maxBaly() double
        +otsinytyVsi(vidpovidi) Rezultat
        +znayty(predykat) vector~shared_ptr~Pitannya~~
        +vidsortuvatyZa(comp) void
        +zberehty(ostream) void
        +zavantazhyty(istream) int
    }
    class Rezultat {
        +double baly
        +double maxBaly
        +vidsotok() double
    }

    Pitannya <|-- TekstovePitannya : успадкування
    Pitannya <|-- PitannyaIzVyborom : успадкування
    Pitannya <|-- ChastkovePitannya : успадкування
    PitannyaIzVyborom "1" *-- "2..*" Variant : композиція
    NaborPytan "1" o-- "0..*" Pitannya : агрегація (shared_ptr)
    NaborPytan ..> Rezultat : створює
```

## Коментарі до діаграми

### Успадкування (ЛР3)
`Pitannya` — абстрактний базовий клас з двома чисто-віртуальними методами:
- `otsinyty()` — поліморфне оцінювання: кожен підклас реалізує власний алгоритм
  (точний збіг / вибір з варіантів / часткова схожість за Левенштейном).
- `zberehty()` — поліморфна серіалізація: кожен тип знає власний формат файлу.

Статичний метод `zavantazhyty()` читає тег типу і відтворює правильний об'єкт —
це **фабричний метод** (буде розвинутий у ЛР4 як патерн).

### Поліморфізм у NaborPytan (ЛР3)
- `otsinytyVsi()` — викликає `p->otsinyty()` через `shared_ptr<Pitannya>`:
  різні типи питань оцінюються за різними алгоритмами без умовних операторів.
- `zberehty()` — викликає `p->zberehty()`: кожне питання серіалізує себе само.
- `znayty(predykat)` — пошук за довільним функтором, не залежить від типу питання.
- `vidsortuvatyZa(comp)` — сортування за довільним компаратором.

### Композиція та Агрегація (з ЛР2)
- **Композиція** `PitannyaIzVyborom *-- Variant`: варіанти належать питанню,
  поза ним не існують.
- **Агрегація** `NaborPytan o-- Pitannya`: набір лише посилається на питання
  через `shared_ptr`; одне питання може бути в кількох наборах одночасно.
