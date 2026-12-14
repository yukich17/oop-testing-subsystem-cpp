#include "MiniTest.h"
#include "../Pitannya.h"

static std::vector<std::string> try_opcii() {
    std::vector<std::string> v;
    v.push_back("Zdaiu vse vchasno");
    v.push_back("Pyschu kursovu za 4 hodyny");
    v.push_back("Plachu u stinku");
    return v;
}

// 4 варіанти, правильні: 1 і 3 (нумерація користувача з 1)
static PitannyaIzVyborom stvorytyBahatoVidpovidne() {
    std::vector<Variant> v;
    v.push_back(Variant("A", true));
    v.push_back(Variant("B", false));
    v.push_back(Variant("C", true));
    v.push_back(Variant("D", false));
    return PitannyaIzVyborom("Q", 10.0, v);
}

TEST(vybir_pravylnyi_variant_daie_maks_bal) {
    PitannyaIzVyborom q("Q", 10.0, try_opcii(), 1);     // правильний - 2-й (індекс 1)
    CHECK_NEAR(q.otsinyty("2"), 10.0, 1e-9);
}

TEST(vybir_nepravylni_variant_daie_0) {
    PitannyaIzVyborom q("Q", 10.0, try_opcii(), 1);
    CHECK_NEAR(q.otsinyty("1"), 0.0, 1e-9);
    CHECK_NEAR(q.otsinyty("3"), 0.0, 1e-9);
}

TEST(vybir_nekorektna_vidpovid_daie_0) {
    PitannyaIzVyborom q("Q", 10.0, try_opcii(), 1);
    CHECK_NEAR(q.otsinyty(""), 0.0, 1e-9);
    CHECK_NEAR(q.otsinyty("abc"), 0.0, 1e-9);
    CHECK_NEAR(q.otsinyty("0"), 0.0, 1e-9);       // нумерація з 1
    CHECK_NEAR(q.otsinyty("4"), 0.0, 1e-9);       // немає такого варіанта
    CHECK_NEAR(q.otsinyty("-2"), 0.0, 1e-9);
    CHECK_NEAR(q.otsinyty("2abc"), 0.0, 1e-9);    // сміття після числа
}

TEST(vybir_dopuskaie_probily_navkolo_nomera) {
    PitannyaIzVyborom q("Q", 10.0, try_opcii(), 1);
    CHECK_NEAR(q.otsinyty("  2 "), 10.0, 1e-9);
}

TEST(vybir_dekilka_pravylnykh_povnyi_bal) {
    PitannyaIzVyborom q = stvorytyBahatoVidpovidne();
    CHECK_NEAR(q.otsinyty("1,3"), 10.0, 1e-9);
    CHECK_NEAR(q.otsinyty("3 1"), 10.0, 1e-9);
}

TEST(vybir_dekilka_pravylnykh_chastkovyi_bal) {
    PitannyaIzVyborom q = stvorytyBahatoVidpovidne();
    CHECK_NEAR(q.otsinyty("1"), 5.0, 1e-9);         // 1 з 2 правильних
    CHECK_NEAR(q.otsinyty("1,3,2"), 5.0, 1e-9);     // (2 вірно - 1 хибно) / 2
}

TEST(vybir_shtraf_za_khybni_ne_hlybshe_za_0) {
    PitannyaIzVyborom q = stvorytyBahatoVidpovidne();
    CHECK_NEAR(q.otsinyty("1,2"), 0.0, 1e-9);       // (1 - 1) / 2
    CHECK_NEAR(q.otsinyty("2"), 0.0, 1e-9);         // (0 - 1) / 2 -> обрізано до 0
    CHECK_NEAR(q.otsinyty("1,2,3,4"), 0.0, 1e-9);   // обрав усе
}

TEST(vybir_povtory_ta_neisnuiuchi_nomery) {
    PitannyaIzVyborom q = stvorytyBahatoVidpovidne();
    CHECK_NEAR(q.otsinyty("1,1"), 5.0, 1e-9);       // повтор рахується один раз
    CHECK_NEAR(q.otsinyty("1,5"), 0.0, 1e-9);       // номер 5 не існує -> відповідь недійсна
}

TEST(vybir_getOpcii_povertaie_varianty_za_poriadkom) {
    PitannyaIzVyborom q("Q", 10.0, try_opcii(), 0);
    std::vector<std::string> o = q.getOpcii();
    CHECK_EQ(o.size(), static_cast<size_t>(3));
    CHECK_EQ(o[0], std::string("Zdaiu vse vchasno"));
    CHECK_EQ(o[2], std::string("Plachu u stinku"));
}

TEST(vybir_konstruktor_perevirjaie_dani) {
    std::vector<Variant> bezPravylnykh;
    bezPravylnykh.push_back(Variant("A", false));
    bezPravylnykh.push_back(Variant("B", false));
    CHECK_THROWS(PitannyaIzVyborom("Q", 1.0, bezPravylnykh), std::invalid_argument);

    std::vector<Variant> odyn;
    odyn.push_back(Variant("A", true));
    CHECK_THROWS(PitannyaIzVyborom("Q", 1.0, odyn), std::invalid_argument);

    CHECK_THROWS(PitannyaIzVyborom("Q", 1.0, try_opcii(), 3), std::invalid_argument);
    CHECK_THROWS(PitannyaIzVyborom("Q", 1.0, try_opcii(), -1), std::invalid_argument);
}
